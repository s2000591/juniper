#include "PluginProcessor.h"
#include "PluginEditor.h"

JuniperProcessor::JuniperProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", jp::createLayout()),
      engine (std::make_unique<jp::Engine>())
{
    for (const auto& d : jp::defs())
        raw.push_back (apvts.getRawParameterValue (d.id));
    for (const auto& d : jp::defs())
        if (jp::perLayer (d.id))
            secondParams.emplace_back (d.set, apvts.getRawParameterValue (juce::String ("B_") + d.id));
    morphB = std::vector<std::atomic<float>> (jp::defs().size());
}

void JuniperProcessor::storeMorphB()
{
    for (size_t i = 0; i < raw.size(); ++i) morphB[i].store (raw[i]->load());
    morphHas.store (true);
}
void JuniperProcessor::clearMorphB() { morphHas.store (false); }

bool JuniperProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void JuniperProcessor::prepareToPlay (double sampleRate, int blockSize)
{
    updateEngine();
    engine->prepare (sampleRate, blockSize);
    safety.prepare (sampleRate);
    setLatencySamples (jp::Engine::latencySamples());
    prepared = true;
}

void JuniperProcessor::updateEngine()
{
    jp::Params p;
    const auto& d = jp::defs();
    // MORPH: lähde (modpyörä / aftertouch) pehmennetään lohkoittain (ei napsahduksia)
    const int src = juce::roundToInt (raw[(size_t) jp::defIndex ("morphSrc")]->load());
    const double target = morphHas.load() ? (src == 1 ? mwNow : src == 2 ? atNow : 0.0) : 0.0;
    morphSm += (target - morphSm) * 0.35;
    if (std::abs (morphSm - target) < 1e-4) morphSm = target;
    morphNow.store ((float) morphSm);
    for (size_t i = 0; i < d.size(); ++i)
    {
        float v = raw[i]->load();
        if (morphSm > 0.0 && jp::morphable (d[i])) v = jp::morphValue (d[i], v, morphB[i].load(), morphSm);
        d[i].set (p, v);
    }
    jp::Params second;
    for (const auto& entry : secondParams) entry.first (second, entry.second->load());
    engine->setLayers (p, second);
}

void JuniperProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    if (! prepared || buffer.getNumChannels() < 2)
        return;

    updateEngine();
    {
        double bpm = 120.0, ppq = 0.0;
        bool playing = false;
        if (auto* ph = getPlayHead())
            if (auto pos = ph->getPosition())
            {
                if (auto b = pos->getBpm()) bpm = *b;
                if (auto q = pos->getPpqPosition()) ppq = *q;
                playing = pos->getIsPlaying();
            }
        engine->setTransport (bpm, ppq, playing);
    }

    float* L = buffer.getWritePointer (0);
    float* R = buffer.getWritePointer (1);
    const int total = buffer.getNumSamples();
    int cursor = 0;
    for (const auto meta : midi)
    {
        const int at = juce::jlimit (0, total, meta.samplePosition);
        if (at > cursor)
        {
            engine->render (L + cursor, R + cursor, at - cursor);
            cursor = at;
        }
        const auto m = meta.getMessage();
        if (m.isNoteOn())
            engine->noteOn (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff())
            engine->noteOff (m.getNoteNumber());
        else if (m.isPitchWheel())
            engine->pitchBend ((m.getPitchWheelValue() - 8192) / 8192.0);
        else if (m.isControllerOfType (1))
        {
            mwNow = m.getControllerValue() / 127.0;
            engine->modWheel (mwNow);
        }
        else if (m.isChannelPressure())
            atNow = m.getChannelPressureValue() / 127.0;
        else if (m.isSustainPedalOn())
            engine->sustainPedal (true);
        else if (m.isSustainPedalOff())
            engine->sustainPedal (false);
        else if (m.isAllNotesOff() || m.isAllSoundOff())
            engine->allNotesOff (m.isAllSoundOff());
    }
    if (cursor < total)
        engine->render (L + cursor, R + cursor, total - cursor);
    for (int layer=0; layer<2; ++layer)
    {
        const auto points = engine->indicators (layer != 0);
        for (int i=0; i<2; ++i) indicators[layer][i].store (points[(size_t)i], std::memory_order_relaxed);
    }
    voicesLit.store (engine->activeVoices());

    // kuulon turvaketju: aina viimeisenä, ei ohitusta
    safety.process (L, R, total);

    for (int ch = 2; ch < buffer.getNumChannels(); ++ch)
        buffer.clear (ch, 0, total);
}

int JuniperProcessor::getNumPrograms()
{
    return (int) jp::presets().size();
}

const juce::String JuniperProcessor::getProgramName (int index)
{
    const auto& p = jp::presets();
    return juce::isPositiveAndBelow (index, (int) p.size()) ? jp::u8 (p[(size_t) index].name) : juce::String();
}

namespace
{
void applyTone (juce::AudioProcessorValueTreeState& state, const std::vector<std::pair<const char*, float>>& values, bool second)
{
    const juce::String prefix = second ? "B_" : "";
    for (const auto& d : jp::defs())
    {
        if (! jp::perLayer (d.id)) continue;
        auto* param = state.getParameter (prefix + d.id);
        float value = d.def;
        for (const auto& kv : values)
            if (std::string_view (d.id) == kv.first) value = kv.second;
        const auto normal = param->convertTo0to1 (value);
        if (normal == param->getValue()) continue;
        param->beginChangeGesture();
        param->setValueNotifyingHost (normal);
        param->endChangeGesture();
    }
}
}

void JuniperProcessor::loadTone (int index, bool second)
{
    const auto& bank = jp::presets();
    if (! juce::isPositiveAndBelow (index, (int) bank.size())) return;
    applyTone (apvts, bank[(size_t) index].values, second);
    (second ? toneB : toneA).store (index);
}

void JuniperProcessor::setCurrentProgram (int index)
{
    const auto& presets = jp::presets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size()))
        return;
    currentProgram = index;
    const auto& pr = presets[(size_t) index];
    toneA.store (pr.sourceA < 0 ? index : pr.sourceA);
    toneB.store (pr.sourceB);
    for (auto* prm : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
            rp->setValueNotifyingHost (rp->getDefaultValue());
    for (const auto& [pid, value] : presets[(size_t) index].values)
        if (auto* rp = apvts.getParameter (pid))
            rp->setValueNotifyingHost (rp->convertTo0to1 (value));
    for (const auto& kv : presets[(size_t) index].second)
        if (jp::perLayer (kv.first))
            if (auto* rp = apvts.getParameter (juce::String ("B_") + kv.first))
                rp->setValueNotifyingHost (rp->convertTo0to1 (kv.second));
    // MORPH: presetin oma B (presetin arvot + poikkeamat), muuten B tyhjäksi
    const auto& mb = presets[(size_t) index].morphB;
    if (mb.empty()) clearMorphB();
    else
    {
        for (size_t i = 0; i < raw.size(); ++i) morphB[i].store (raw[i]->load());
        for (const auto& [pid, value] : mb) { const int k = jp::defIndex (pid); if (k >= 0) morphB[(size_t) k].store (value); }
        morphHas.store (true);
    }
    programChanged.fetch_add (1);
}

juce::AudioProcessorEditor* JuniperProcessor::createEditor()
{
    return new JuniperEditor (*this);
}

void JuniperProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("program", currentProgram, nullptr);
    state.setProperty ("toneA", toneA.load(), nullptr);
    state.setProperty ("toneB", toneB.load(), nullptr);
    state.removeProperty ("morphB", nullptr);
    if (morphHas.load())   // MORPH B: tunniste=arvo;...
    {
        juce::String b; const auto& d = jp::defs();
        for (size_t i = 0; i < d.size(); ++i) b << d[i].id << "=" << juce::String (morphB[i].load(), 6) << ";";
        state.setProperty ("morphB", b, nullptr);
    }
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void JuniperProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            currentProgram = (int) tree.getProperty ("program", 0);
            toneA.store ((int) tree.getProperty ("toneA", currentProgram));
            toneB.store ((int) tree.getProperty ("toneB", 0));
            // Vanha projekti ei sisällä B-kerrosta. Poista mahdollinen edellisen tilan kytkentä.
            if (! tree.getChildWithProperty ("id", "layerOn").isValid())
                apvts.getParameter ("layerOn")->setValueNotifyingHost (0.0f);
            for (const auto& d : jp::defs())
                if (jp::extended (d))
                    for (bool second : { false, true })
                    {
                        const auto id = juce::String (second ? "B_" : "") + d.id;
                        if (! tree.getChildWithProperty ("id", id).isValid())
                        {
                            auto* param = apvts.getParameter (id);
                            param->setValueNotifyingHost (param->getDefaultValue());
                        }
                    }
            apvts.replaceState (tree);
            if (tree.hasProperty ("morphB"))
            {
                for (size_t i = 0; i < raw.size(); ++i) morphB[i].store (raw[i]->load());
                for (const auto& kv : juce::StringArray::fromTokens (tree.getProperty ("morphB").toString(), ";", ""))
                    if (const int k = jp::defIndex (kv.upToFirstOccurrenceOf ("=", false, false).toStdString()); k >= 0)
                        morphB[(size_t) k].store (kv.fromFirstOccurrenceOf ("=", false, false).getFloatValue());
                morphHas.store (true);
            }
            else morphHas.store (false);
            programChanged.fetch_add (1);
        }
}

#ifndef JP_NO_PLUGIN_ENTRY
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JuniperProcessor();
}
#endif

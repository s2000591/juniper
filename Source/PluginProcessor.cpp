#include "PluginProcessor.h"
#include "PluginEditor.h"

JuniperProcessor::JuniperProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", jp::createLayout()),
      engine (std::make_unique<jp::Engine>())
{
    for (const auto& d : jp::defs())
        raw.push_back (apvts.getRawParameterValue (d.id));
}

bool JuniperProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void JuniperProcessor::prepareToPlay (double sampleRate, int)
{
    engine->setParams (readParams());
    engine->prepare (sampleRate);
    safety.prepare (sampleRate);
    setLatencySamples (jp::Engine::latencySamples());
    prepared = true;
}

jp::Params JuniperProcessor::readParams() const
{
    jp::Params p;
    const auto& d = jp::defs();
    for (size_t i = 0; i < d.size(); ++i)
        d[i].set (p, raw[i]->load());
    return p;
}

void JuniperProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    if (! prepared || buffer.getNumChannels() < 2)
        return;

    engine->setParams (readParams());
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
            engine->modWheel (m.getControllerValue() / 127.0);
        else if (m.isSustainPedalOn())
            engine->sustainPedal (true);
        else if (m.isSustainPedalOff())
            engine->sustainPedal (false);
        else if (m.isAllNotesOff() || m.isAllSoundOff())
            engine->allNotesOff (m.isAllSoundOff());
    }
    if (cursor < total)
        engine->render (L + cursor, R + cursor, total - cursor);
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

void JuniperProcessor::setCurrentProgram (int index)
{
    const auto& presets = jp::presets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size()))
        return;
    currentProgram = index;
    for (auto* prm : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
            rp->setValueNotifyingHost (rp->getDefaultValue());
    for (const auto& [pid, value] : presets[(size_t) index].values)
        if (auto* rp = apvts.getParameter (pid))
            rp->setValueNotifyingHost (rp->convertTo0to1 (value));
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
            apvts.replaceState (tree);
            programChanged.fetch_add (1);
        }
}

#ifndef JP_NO_PLUGIN_ENTRY
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JuniperProcessor();
}
#endif

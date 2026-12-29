// Kuvakaappaus käyttöliittymästä (testikäyttöön): UiShot tiedosto.png [preset]
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "PluginEditor.h"

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    JuniperProcessor proc;
    if (argc > 2) proc.setCurrentProgram (juce::String (argv[2]).getIntValue());
    // Tarkista myös projektin paluu kahden erillisen kerroksen asetuksiin.
    if (proc.apvts.getRawParameterValue ("layerOn")->load() > 0.5f)
    {
        juce::MemoryBlock state;
        proc.getStateInformation (state);
        const auto nameB = proc.toneB.load();
        const auto before = proc.apvts.getRawParameterValue ("B_e2a")->load();
        proc.setCurrentProgram (0);
        proc.setStateInformation (state.getData(), (int) state.getSize());
        if (proc.toneB.load() != nameB || proc.apvts.getRawParameterValue ("layerOn")->load() < 0.5f
            || std::abs (proc.apvts.getRawParameterValue ("B_e2a")->load() - before) > 0.0001f) return 2;
    }
    std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
    ed->setSize (ed->getWidth() * 100 / 85, ed->getHeight() * 100 / 85);
    if (argc > 3 && juce::String (argv[3]) == "full")
        static_cast<JuniperEditor*> (ed.get())->showFullForSnapshot();
    if (argc > 3 && juce::String (argv[3]) == "tone")
        static_cast<JuniperEditor*> (ed.get())->showToneForSnapshot();
    auto save = [&] (const juce::String& name)
    {
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
        auto out = juce::File::getCurrentWorkingDirectory().getChildFile (name);
        out.deleteFile();
        juce::FileOutputStream os (out);
        return os.openedOk() && juce::PNGImageFormat().writeImageToStream (img, os);
    };
    if (! save (argc > 1 ? argv[1] : "ui.png")) return 1;
    if (argc > 3 && juce::String (argv[3]) == "full")
    {
        proc.setCurrentProgram (112);
        const auto bounds = ed->getBounds();
        ed.reset();
        ed.reset (proc.createEditor());
        ed->setSize (bounds.getWidth(), bounds.getHeight());
        static_cast<JuniperEditor*> (ed.get())->showEnvForSnapshot();
        if (!save ("Juniper-verhot.png")) return 3;
    }
    return 0;
}

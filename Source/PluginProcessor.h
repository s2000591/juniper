#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <atomic>
#include <memory>
#include <vector>
#include "Engine.h"
#include "Params.h"
#include "Presets.h"
#include "SafetyChain.h"

class JuniperProcessor : public juce::AudioProcessor
{
public:
    JuniperProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Juniper"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 12.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    std::atomic<uint32_t> indicators[2][2] { { 0, 0 }, { 0, 0 } };
    std::atomic<int> voicesLit { 0 };   // käyttöliittymän ääni-LEDeille
    std::atomic<int> programChanged { 0 };
    // v0.8 MORPH: B-tila (arvot defs()-järjestyksessä); A = nykyiset säätimet
    std::atomic<int> toneA { 0 }, toneB { 0 };
    void loadTone (int index, bool second);
    void storeMorphB();
    void clearMorphB();
    bool hasMorphB() const { return morphHas.load(); }
    std::atomic<float> morphNow { 0.0f };   // käyttöliittymälle

private:
    void updateEngine();
    std::vector<std::pair<jp::Setter, std::atomic<float>*>> secondParams;
    std::vector<std::atomic<float>> morphB;
    std::atomic<bool> morphHas { false };
    double mwNow = 0.0, atNow = 0.0, morphSm = 0.0;

    std::unique_ptr<jp::Engine> engine;
    std::vector<std::atomic<float>*> raw;   // defs()-järjestyksessä
    kh::SafetyChain safety;
    bool prepared = false;
    int currentProgram = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JuniperProcessor)
};

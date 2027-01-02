#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <map>
#include "PluginProcessor.h"
#include "ui/Tooltip.h"
#include "ui/ProgramBrowser.h"

// Juno-106/60-henkinen ulkoasu: mustat paneelit, väriraidat osioiden päällä, pystyliukusäätimet
// asteikkoineen, LED-napit ja punainen LCD-näyttö.
class JuniperLook : public juce::LookAndFeel_V4
{
public:
    JuniperLook();
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    juce::Rectangle<int> getTooltipBounds (const juce::String& t, juce::Point<int> p, juce::Rectangle<int> a) override
        { return kh::ui::tooltipBounds (t, p, a); }
    void drawTooltip (juce::Graphics& g, const juce::String& t, int w, int h) override { kh::ui::drawTooltip (*this, g, t, w, h); }
};

// Valintaparametri Juno-nappeina (LED napin yläpuolella). Tilat:
//   normaali: yksi nappi per valinta, aktiivisen LED palaa
//   toggle:   yksi nappi, joka vaihtaa 0/1
//   bits:     kaksi nappia, joiden yhdistelmä on arvo (Junon chorus I / II)
class ChoiceButtons : public juce::Component, public juce::SettableTooltipClient
{
public:
    enum Mode { Normal, Toggle, Bits };
    ChoiceButtons (juce::RangedAudioParameter& p, juce::StringArray labels, Mode m = Normal);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    int preferredWidth() const;
    void bind (juce::RangedAudioParameter&);
    int buttonWidth = 26;

private:

    juce::StringArray labels;
    Mode mode;
    int value = 0;
    std::unique_ptr<juce::ParameterAttachment> att;
    juce::Rectangle<int> buttonRect (int i) const;
};

class JuniperEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit JuniperEditor (JuniperProcessor&);
    ~JuniperEditor() override;
   #if defined (JP_NO_PLUGIN_ENTRY)
    void showFullForSnapshot() { view = 3; showPage (false); }
    bool testHandles();
    bool testBrowser();
    void showBrowserForSnapshot() { showBrowser (0); }
    void showEnvForSnapshot() { view = 4; showPage (true); }
    void showToneForSnapshot() { selectLayer (true); view = 1; showPage (true); }
   #endif
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Content : public juce::Component
    {
        JuniperEditor* owner = nullptr;
        void paint (juce::Graphics& g) override { owner->paintContent (g); }
        void mouseMove (const juce::MouseEvent& e) override { owner->hoverPoint (e.position); }
        void mouseDown (const juce::MouseEvent& e) override { owner->beginPoint (e.position); }
        void mouseDrag (const juce::MouseEvent& e) override { owner->dragPoint (e.position); }
        void mouseUp (const juce::MouseEvent& e) override { owner->endPoint(); owner->hoverPoint (e.position); }
        void mouseExit (const juce::MouseEvent&) override
        {
            if (!owner->timeParam && !owner->levelParam) owner->hoverPoint ({-1,-1});
        }
    };
    struct Fader
    {
        juce::Slider slider;
        juce::String label;
        int icon = 0;   // 0 = teksti; muuten aaltomuodon kuva (ks. drawIcon)
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
    };
    struct StripItem
    {
        juce::Component* comp;
        juce::String caption;
        int width;
    };
    struct Section
    {
        juce::String title;
        juce::Colour colour;
        std::vector<Fader*> faders;
        std::vector<StripItem> strip;
        juce::Rectangle<int> bounds;
        int minWidth() const;
    };

    void timerCallback() override;
    void paintContent (juce::Graphics&);
    Fader* fader (const char* pid, const char* label, juce::Colour c);
    juce::ComboBox* combo (const char* pid, int width = 0);
    // ◀ ▶ -kolmiot valikon vieressä: edellinen / seuraava (kiertää)
    struct Stepper : public juce::Component, public juce::SettableTooltipClient
    {
        juce::ComboBox* box = nullptr; int dir = 1;
        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;
    };
    std::vector<std::unique_ptr<Stepper>> steppers;
    std::map<juce::ComboBox*, std::pair<Stepper*, Stepper*>> stepOf;
    ChoiceButtons* buttons (const char* pid, juce::StringArray labels, int bw = 26, ChoiceButtons::Mode m = ChoiceButtons::Normal);
    Section& section (int row, const char* title, juce::Colour c);
    void layoutContent();
    void setTooltips();
    void syncPresetBox();
    void updateEnables();

    JuniperProcessor& proc;
    JuniperLook look;
    Content content;
    std::vector<std::unique_ptr<Fader>> faders;
    std::vector<std::unique_ptr<juce::ComboBox>> combos;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<ChoiceButtons>> buttonGroups;
    std::map<juce::String, juce::Component*> byId;
    static constexpr int kRows = 4;
    std::vector<Section> rows[kRows];

    juce::TextButton pages[5], layerA { "A" }, layerB { "B" }, duo { "A + B" };
    juce::Slider mix;
    juce::ComboBox tone;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> duoLink;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixLink;
    bool editingB = false;
    int view = 0;
    juce::String keyFor (const juce::String&) const;
    void selectLayer (bool);
    void drawConsole (juce::Graphics&);
    bool overview = true;
    std::vector<std::pair<std::atomic<float>*, float>> displayed;
    void showPage (bool);
    int hot = -1;
    juce::Point<float> dragOrigin;
    float dragSpan = 0, dragLevel = 0;
    juce::RangedAudioParameter *timeParam = nullptr, *levelParam = nullptr;
    void hoverPoint (juce::Point<float>);
    void beginPoint (juce::Point<float>);
    void dragPoint (juce::Point<float>);
    void endPoint();
    std::array<float,7> lastResponse {};
    juce::Path responsePath;
    void response (juce::Graphics&,juce::Rectangle<float>);
    uint32_t previous[2][2] {};
    void envelopes (juce::Graphics*);
    void paintOverview (juce::Graphics&);
    juce::ComboBox presetBox;
    juce::TextButton browse { "SELAA" };
    struct Drawer : public juce::Component
    {
        void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xff111113)); }
    } drawer;
    juce::TextButton targets[3];
    juce::Label browserHint;
    kh::ui::ProgramBrowser browser { juce::Colour (0xffffac60) };
    int target = -1;
    void showBrowser (int);
    void closeBrowser();
    void syncBrowser();
    juce::TextButton prevPreset { "<" }, nextPreset { ">" };
    juce::TextButton morphStore { "TALLENNA" }, morphClear { jp::u8 ("TYHJENNÄ") };   // v0.8 MORPH
    juce::TooltipWindow tooltips { this, 600 };
    int lastProgramStamp = -1, lit = 0, lastA = -1, lastB = -1;
    int contentW = 1600, contentH = 660;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JuniperEditor)
};

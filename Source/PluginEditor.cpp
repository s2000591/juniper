#include "PluginEditor.h"
#include <list>

using namespace juce;

namespace
{
// Juno-60:n raitavärit ja paneeli
const Colour panelTop (0xff232326), panelBot (0xff1a1a1c), headerBg (0xff111113), slotC (0xff070708),
             ink (0xffeae6dc), dim (0xff8f8b83), tick (0xff66635e), cream (0xffdcd6c8), creamDark (0xffaea898),
             ledOn (0xffff3b26), ledOff (0xff40130d), lcdBg (0xff120605), lcdInk (0xffff5a36);
const Colour capTop (0xff4c4b50), capBot (0xff2b2a2e);   // liukusäätimen nuppi: grafiitti (taustaan sopiva)
const Colour cRed (0xffd2462f), cOrange (0xffe8842e), cYellow (0xffe7c23c), cBlue (0xff3f7fca), cTeal (0xff3aa39a);

constexpr int kCol = 44;        // liukusäätimen sarakkeen leveys
constexpr int kPad = 10, kGap = 8, kMargin = 12;
constexpr int kHeader = 78, kRowH = 232, kBarH = 22, kStripH = 48, kLabelH = 18;
constexpr int kStep = 13;        // valikon ◀ ▶ -kolmion leveys

Font uiFont (float size, bool bold = true) { return Font (FontOptions (size, bold ? Font::bold : Font::plain)); }
} // namespace

// ---------------------------------------------------------------------------
JuniperLook::JuniperLook()
{
    setColour (TooltipWindow::backgroundColourId, Colour (0xf20d0d0f));
    setColour (TooltipWindow::textColourId, ink);
    setColour (TooltipWindow::outlineColourId, cOrange.withAlpha (0.7f));
    setColour (PopupMenu::backgroundColourId, Colour (0xff141010));
    setColour (PopupMenu::textColourId, lcdInk);
    setColour (PopupMenu::highlightedBackgroundColourId, lcdInk.withAlpha (0.25f));
    setColour (PopupMenu::highlightedTextColourId, Colour (0xffffd2c4));
    setColour (ComboBox::textColourId, lcdInk);
    setColour (ComboBox::arrowColourId, lcdInk);
    setColour (TextButton::buttonColourId, cream);
    setColour (TextButton::textColourOffId, Colour (0xff1a1a1a));
    setColour (BubbleComponent::backgroundColourId, Colour (0xf0101012));
    setColour (BubbleComponent::outlineColourId, cOrange);
    setColour (Label::textColourId, ink);
}

void JuniperLook::drawLinearSlider (Graphics& g, int x, int y, int w, int h, float pos, float, float, Slider::SliderStyle, Slider& s)
{
    const float alpha = s.isEnabled() ? 1.0f : 0.35f;
    const float cx = x + w * 0.5f + 3.0f;
    const float top = (float) y, bot = (float) (y + h);

    // asteikko 0..10 vasemmalla (Junon tyyliin)
    const bool bipolar = s.getMinimum() < 0 && s.getMaximum() > 0;
    for (int i = 0; i <= 10; ++i)
    {
        const float ty = bot - (bot - top) * i / 10.0f;
        const bool major = i == 0 || i == 10 || i == 5;
        g.setColour ((bipolar && i == 5 ? ink : tick).withMultipliedAlpha (alpha));
        g.fillRect (cx - (major ? 16.0f : 13.0f), ty - 0.5f, major ? 7.0f : 4.0f, 1.0f);
    }
    // ura
    g.setColour (slotC.withMultipliedAlpha (alpha));
    g.fillRoundedRectangle (cx - 2.5f, top - 4.0f, 5.0f, bot - top + 8.0f, 2.0f);
    g.setColour (Colour (0xff3a3a3d).withMultipliedAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, top - 4.5f, 6.0f, bot - top + 9.0f, 2.5f, 0.8f);

    // nuppi: tumma grafiitti, raidan värinen viiva (ei kirkuvan vaalea)
    const Rectangle<float> cap (cx - 10.0f, pos - 6.0f, 20.0f, 12.0f);
    g.setColour (Colours::black.withAlpha (0.5f * alpha));
    g.fillRoundedRectangle (cap.translated (0.0f, 2.0f), 2.0f);
    g.setGradientFill (ColourGradient (capTop.withMultipliedAlpha (alpha), cap.getX(), cap.getY(),
                                       capBot.withMultipliedAlpha (alpha), cap.getX(), cap.getBottom(), false));
    g.fillRoundedRectangle (cap, 2.0f);
    g.setColour (Colour (0xff5e5d63).withMultipliedAlpha (alpha));
    g.drawRoundedRectangle (cap, 2.0f, 0.8f);
    g.setColour (s.findColour (Slider::thumbColourId).withMultipliedAlpha (alpha));
    g.fillRect (cap.getX() + 2.0f, pos - 1.0f, cap.getWidth() - 4.0f, 2.0f);
}

void JuniperLook::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox& box)
{
    const auto r = Rectangle<int> (w, h).toFloat().reduced (0.5f);
    g.setColour (lcdBg);
    g.fillRoundedRectangle (r, 3.0f);
    g.setColour (Colour (0xff3b2420));
    g.drawRoundedRectangle (r, 3.0f, 1.0f);
    // nuoli
    Path p;
    const float ax = w - 10.0f, ay = h * 0.5f;
    p.addTriangle (ax - 3.5f, ay - 2.0f, ax + 3.5f, ay - 2.0f, ax, ay + 2.5f);
    g.setColour (lcdInk.withAlpha (box.isEnabled() ? 0.9f : 0.3f));
    g.fillPath (p);
}

void JuniperLook::positionComboBoxText (ComboBox& box, Label& l)
{
    l.setBounds (4, 0, box.getWidth() - 16, box.getHeight());
    l.setFont (getComboBoxFont (box));
    l.setJustificationType (Justification::centredLeft);
}

Font JuniperLook::getComboBoxFont (ComboBox& box)
{
    return Font (FontOptions (Font::getDefaultMonospacedFontName(), jmin (13.0f, box.getHeight() * 0.62f), Font::bold));
}

Font JuniperLook::getPopupMenuFont()
{
    return Font (FontOptions (Font::getDefaultMonospacedFontName(), 14.0f, Font::bold));
}

void JuniperLook::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (r.translated (0, 1.5f), 2.0f);
    g.setGradientFill (ColourGradient ((down ? creamDark : over ? cream.brighter (0.1f) : cream), 0, r.getY(),
                                       creamDark, 0, r.getBottom(), false));
    g.fillRoundedRectangle (r, 2.0f);
}

// ---------------------------------------------------------------------------
ChoiceButtons::ChoiceButtons (RangedAudioParameter& p, StringArray l, Mode m)
    : param (p), labels (std::move (l)), mode (m),
      att (p, [this] (float v) { value = roundToInt (v); repaint(); }, nullptr)
{
    att.sendInitialUpdate();
}

int ChoiceButtons::preferredWidth() const
{
    return labels.size() * buttonWidth + (labels.size() - 1) * 3;
}

Rectangle<int> ChoiceButtons::buttonRect (int i) const
{
    const int n = labels.size();
    const int bw = (getWidth() - (n - 1) * 3) / jmax (1, n);
    return { i * (bw + 3), 10, bw, getHeight() - 10 };
}

void ChoiceButtons::paint (Graphics& g)
{
    for (int i = 0; i < labels.size(); ++i)
    {
        const auto r = buttonRect (i);
        bool on = false;
        if (mode == Normal) on = value == i;
        else if (mode == Toggle) on = value != 0;
        else on = (value & (1 << i)) != 0;

        // LED
        const auto led = Rectangle<float> ((float) r.getCentreX() - 3.0f, 1.0f, 6.0f, 6.0f);
        if (on)
        {
            g.setColour (ledOn.withAlpha (0.35f));
            g.fillEllipse (led.expanded (2.5f));
        }
        g.setColour (on ? ledOn : ledOff);
        g.fillEllipse (led);

        // nappi
        const auto br = r.toFloat().reduced (0.5f);
        g.setColour (Colours::black.withAlpha (0.55f));
        g.fillRoundedRectangle (br.translated (0, 1.5f), 2.0f);
        g.setGradientFill (ColourGradient (cream, 0, br.getY(), creamDark, 0, br.getBottom(), false));
        g.fillRoundedRectangle (br, 2.0f);
        g.setColour (Colour (0xff1c1b1a));
        g.setFont (uiFont (jmin (11.0f, br.getHeight() * 0.62f)));
        g.drawFittedText (labels[i], r.reduced (1, 0), Justification::centred, 1, 0.7f);
    }
}

void ChoiceButtons::mouseDown (const MouseEvent& e)
{
    for (int i = 0; i < labels.size(); ++i)
        if (buttonRect (i).expanded (1, 10).contains (e.getPosition()))
        {
            int v = i;
            if (mode == Toggle) v = value != 0 ? 0 : 1;
            else if (mode == Bits) v = value ^ (1 << i);
            att.setValueAsCompleteGesture ((float) v);
            return;
        }
}

// ---------------------------------------------------------------------------
void JuniperEditor::Stepper::paint (Graphics& g)
{
    const auto r = getLocalBounds().toFloat();
    const bool over = isMouseOver();
    g.setColour (lcdBg);
    g.fillRoundedRectangle (r.reduced (0.5f), 2.5f);
    g.setColour (Colour (0xff3b2420));
    g.drawRoundedRectangle (r.reduced (0.5f), 2.5f, 1.0f);
    Path p;
    const float cx = r.getCentreX(), cy = r.getCentreY(), w = 3.2f, h = 4.5f;
    if (dir < 0) p.addTriangle (cx + w * 0.6f, cy - h, cx + w * 0.6f, cy + h, cx - w, cy);
    else p.addTriangle (cx - w * 0.6f, cy - h, cx - w * 0.6f, cy + h, cx + w, cy);
    g.setColour (lcdInk.withAlpha (over ? 1.0f : 0.75f));
    g.fillPath (p);
}
void JuniperEditor::Stepper::mouseDown (const MouseEvent&)
{
    if (box == nullptr || box->getNumItems() == 0) return;
    const int n = box->getNumItems();
    box->setSelectedItemIndex ((box->getSelectedItemIndex() + dir + n) % n, sendNotificationSync);
}

// liukusäätimen kuva nimen tilalla: aaltomuodot (1 saha, 2 pulssi, 3 tuplasaha, 4 sub-kantti, 5 kohina)
static void drawIcon (Graphics& g, Rectangle<float> r, int icon)
{
    Path p;
    const float x0 = r.getX(), x1 = r.getRight(), y0 = r.getY(), y1 = r.getBottom(), w = r.getWidth();
    switch (icon)
    {
        case 1: p.startNewSubPath (x0, y1); p.lineTo (x0 + w * 0.5f, y0); p.lineTo (x0 + w * 0.5f, y1); p.lineTo (x1, y0); p.lineTo (x1, y1); break;
        case 2: p.startNewSubPath (x0, y1); p.lineTo (x0, y0); p.lineTo (x0 + w * 0.3f, y0); p.lineTo (x0 + w * 0.3f, y1); p.lineTo (x0 + w * 0.6f, y1);
                p.lineTo (x0 + w * 0.6f, y0); p.lineTo (x0 + w * 0.9f, y0); p.lineTo (x0 + w * 0.9f, y1); p.lineTo (x1, y1); break;
        case 3: p.startNewSubPath (x0, y1); p.lineTo (x0 + w * 0.25f, (y0 + y1) * 0.5f); p.lineTo (x0 + w * 0.25f, y1); p.lineTo (x0 + w * 0.5f, y0);
                p.lineTo (x0 + w * 0.5f, y1); p.lineTo (x0 + w * 0.75f, (y0 + y1) * 0.5f); p.lineTo (x0 + w * 0.75f, y1); p.lineTo (x1, y0); p.lineTo (x1, y1); break;
        case 4: p.startNewSubPath (x0, y0 + 2); p.lineTo (x0 + w * 0.5f, y0 + 2); p.lineTo (x0 + w * 0.5f, y1); p.lineTo (x1, y1); break;
        case 5:
        {
            uint32_t s = 7;
            p.startNewSubPath (x0, (y0 + y1) * 0.5f);
            for (int i = 1; i <= 14; ++i) { s = s * 1103515245u + 12345u; p.lineTo (x0 + w * i / 14.0f, y0 + (y1 - y0) * (float) ((s >> 16) & 255) / 255.0f); }
            break;
        }
        case 6:   // sini
            for (int i = 0; i <= 16; ++i) { const float x = x0 + w * i / 16.0f, y = (y0 + y1) * 0.5f - (y1 - y0) * 0.5f * std::sin (6.2831853f * i / 16.0f); if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y); }
            break;
        case 7: p.startNewSubPath (x0, (y0 + y1) * 0.5f); p.lineTo (x0 + w * 0.25f, y0); p.lineTo (x0 + w * 0.75f, y1); p.lineTo (x1, (y0 + y1) * 0.5f); break;   // kolmio
        default: return;
    }
    g.strokePath (p, PathStrokeType (1.6f, PathStrokeType::mitered, PathStrokeType::butt));
}

// ---------------------------------------------------------------------------
int JuniperEditor::Section::minWidth() const
{
    int s = 0;
    for (auto& it : strip) s += it.width;
    s += jmax (0, (int) strip.size() - 1) * 6;
    return jmax ((int) faders.size() * kCol, s, 56) + 2 * kPad;
}

JuniperEditor::Fader* JuniperEditor::fader (const char* pid, const char* label, Colour c)
{
    auto f = std::make_unique<Fader>();
    f->label = jp::u8 (label);
    f->slider.setSliderStyle (Slider::LinearVertical);
    f->slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    f->slider.setPopupDisplayEnabled (true, true, &content);
    f->slider.setColour (Slider::thumbColourId, c);
    f->att = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, pid, f->slider);
    if (auto* prm = proc.apvts.getParameter (pid))
        f->slider.setDoubleClickReturnValue (true, prm->convertFrom0to1 (prm->getDefaultValue()));
    content.addAndMakeVisible (f->slider);
    byId[pid] = &f->slider;
    faders.push_back (std::move (f));
    return faders.back().get();
}

ComboBox* JuniperEditor::combo (const char* pid, int)
{
    auto c = std::make_unique<ComboBox>();
    if (auto* prm = dynamic_cast<AudioParameterChoice*> (proc.apvts.getParameter (pid)))
        c->addItemList (prm->choices, 1);
    comboAtts.push_back (std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, pid, *c));
    content.addAndMakeVisible (*c);
    byId[pid] = c.get();
    Stepper* st[2];
    for (int i = 0; i < 2; ++i)
    {
        auto k = std::make_unique<Stepper>();
        k->box = c.get(); k->dir = i == 0 ? -1 : 1;
        k->setTooltip (jp::u8 (i == 0 ? "Edellinen" : "Seuraava"));
        content.addAndMakeVisible (*k);
        st[i] = k.get();
        steppers.push_back (std::move (k));
    }
    stepOf[c.get()] = { st[0], st[1] };
    combos.push_back (std::move (c));
    return combos.back().get();
}

ChoiceButtons* JuniperEditor::buttons (const char* pid, StringArray labels, int bw, ChoiceButtons::Mode m)
{
    auto b = std::make_unique<ChoiceButtons> (*proc.apvts.getParameter (pid), std::move (labels), m);
    b->buttonWidth = bw;
    content.addAndMakeVisible (*b);
    byId[pid] = b.get();
    buttonGroups.push_back (std::move (b));
    return buttonGroups.back().get();
}

JuniperEditor::Section& JuniperEditor::section (int row, const char* title, Colour c)
{
    rows[row].push_back ({ jp::u8 (title), c, {}, {}, {} });
    return rows[row].back();
}

JuniperEditor::JuniperEditor (JuniperProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&look);
    content.owner = this;
    addAndMakeVisible (content);

    // valikot saavat ◀ ▶ -kolmiot: leveys kasvaa niiden verran
    auto item = [] (Component* c, const char* cap, int w) { return StripItem { c, jp::u8 (cap), w + (dynamic_cast<ComboBox*> (c) ? 2 * kStep + 2 : 0) }; };
    auto bw = [] (ChoiceButtons* b) { return b->preferredWidth(); };
    const StringArray octs { "32'", "16'", "8'", "4'", "2'" };
    auto icon = [] (Fader* f, int i) { f->icon = i; return f; };

    // Rivit signaalin kulun mukaan:
    //   0 ääni syntyy: SÄVEL -> DCO 1 -> DCO 2 -> MIKSERI
    //   1 ääni muotoutuu: SUODIN -> ENV 1 (suotimen verho) -> ENV 2 / VCA -> ÄÄNET
    //   2 modulaatio ja soitto: LFO 1, LFO 2, SOINTU, ARP
    //   3 efektiketju äänen järjestyksessä: SÄRÖ / SAT -> EXCITER -> CHORUS -> PHASER -> DELAY -> KAIKU -> ULOS
    {
        auto& s = section (0, "SÄVEL", cYellow);
        s.faders = { fader ("glide", "GLIDE", cYellow), fader ("penvAmt", "P-ENV", cYellow), fader ("penvTime", "P-AIKA", cYellow),
                     fader ("bend", "BEND", cYellow), fader ("mwVib", "VIBR.", cYellow) };
        auto* gm = buttons ("glideMode", { "POIS", "AINA", "LEG" }, 34);
        auto* pd = buttons ("penvDest", { "1+2", "2" }, 30);
        s.strip = { item (gm, "GLIDE", bw (gm)), item (pd, "P-ENV", bw (pd)) };
    }
    for (int o = 0; o < 2; ++o)
    {
        const String pre = "o" + String (o + 1);
        auto& s = section (0, o == 0 ? "DCO 1" : "DCO 2", cRed);
        auto id = [&] (const char* suffix) { static std::list<std::string> keep; keep.push_back ((pre + suffix).toStdString()); return keep.back().c_str(); };
        s.faders = { icon (fader (id ("saw"), "SAHA", cRed), 1), icon (fader (id ("pulse"), "PULSSI", cRed), 2), icon (fader (id ("pwsaw"), "TUPLA", cRed), 3),
                     icon (fader (id ("sine"), "SINI", cRed), 6), icon (fader (id ("tri"), "KOLMIO", cRed), 7),
                     fader (id ("pw"), "LEVEYS", cRed), fader (id ("pwm"), "PWM", cRed), fader (id ("semi"), "VIRE", cRed),
                     fader (id ("fine"), "HIENO", cRed) };
        auto* ob = buttons (id ("oct"), octs, 24);
        auto* src = combo (id ("pwmSrc"));
        auto* su = buttons (id ("super"), { "SUPER" }, 48, ChoiceButtons::Toggle);
        s.strip = { item (ob, "OKTAAVI", bw (ob)), item (src, "PWM-LÄHDE", 62), item (su, "SAHA", 48) };
        auto* alpha = buttons (id ("alpha"), { "ALPHA" }, 46, ChoiceButtons::Toggle);
        s.strip.push_back (item (alpha, "PWM", 46));
        if (o == 1)
        {
            auto* sy = buttons ("sync", { "SYNC" }, 40, ChoiceButtons::Toggle);
            s.strip.push_back (item (sy, "OSC 1", 40));
        }
    }
    {
        auto& s = section (0, "MIKSERI", cOrange);
        s.faders = { fader ("lvl1", "DCO 1", cOrange), fader ("lvl2", "DCO 2", cOrange), icon (fader ("sub", "SUB", cOrange), 4),
                     icon (fader ("noise", "KOHINA", cOrange), 5), fader ("ssDet", "S-DET", cOrange), fader ("ssMix", "S-MIX", cOrange) };
        auto* al = buttons ("alias", { "ALIAS" }, 48, ChoiceButtons::Toggle);
        auto* st = buttons ("oscStart", { "VAP", "REUNA", "NOLLA" }, 40);
        s.strip = { item (al, "LOFI", 48), item (st, "ALKUVAIHE", bw (st)) };
    }
    {
        auto& s = section (1, "SUODIN", cRed);
        s.faders = { fader ("cutoff", "CUTOFF", cRed), fader ("reso", "RESO", cRed), fader ("drive", "DRIVE", cRed),
                     fader ("envAmt", "ENV 1", cRed), fader ("keyTrack", "KBD", cRed), fader ("velCut", "VEL", cRed),
                     fader ("luonne", "LUONNE", cRed) };
        auto* hp = buttons ("hpf", { "0", "1", "2", "3" }, 24);
        s.strip = { item (combo ("ftype"), "TYYPPI", 132), item (hp, "HPF", bw (hp)) };
    }
    {
        auto& s = section (1, "ENV 1 (SUODIN)", cOrange);
        s.faders = { fader ("e1a", "A", cOrange), fader ("e1d", "D", cOrange), fader ("e1s", "S", cOrange), fader ("e1r", "R", cOrange) };
    }
    {
        auto& s = section (1, "ENV 2 / VCA", cOrange);
        s.faders = { fader ("e2a", "A", cOrange), fader ("e2d", "D", cOrange), fader ("e2s", "S", cOrange), fader ("e2r", "R", cOrange),
                     fader ("velAmp", "VEL", cOrange) };
    }
    {
        auto& s = section (1, "ÄÄNET", cYellow);
        s.faders = { fader ("voices", "ÄÄNIÄ", cYellow), fader ("unison", "UNISON", cYellow), fader ("detune", "DETUNE", cYellow),
                     fader ("spread", "LEVEYS", cYellow), fader ("analog", "ANALOG", cYellow) };
        auto* vm = buttons ("vmode", { "POLY", "MONO", "LEG" }, 36);
        // v0.8 MORPH: modpyörä tai aftertouch liu'uttaa säätimet nykyisestä tallennettuun B-tilaan
        content.addAndMakeVisible (morphStore); content.addAndMakeVisible (morphClear);
        morphStore.setClickingTogglesState (false);
        morphStore.onClick = [this] { proc.storeMorphB(); morphStore.setToggleState (true, dontSendNotification); };
        morphClear.onClick = [this] { proc.clearMorphB(); morphStore.setToggleState (false, dontSendNotification); };
        s.strip = { item (vm, "TILA", bw (vm)), item (combo ("morphSrc"), "MORPH", 92), item (&morphStore, "", 96), item (&morphClear, "", 80) };
    }
    for (int l = 0; l < 2; ++l)
    {
        const String pre = "l" + String (l + 1);
        auto id = [&] (const char* suffix) { static std::list<std::string> keep; keep.push_back ((pre + suffix).toStdString()); return keep.back().c_str(); };
        auto& s = section (2, l == 0 ? "LFO 1" : "LFO 2", cBlue);
        // v0.8: LFO 1 -> exciter, LFO 2 -> cutoff (kummallakin oma tehtävä)
        s.faders = { fader (id ("rate"), "NOPEUS", cBlue), fader (id ("delay"), "VIIVE", cBlue), fader (id ("pitch"), "SÄVEL", cBlue),
                     l == 0 ? fader (id ("exc"), "EXCIT.", cBlue) : fader (id ("cut"), "CUTOFF", cBlue), fader (id ("amp"), "TASO", cBlue) };
        auto* sh = combo (id ("shape"));
        auto* sy = combo (id ("sync"));
        auto* rt = buttons (id ("retrig"), { "VAP", "NUO" }, 30);
        s.strip = { item (sh, "MUOTO", 66), item (sy, "TAHTI", 58), item (rt, "VAIHE", bw (rt)) };
    }
    {
        auto& s = section (2, "FM / RENGAS", cRed);   // v0.7
        s.faders = { fader ("fm", "FM", cRed), fader ("fmEnv", "ENV 1", cRed), fader ("ring", "RENGAS", cRed), fader ("shine", "LOISTE", cOrange) };
    }
    {
        auto& s = section (2, "SOINTU", cYellow);
        s.faders = { fader ("chord1", "OMA 1", cYellow), fader ("chord2", "OMA 2", cYellow), fader ("chord3", "OMA 3", cYellow) };
        s.strip = { item (combo ("chord"), "CHORD MEMORY", 104) };
    }
    {
        auto& s = section (2, "ARP", cYellow);
        s.faders = { fader ("arpOct", "OKT.", cYellow), fader ("arpGate", "GATE", cYellow) };
        auto* on = buttons ("arpOn", { "ARP" }, 34, ChoiceButtons::Toggle);
        auto* la = buttons ("arpLatch", { "LATCH" }, 44, ChoiceButtons::Toggle);
        s.strip = { item (on, "", 34), item (la, "", 44), item (combo ("arpMode"), "TILA", 96), item (combo ("arpRate"), "TAHTI", 50) };
    }
    {
        auto& s = section (3, "SÄRÖ / SATURAATIO", cBlue);
        s.faders = { fader ("dist", "SÄRÖ", cBlue), fader ("distTone", "SÄVY", cBlue), fader ("distMix", "MIX", cBlue),
                     fader ("satDrive", "SAT", cBlue), fader ("satChar", "LUONNE", cBlue) };
        s.strip = { item (combo ("distType"), "TYYPPI", 96), item (combo ("satModel"), "SATURAATIO", 80) };
    }
    {
        auto& s = section (3, "EXCITER", cTeal);
        s.faders = { fader ("excAmt", "MÄÄRÄ", cTeal), fader ("excHz", "TAAJUUS", cTeal) };
    }
    {
        auto& s = section (3, "CHORUS", cTeal);
        auto* ch = buttons ("chorus", { "I", "II" }, 32, ChoiceButtons::Bits);
        s.strip = { item (ch, "", bw (ch)) };
    }
    {
        auto& s = section (3, "PHASER", cTeal);
        s.faders = { fader ("phAmt", "MÄÄRÄ", cTeal), fader ("phFb", "FB", cTeal) };
        s.strip = { item (combo ("phRate"), "NOPEUS", 70) };
    }
    {
        auto& s = section (3, "DELAY", cTeal);
        s.faders = { fader ("dlFb", "FB", cTeal), fader ("dlDamp", "DAMP", cTeal), fader ("dlMix", "MIX", cTeal) };
        s.strip = { item (combo ("dlTime"), "AIKA", 52), item (combo ("dlMode"), "TILA", 74) };
    }
    {
        auto& s = section (3, "KAIKU", cTeal);
        s.faders = { fader ("rvTime", "PITUUS", cTeal), fader ("rvMix", "MIX", cTeal), fader ("rvWidth", "LEVEYS", cTeal) };
        s.strip = { item (combo ("rvType"), "TYYPPI", 92) };
    }
    {
        auto& s = section (3, "ULOS", cRed);
        s.faders = { fader ("volume", "VOL", cRed) };
    }

    // presetit
    for (int i = 0; i < proc.getNumPrograms(); ++i)
        presetBox.addItem (String (i + 1).paddedLeft ('0', 2) + "  " + proc.getProgramName (i), i + 1);
    presetBox.onChange = [this]
    {
        if (const int id = presetBox.getSelectedId(); id > 0)
            proc.setCurrentProgram (id - 1);
    };
    content.addAndMakeVisible (presetBox);
    auto step = [this] (int d)
    {
        const int n = proc.getNumPrograms();
        proc.setCurrentProgram ((proc.getCurrentProgram() + d + n) % n);
    };
    prevPreset.onClick = [step] { step (-1); };
    nextPreset.onClick = [step] { step (1); };
    content.addAndMakeVisible (prevPreset);
    content.addAndMakeVisible (nextPreset);

    content.addAndMakeVisible (page);
    page.onClick = [this] { showPage (! overview); };
    setTooltips();
    layoutContent();
    for (const auto& d : jp::defs())
        displayed.emplace_back (proc.apvts.getRawParameterValue (d.id), 0.0f);
    displayed.emplace_back (&proc.morphNow, 0.0f);
    showPage (true);
    syncPresetBox();
    updateEnables();

    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) contentW / contentH);
    setResizeLimits (contentW * 55 / 100, contentH * 55 / 100, contentW * 3 / 2, contentH * 3 / 2);
    setSize (contentW * 85 / 100, contentH * 85 / 100);
    startTimerHz (20);
}

JuniperEditor::~JuniperEditor()
{
    setLookAndFeel (nullptr);
}

void JuniperEditor::layoutContent()
{
    // osioiden leveydet: vähimmäisleveys, ja ylimääräinen tila jaetaan rivin osioille tasan
    int need = 0;
    for (auto& r : rows)
    {
        int w = 0;
        for (auto& s : r) w += s.minWidth();
        w += ((int) r.size() - 1) * kGap;
        need = jmax (need, w);
    }
    contentW = need + 2 * kMargin;
    contentH = kHeader + kRows * kRowH + (kRows - 1) * kGap + kMargin;
    content.setBounds (0, 0, contentW, contentH);

    for (int ri = 0; ri < kRows; ++ri)
    {
        auto& r = rows[ri];
        int w = 0;
        for (auto& s : r) w += s.minWidth();
        w += ((int) r.size() - 1) * kGap;
        const int extra = need - w;
        int x = kMargin;
        const int y = kHeader + ri * (kRowH + kGap);
        for (size_t i = 0; i < r.size(); ++i)
        {
            auto& s = r[i];
            const int sw = s.minWidth() + extra / (int) r.size() + ((int) i < extra % (int) r.size() ? 1 : 0);
            s.bounds = { x, y, sw, kRowH };
            x += sw + kGap;

            // nauha (napit ja valitsimet)
            auto strip = Rectangle<int> (s.bounds.getX() + kPad, y + kBarH + 4, sw - 2 * kPad, kStripH);
            int sx = strip.getX();
            for (auto& it : s.strip)
            {
                const bool isCombo = dynamic_cast<ComboBox*> (it.comp) != nullptr;
                const int top = strip.getY() + 13;
                if (isCombo)
                {
                    auto* cb = static_cast<ComboBox*> (it.comp);
                    const auto st = stepOf[cb];
                    st.first->setBounds (sx, top + 6, kStep, 22);
                    cb->setBounds (sx + kStep + 1, top + 6, it.width - 2 * kStep - 2, 22);
                    st.second->setBounds (sx + it.width - kStep, top + 6, kStep, 22);
                }
                else it.comp->setBounds (sx, top, it.width, strip.getBottom() - top);
                sx += it.width + 6;
            }
            // liukusäätimet tasavälein
            const int n = (int) s.faders.size();
            if (n > 0)
            {
                const int fw = (sw - 2 * kPad) / n;
                const int fy = y + kBarH + 4 + kStripH + kLabelH + 6;
                for (int k = 0; k < n; ++k)
                    s.faders[(size_t) k]->slider.setBounds (s.bounds.getX() + kPad + k * fw + (fw - kCol) / 2, fy, kCol,
                                                            s.bounds.getBottom() - fy - 8);
            }
        }
    }
    // otsikkoalue: presetti-LCD oikealla
    page.setBounds (contentW - kMargin - 560, 20, 162, 30);
    presetBox.setBounds (contentW - kMargin - 380, 20, 300, 30);
    prevPreset.setBounds (contentW - kMargin - 72, 20, 34, 30);
    nextPreset.setBounds (contentW - kMargin - 34, 20, 34, 30);
}

namespace
{
struct Group
{
    const char* title;
    Colour colour;
    const char* ids[4];
    const char* labels[4];
};
const Group groups[] = {
    { "01   Äänilähteet", cRed, { "lvl1","lvl2","sub","noise" }, { "DCO 1","DCO 2","Sub","Kohina" } },
    { "02   Sointi", cOrange, { "fm","fmEnv","e1d","shine" }, { "FM","ENV 1 → FM","ENV 1 lasku","Loiste" } },
    { "03   Stereo", cYellow, { "unison","detune","spread","analog" }, { "Unison","Epävire","Leveys","Analogisuus" } },
    { "04   Suodin", cOrange, { "cutoff","reso","envAmt","drive" }, { "Taajuus","Resonanssi","ENV 1","Drive" } },
    { "05   Voimakkuus", cTeal, { "e2a","e2d","e2s","e2r" }, { "Nousu","Lasku","Pito","Vapautus" } },
    { "06   Tila ja lähtö", cBlue, { "excAmt","dlMix","rvMix","volume" }, { "Exciter","Viive","Kaiku","Taso" } }
};

Rectangle<int> groupArea (int i, int w, int h)
{
    const int cw = (w - 2 * kMargin - 2 * kGap) / 3;
    const int ch = (h - kHeader - kMargin - kGap) / 2;
    return { kMargin + (i % 3) * (cw + kGap), kHeader + (i / 3) * (ch + kGap), cw, ch };
}
}

void JuniperEditor::showPage (bool simple)
{
    overview = simple;
    for (auto& row : rows)
        for (auto& s : row)
        {
            for (auto* f : s.faders) f->slider.setVisible (! simple);
            for (auto& it : s.strip) it.comp->setVisible (! simple);
        }
    for (auto& step : steppers) step->setVisible (! simple);
    if (! simple) layoutContent();
    else for (int i = 0; i < 6; ++i)
    {
        const auto area = groupArea (i, contentW, contentH);
        for (int j = 0; j < 4; ++j)
        {
            auto* slider = byId.at (groups[i].ids[j]);
            slider->setBounds (area.getX() + (2*j+1) * area.getWidth() / 8 - 30,
                               area.getY() + 143, 60, area.getHeight() - 208);
            slider->setVisible (true);
        }
    }
    page.setButtonText (simple ? "KOKO PANEELI" : jp::u8 ("YLEISNÄKYMÄ"));
    content.repaint();
}

void JuniperEditor::paintOverview (Graphics& g)
{
    auto val = [this] (String id) { return proc.apvts.getRawParameterValue (id)->load(); };
    auto wave = [&] (String prefix)
    {
        StringArray names;
        if (val (prefix + "saw") > 0) names.add (val (prefix + "super") ? "super" : "saha");
        if (val (prefix + "pulse") > 0) names.add ("pulssi");
        if (val (prefix + "pwsaw") > 0) names.add (val (prefix + "alpha") ? "Alpha PWM" : "tupla");
        if (val (prefix + "sine") > 0) names.add ("sini");
        if (val (prefix + "tri") > 0) names.add ("kolmio");
        return names.isEmpty() ? String ("-") : names.joinIntoString ("+");
    };
    StringArray effects;
    if (val ("distMix")) effects.add (jp::u8 ("Särö"));
    if (val ("satModel")) effects.add ("Sat");
    if (val ("chorus")) effects.add ("Chorus");
    if (val ("phAmt")) effects.add ("Phaser");
    if (val ("excAmt")) effects.add ("Exciter");
    if (val ("dlMix")) effects.add ("Viive");
    if (val ("rvMix")) effects.add ("Kaiku");
    const bool fm = (val ("fm") || val ("fmEnv")) && (val ("o2sine") || val ("o2tri")) && val ("lvl2");
    const String info[] = {
        "1  " + wave ("o1") + "    /    2  " + wave ("o2"),
        (fm ? jp::u8 ("DCO 1 → DCO 2") : String ("FM pois")) + (val ("shine") ? jp::u8 ("    ·    ENV 1 → Loiste") : String()),
        String (roundToInt (val ("unison"))) + jp::u8 (" × unison    ·    ") + String (roundToInt (val ("voices"))) + jp::u8 (" äänen raja"),
        proc.apvts.getParameter ("ftype")->getCurrentValueAsText(),
        jp::u8 ("ENV 2 → VCA    ·    Morph ") + String (roundToInt (100 * proc.morphNow.load())) + " %",
        effects.isEmpty() ? String ("Kuiva") : effects.joinIntoString (jp::u8 ("  ·  "))
    };
    for (int i = 0; i < 6; ++i)
    {
        const auto area = groupArea (i, contentW, contentH);
        const auto& group = groups[i];
        g.setColour (Colour (0xff17181b));
        g.fillRoundedRectangle (area.toFloat(), 9.0f);
        g.setColour (group.colour);
        g.fillRect (area.getX()+20, area.getY()+21, 5, 28);
        g.setColour (ink);
        g.setFont (uiFont (27));
        g.drawText (jp::u8 (group.title), area.getX()+37, area.getY()+14, area.getWidth()-50, 40, Justification::centredLeft);
        g.setColour (creamDark);
        g.setFont (uiFont (19, false));
        g.drawFittedText (info[i], area.reduced (20, 0).withTrimmedTop (54).withHeight (42), Justification::centredLeft, 2);
        for (int j = 0; j < 4; ++j)
        {
            const int w = area.getWidth()/4, x = area.getX()+j*w;
            g.setColour (ink);
            g.setFont (uiFont (18));
            g.drawFittedText (jp::u8 (group.labels[j]), x, area.getY()+105, w, 26, Justification::centred, 1);
            const auto* id = group.ids[j];
            g.setColour (group.colour.brighter (0.45f));
            g.setFont (uiFont (21));
            g.drawText (jp::formatValue (jp::findDef (id)->fmt, val (id)), x, area.getBottom()-52, w, 30, Justification::centred);
        }
    }
}

void JuniperEditor::resized()
{
    const float sc = (float) getWidth() / (float) contentW;
    content.setTransform (AffineTransform::scale (sc));
}

void JuniperEditor::paint (Graphics& g)
{
    g.fillAll (headerBg);
}

void JuniperEditor::paintContent (Graphics& g)
{
    // paneeli
    g.setGradientFill (ColourGradient (panelTop, 0, 0, panelBot, 0, (float) contentH, false));
    g.fillAll();

    // otsikko: puupäädyn sijaan tumma kaista, nimi ja Juno-60:n väriraidat
    g.setColour (headerBg);
    g.fillRect (0, 0, contentW, kHeader - 10);
    g.setColour (ink);
    g.setFont (Font (FontOptions (40.0f, Font::bold | Font::italic)));
    g.drawText ("JUNIPER", kMargin + 4, 8, 260, 48, Justification::centredLeft);
    g.setColour (dim);
    g.setFont (uiFont (12.0f));
    g.drawText (jp::u8 ("POLYFONINEN SYNTETISAATTORI  ·  v" JP_VERSION), kMargin + 236, 30, 330, 20, Justification::centredLeft);

    const Colour stripes[] = { cRed, cOrange, cYellow, cBlue };
    for (int i = 0; i < 4; ++i)
    {
        g.setColour (stripes[i]);
        g.fillRect (0, kHeader - 18 + i * 2, contentW, 2);
    }

    // ääni-LEDit (16)
    {
        const int x0 = kMargin + 590, y0 = 22;
        g.setColour (dim);
        g.setFont (uiFont (10.0f));
        g.drawText (jp::u8 ("ÄÄNET"), x0, y0 - 2, 60, 12, Justification::centredLeft);
        for (int i = 0; i < 16; ++i)
        {
            const auto r = Rectangle<float> ((float) (x0 + i * 14), (float) (y0 + 14), 7.0f, 7.0f);
            const bool on = i < lit;
            if (on) { g.setColour (ledOn.withAlpha (0.3f)); g.fillEllipse (r.expanded (2.5f)); }
            g.setColour (on ? ledOn : ledOff);
            g.fillEllipse (r);
        }
    }

    if (overview) { paintOverview (g); return; }

    // osiot
    for (auto& r : rows)
        for (auto& s : r)
        {
            const auto b = s.bounds.toFloat();
            g.setColour (Colour (0xff1d1d20));
            g.fillRoundedRectangle (b, 4.0f);
            g.setColour (Colour (0xff35353a));
            g.drawRoundedRectangle (b.reduced (0.5f), 4.0f, 1.0f);
            const auto bar = s.bounds.withHeight (kBarH).toFloat();
            g.setColour (s.colour);
            g.fillRoundedRectangle (bar, 4.0f);
            g.fillRect (bar.withTrimmedTop (6.0f));
            g.setColour (Colour (0xff141414));
            g.setFont (uiFont (12.5f));
            g.drawText (s.title, s.bounds.withHeight (kBarH).reduced (8, 0), Justification::centredLeft);

            // nauhan otsikot
            g.setColour (dim.brighter (0.2f));
            g.setFont (uiFont (11.5f));
            for (auto& it : s.strip)
                if (it.caption.isNotEmpty())
                    g.drawText (it.caption, it.comp->getX() - (dynamic_cast<ComboBox*> (it.comp) ? kStep + 3 : 2), it.comp->getY() - (dynamic_cast<ComboBox*> (it.comp) ? 19 : 13),
                                it.width + 20, 13, Justification::centredLeft);

            // liukusäädinten nimet
            g.setColour (ink);
            g.setFont (uiFont (13.0f));
            for (auto* f : s.faders)
            {
                const auto sb = f->slider.getBounds();
                const auto lr = Rectangle<int> (sb.getX() - 6, sb.getY() - kLabelH - 4, sb.getWidth() + 12, kLabelH);
                g.setColour (f->slider.isEnabled() ? ink : ink.withAlpha (0.3f));
                if (f->icon > 0) drawIcon (g, lr.toFloat().withSizeKeepingCentre (24.0f, 12.0f).translated (2.0f, 0.0f), f->icon);
                else g.drawFittedText (f->label, lr, Justification::centred, 1, 0.75f);
            }
            // chorus: Junon iso kyltti
            if (s.faders.empty() && s.title == "CHORUS")
            {
                g.setColour (dim);
                g.setFont (uiFont (10.0f, false));
                g.drawFittedText (jp::u8 ("I = hidas\nII = syvempi\nI+II = nopea\nvärinä"),
                                  s.bounds.reduced (kPad).withTrimmedTop (kBarH + kStripH + 16), Justification::topLeft, 6);
            }
        }
}

void JuniperEditor::syncPresetBox()
{
    presetBox.setSelectedId (proc.getCurrentProgram() + 1, dontSendNotification);
}

// LUONNE vain suotimille, jotka käyttävät sitä (SEM, Z-plane, Villapaita, Avaruusradio)
void JuniperEditor::updateEnables()
{
    if (auto* ft = proc.apvts.getRawParameterValue ("ftype"))
    {
        const int t = roundToInt (ft->load());
        const bool on = t == jp::fSem || t == jp::fZPlane || t == jp::fVillapaita || t == jp::fAvaruusradio;
        if (auto it = byId.find ("luonne"); it != byId.end() && it->second->isEnabled() != on) { it->second->setEnabled (on); content.repaint(); }
    }
}

void JuniperEditor::timerCallback()
{
    if (overview)
    {
        bool changed = false;
        for (auto& entry : displayed)
        {
            const float value = entry.first->load();
            if (value != entry.second) { entry.second = value; changed = true; }
        }
        if (changed) content.repaint (0, kHeader, contentW, contentH - kHeader);
    }
    const int stamp = proc.programChanged.load();
    if (stamp != lastProgramStamp) { lastProgramStamp = stamp; syncPresetBox(); }
    if (morphStore.getToggleState() != proc.hasMorphB()) morphStore.setToggleState (proc.hasMorphB(), dontSendNotification);
    updateEnables();
    const int l = jmin (16, proc.voicesLit.load());
    if (l != lit) { lit = l; content.repaint (kMargin + 580, 10, 240, 40); }
}

void JuniperEditor::setTooltips()
{
    auto tip = [this] (const char* id, const char* text)
    {
        if (auto it = byId.find (id); it != byId.end())
            if (auto* t = dynamic_cast<SettableTooltipClient*> (it->second))
                t->setTooltip (jp::u8 (text));
    };
    for (const char* o : { "o1", "o2" })
    {
        const std::string p (o);
        tip ((p + "saw").c_str(), "Sahan taso.");
        tip ((p + "pulse").c_str(), "Pulssin taso. Leveys ja PWM muuttavat pulssin leveyttä.");
        tip ((p + "alpha").c_str(), "ALPHA vaihtaa kolmannen aallon Tuplasta oktaavipulssilla katkottuun sahaan. Nosta kolmatta liukua ja säädä leveyttä tai PWM:ää.");
        tip ((p + "pwsaw").c_str(), "PWM-sahan taso. ALPHA päällä katkottu saha. Tupla: kaksi sahaa, joiden välimatka seuraa leveyttä. Leveys 0 = oktaavi ylös, "
                                    "ylös vedettynä yksi saha, jossa on pieni lovi. PWM liikuttaa sitä, ja tästä syntyy hooverin sahaava pinta.");
        tip ((p + "pw").c_str(), "Pulssin ja tuplasahan leveys: 0 = kantti, 10 = kapea. Sinillä sisäinen FM (Nord Lead 3:n Dual Sine -henkinen): 0 = puhdas sini, ylös vedettynä kirkkaampi, sahamainen. PWM liikuttaa myös tätä.");
        tip ((p + "pwm").c_str(), "Leveyden modulaation määrä. Lähde valitaan PWM-LÄHDE-valitsimesta.");
        tip ((p + "pwmSrc").c_str(), "PWM:n lähde: LFO 1, LFO 2, ENV 1 tai Käsi (ei modulaatiota, vain LEVEYS).");
        tip ((p + "oct").c_str(), "Oktaavi (jalkamitat kuten urkupilleissä): 16' = oktaavi alas, 8' = normaali, 4' = oktaavi ylös.");
        tip ((p + "semi").c_str(), "Viritys puolisävelinä (±24).");
        tip ((p + "fine").c_str(), "Hienoviritys sentteinä. DCO 2:n pieni poikkeama tekee leveän huojunnan.");
    }
    tip ("o1super", "SUPER: DCO 1:n saha muuttuu JP-8000-tyyliseksi supersahaksi (7 sahaa). Sahan taso säätää sen voimakkuutta, "
                    "S-DET ja S-MIX mikserissä sen hajontaa ja sivusahojen osuutta.");
    tip ("o2super", "SUPER: DCO 2:n saha muuttuu supersahaksi. Toimii myös syncin kanssa.");
    tip ("alias", "ALIAS: oskillaattorit ilman kaistarajausta, jolloin korkeat yläsävelet laskostuvat (lofi-kiilto). "
                  "Supersaha menee JP-8000-tilaan: naiivit sahat ja JP:n ylipäästö perustaajuudella, kuten alkuperäisessä.");
    tip ("ssDet", "Supersahan detune: alussa loiva, lopussa jyrkkä kuten JP-8000:ssa (puolivälissä vielä pehmeä padi).");
    tip ("ssMix", "Supersahan mix: keskisahan ja kuuden sivusahan suhde.");
    tip ("sync", "Hard sync: DCO 1 aloittaa DCO 2:n jakson alusta. Kuuluu, kun DCO 2 on viritetty ylemmäs. Kokeile P-ENV:iä kohteella 2.");
    tip ("lvl1", "DCO 1:n taso."); tip ("lvl2", "DCO 2:n taso.");
    tip ("sub", "Sub-oskillaattori: kantti oktaavin (tai kaksi) DCO 1:n alapuolella, kuten Junossa.");
    tip ("satModel", "Saturaatio särön jälkeen, ennen chorusta. Nauha = hystereesi ja esikorostus: diskantti puristuu ensin (LUONNE = alibias). "
                     "Putki = triodi, parilliset harmoniset (LUONNE = biasin siirtymä kovalla soitolla). Muuntaja = vain basso kyllästyy "
                     "(LUONNE = jakotaajuus 60–300 Hz). Konsoli = hyvin lievä väri. SAT ei nosta tasoa, vain säröä.");
    tip ("oscStart", "Oskillaattorien alkuvaihe uudella nuotilla (legato jatkaa aina). VAP = vapaa kuten Junossa, isku vaihtelee. "
                     "REUNA = joka nuotti alkaa sahan reunasta: terävä ja aina samanlainen isku (psytrance-basso kickin perään). "
                     "NOLLA = pehmeä, napsuton alku, aina samanlainen. Koskee DCO:ita, supersahaa ja subia.");
    tip ("subOct", "Sub oktaavin (−1) tai kahden oktaavin (−2) alapuolella.");
    tip ("noise", "Valkoinen kohina.");
    for (auto* o : { "o1", "o2" })
    {
        tip ((std::string (o) + "sine").c_str(), "Siniaalto. FM:n kantoaalto (DCO 2) ja modulaattori (DCO 1): kellot, sähköpianot, lasiset äänet.");
        tip ((std::string (o) + "tri").c_str(), "Kolmioaalto: pehmeä, vain parittomat yläsävelet. FM vaikuttaa myös DCO 2:n kolmioon.");
    }
    tip ("l1exc", "LFO 1 -> exciterin taajuus (± oktaavia). Exciterin MÄÄRÄ pitää olla auki. Hidas LFO = kirkkaus hengittää, tahdistettu = rytminen kimallus. Globaali: sama kaikille äänille. (LFO 2 hoitaa cutoffin.)");
    tip ("morphSrc", "MORPH: modpyörä tai aftertouch liu'uttaa kaikki liukusäätimet nykyisistä asennoista (A) tallennettuun B-tilaan. Valinnat ja napit eivät muutu. Kuten Nord Leadin morph: yksi ele muuttaa montaa asiaa kerralla. Vibrato tulee modpyörästä myös (SÄVEL: VIBR.), vedä se nollaan, jos morph käyttää pyörää.");
    tip ("dlDamp", "Delayn toistojen diskantin vaimennus: 0 = kirkas (20 kHz), 40 % = ennen kiinteä 7 kHz, ylhäällä tumma (1,4 kHz). Jokainen toisto tummuu lisää.");
    tip ("fm", "FM: DCO 1 moduloi DCO 2:n sinin ja kolmion vaihetta (saha ja pulssit eivät muutu). DCO 1:n tason voi vetää mikserissä nollaan, modulaatio toimii silti. Viritys ratkaisee sävyn: DCO 2 kokonaisen kerrannaisen päässä (esim. DCO 1 32', DCO 2 8' +12 = 8:1) = harmoninen, kirkas kello; muu väli (esim. +7 tai +3,5 st) = epäharmoninen, metallinen. HIENO muutaman sentin sivuun = huojuva.");
    tip ("fmEnv", "ENV 1:n vaikutus FM-määrään (±). Pluck ja kello: FM 0, ENV 1 ylös ja ENV 1:lle lyhyt decay: isku on kirkas ja häntä puhdistuu.");
    tip ("shine", "Itsenäinen oktaavikerros. ENV 1 muotoilee kirkkautta, Leveys erottaa parit stereossa myös yhdellä äänellä.");
    tip ("ring", "Rengasmodulaatio: DCO 1 x DCO 2 mikseriin (summa- ja erotustaajuudet). Sinien kvintti tai epävireinen väli = kellomainen, metallinen.");
    tip ("glide", "Portamento: aika, jossa sävel liukuu edellisestä nuotista uuteen.");
    tip ("glideMode", "POIS = ei liukua, AINA = jokainen nuotti liukuu, LEG = liukuu vain päällekkäin soitettaessa.");
    tip ("penvAmt", "Pitch-envelope: sävel alkaa näin monta puolisäveltä sivussa ja palaa paikalleen P-AIKA:ssa. Hooverissa negatiivinen.");
    tip ("penvTime", "Pitch-envelopen paluuaika.");
    tip ("penvDest", "Pitch-envelopen kohde: molemmat oskillaattorit tai vain DCO 2 (sync-pyyhkäisyt).");
    tip ("bend", "Pitch bend -alue puolisävelinä. Hooveriin iso, esim. 12.");
    tip ("mwVib", "Modulaatiopyörä lisää LFO 1:n vibratoa tämän verran (puolisäveliä).");
    for (const char* l : { "l1", "l2" })
    {
        const std::string p (l);
        tip ((p + "rate").c_str(), "LFO:n nopeus, kun TAHTI = Vapaa.");
        tip ((p + "delay").c_str(), "Viive: LFO alkaa vasta tämän jälkeen ja voimistuu pehmeästi (Junon LFO delay).");
        tip ((p + "pitch").c_str(), "LFO -> sävel (vibrato), puolisävelinä.");
        tip ((p + "cut").c_str(), "LFO -> cutoff, oktaaveina (± suunta).");
        tip ((p + "amp").c_str(), "LFO -> taso (tremolo).");
        tip ((p + "shape").c_str(), "LFO:n aaltomuoto.");
        tip ((p + "sync").c_str(), "Tahdistus isännän tempoon. Vapaa = NOPEUS-liukusäädin.");
        tip ((p + "retrig").c_str(), "VAP = yksi yhteinen LFO kaikille äänille. NUO = jokaisella äänellä oma LFO, joka alkaa nuotin alussa.");
    }
    tip ("ftype", "Suodintyyppi kirjastosta. IR3109 = Junon oma. Moog lämmin, SEM pehmeä (LUONNE = LP-lovi-HP), MS-20 (Korg35) kirkuu pehmeästi ja kohisee, MS-20 (OTA) kirkuu kovempaa ja rosoisemmin, MRG LPF/a = hapan 18 + 6 dB (resonanssi ohentaa bassoa, DRIVE tuo sen takaisin ja kyllästyy nopeasti), Polivoks rämisee, "
                  "Wasp surisee, Steiner-Parker kirkuu aggressiivisesti, VCS3 ohut ja huojuva, Z-plane = E-mun morph (LUONNE), Serge = soiva "
                  "kaistanpäästö, Kumiankka = 303, Villapaita (LUONNE = acid), Katkarapu LP/BP/HP, Avaruusradio = vokaalisuodin "
                  "(cutoff valitsee vokaalin, LUONNE = mutina, DRIVE = huono kuuluvuus). Muovi (2002) = tahallisesti 2000-luvun alun "
                  "\"muovinen\" digitaalinen suodin vertailukohdaksi: biquad 12/24 dB tai musicdsp-Moog, porrastuu moduloidessa, "
                  "kova leikkaus (DRIVE).");
    tip ("hpf", "Junon HPF: 0 = bassokorostus, 1 = ohi, 2 ja 3 = ohentaa alapäätä.");
    tip ("cutoff", "Suotimen rajataajuus."); tip ("reso", "Resonanssi.");
    tip ("drive", "Suotimen sisäinen särö / tulovahvistus (riippuu tyypistä).");
    tip ("envAmt", "ENV 1 -> cutoff. Keskeltä alas = käänteinen verho.");
    tip ("keyTrack", "Näppäinseuranta: cutoff seuraa soitettua säveltä (10 = täysin).");
    tip ("velCut", "Velocity -> cutoff: kovempi isku avaa suodinta.");
    tip ("luonne", "Tyypin oma lisäsäädin: SEM LP-lovi-HP, Z-plane morph, Villapaita acid, Avaruusradio mutina. Muilla suotimilla himmennetty (ei vaikutusta).");
    tip ("velAmp", "Velocity -> taso. 0 = kaikki nuotit yhtä kovaa.");
    tip ("vmode", "POLY = soinnut, MONO = yksi ääni (uusi nuotti aloittaa verhot), LEG = yksi ääni, päällekkäiset nuotit eivät aloita verhoja uudelleen.");
    tip ("voices", "Polyfonia: soivien äänten enimmäismäärä (1–16).");
    tip ("unison", "Unison: jokainen ääni soittaa näin monta toisistaan hieman epävireistä oskillaattoriparia.");
    tip ("detune", "Unisonin epävireisyys.");
    tip ("spread", "Unisonin stereoleveys.");
    tip ("analog", "Analogisuus: jokaisella äänellä oma 'äänikortti' (pieni virityksen, cutoffin ja verhojen poikkeama), oskillaattorien hidas "
                   "ryömintä ja suotimien komponenttihajonta. 0 = digitaalisen tarkka.");
    tip ("distType", "Särön tyyppi (kirjaston pedaalimallit)."); tip ("distMix", "Särö-mix: 0 = ei säröä.");
    tip ("chorus", "Junon chorus: I, II tai molemmat (I+II = nopea värinä). Molemmat pois = ei chorusta.");
    tip ("phAmt", "Phaser (tahdistettu tempoon). 0 = pois.");
    tip ("dlTime", "Delayn aika tempon mukaan."); tip ("dlMix", "Delay-mix: 0 = pois.");
    tip ("rvType", "SALI = FDN-halli, LEVY = Dattorron levykaiku, HUONE = varhaiset heijastukset, JOUSI = jousikaiku, MUSTA AUKKO = valtava moduloitu tila, MERI = iso halli (REV Ocean -henkinen).");
    tip ("rvWidth", "Kaiun stereoleveys: 0 = mono, 100 % = täysi. Kuiva ääni ei muutu.");
    tip ("chord", "Chord memory: yksi kosketin soittaa soinnun (rave- ja trance-stabit). Toimii poly-tilassa. OMA = lisäsävelet OMA 1–3 -säätimistä.");
    tip ("chord1", "Oman soinnun lisäsävel puolisävelinä perussävelen päälle (0 = ei)."); tip ("chord2", "Oman soinnun lisäsävel (0 = ei)."); tip ("chord3", "Oman soinnun lisäsävel (0 = ei)."); tip ("rvMix", "Kaiku-mix: 0 = pois.");
    tip ("excAmt", "Exciter: diskanttikaista särötetään (tasosta riippumatta) ja lisätään takaisin: uusia yläsäveliä TAAJUUDEN yläpuolelle, "
                   "\"ilmaa\" ja läsnäoloa myös tummaan ääneen. Ketjussa phaserin jälkeen, ennen delayta ja kaikua. 0 = pois.");
    tip ("excHz", "Exciterin taajuus: tämän yläpuolinen kaista särötetään. Matala (1-2 kHz) = karhea, korkea (6-10 kHz) = ilmava.");
    tip ("arpOn", "Arpeggiaattori: pidetyt koskettimet soivat vuorotellen TAHDIN mukaan (isännän tempo). Sointu (chord memory) toimii myös.");
    tip ("arpLatch", "LATCH: koskettimet jäävät soimaan irrottamisen jälkeen. Uusi ote (kaikki irti, sitten uudet) korvaa edellisen.");
    tip ("arpMode", "Järjestys: ylös, alas, ylös-alas (päät kerran), satunnainen tai soittojärjestys.");
    tip ("arpRate", "Askeleen pituus (T = trioli). Isännän soittaessa askeleet osuvat tahtiin.");
    tip ("arpOct", "Oktaavit: 1-4 (kuvio toistuu oktaavin ylempänä).");
    tip ("arpGate", "Nuotin pituus askeleesta: lyhyt = staccato, 100 % = legato.");
    presetBox.setTooltip (jp::u8 ("Tehdaspresetit. Nuolet selaavat."));
}

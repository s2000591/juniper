#pragma once
// APVTS-layout ParamDefs.h:n määrittelyistä
#include <juce_audio_processors/juce_audio_processors.h>
#include "ParamDefs.h"

namespace jp
{
inline juce::String u8 (const char* s) { return juce::String::fromUTF8 (s); }

inline juce::String formatValue (Fmt f, float x)
{
    using juce::String;
    using juce::roundToInt;
    switch (f)
    {
        case fmPct: return String (roundToInt (x * 100.0f)) + " %";
        case fmBi: return (x > 0.005f ? "+" : "") + String (roundToInt (x * 100.0f));
        case fmHz:
            if (x >= 1000.0f) return String (x / 1000.0f, 2) + " kHz";
            if (x >= 100.0f) return String (roundToInt (x)) + " Hz";
            if (x >= 10.0f) return String (x, 1) + " Hz";
            return String (x, 2) + " Hz";
        case fmSec: return x < 1.0f ? String (roundToInt (x * 1000.0f)) + " ms" : String (x, 2) + " s";
        case fmSt: return (x > 0.005f ? "+" : "") + String (x, std::abs (x - std::round (x)) < 0.01f ? 0 : 2) + " st";
        case fmCents: return (x > 0.05f ? "+" : "") + String (roundToInt (x)) + " c";
        case fmOct: return (x > 0.005f ? "+" : "") + String (x, 2) + " okt";
        case fmDb: return (x > 0.05f ? "+" : "") + String (x, 1) + " dB";
        case fmInt: return String (roundToInt (x));
        default: return String (x, 2);
    }
}

inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> v;
    // Keep the original A and B automation indices.
    for (bool extra : { false, true })
    for (bool second : { false, true })
    for (const auto& d : defs())
    {
        if (extended (d) != extra) continue;
        if (second && ! perLayer (d.id)) continue;
        const ParameterID pid { (second ? String ("B_") : String()) + d.id, 1 };
        const String label = (second ? String ("B ") : String()) + u8 (d.name);
        if (d.fmt == fmChoice)
        {
            StringArray names;
            for (auto* n : *d.choices) names.add (u8 (n));
            v.push_back (std::make_unique<AudioParameterChoice> (pid, label, names, (int) d.def));
        }
        else if (d.fmt == fmBool)
            v.push_back (std::make_unique<AudioParameterBool> (pid, label, d.def > 0.5f));
        else if (d.fmt == fmInt)
            v.push_back (std::make_unique<AudioParameterInt> (pid, label, (int) d.lo, (int) d.hi, (int) d.def));
        else
        {
            NormalisableRange<float> r (d.lo, d.hi);
            if (d.centre < 0.0f)
                r = NormalisableRange<float> (d.lo, d.hi,
                    [] (float a, float b, float x) { return a * std::pow (b / a, x); },
                    [] (float a, float b, float y) { return std::log (y / a) / std::log (b / a); });
            else if (d.centre > 0.0f)
                r.setSkewForCentre (d.centre);
            if (d.fmt == fmSt && (std::string (d.id).find ("semi") != std::string::npos))
                r.interval = 1.0f;
            const Fmt f = d.fmt;
            auto attr = AudioParameterFloatAttributes().withStringFromValueFunction ([f] (float x, int) { return formatValue (f, x); });
            v.push_back (std::make_unique<AudioParameterFloat> (pid, label, r, d.def, attr));
        }
    }
    return { v.begin(), v.end() };
}
} // namespace jp

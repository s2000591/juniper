#pragma once
#include "Presets.h"
#include "ui/ProgramBrowser.h"

namespace jp::catalogue
{
// Factory program numbers are also host IDs. Keep this table in preset order.
inline juce::StringArray tags (int i)
{
    static constexpr const char* labels[] = {
        "Init", "Hoover", "Hoover", "Hoover Choir", "Hoover Bass", // 0
        "Pad", "Pad", "Strings Pad", "Strings Pad", "Pad",
        "Pad", "Pad", "Pad", "Pad", "Choir Pad", // 10
        "Pad", "Drone Pad", "Pad", "Pad", "Pad",
        "Pad", "Brass", "Brass", "Brass", "Brass Pad", // 20
        "Keys", "Keys", "Pluck", "Pluck", "Pluck",
        "Keys", "Keys", "Keys", "Bells", "Bells", // 30
        "Lead", "Lead", "Lead", "Lead", "Lead",
        "Lead Chip", "Lead Chip", "Lead", "Lead", "Lead", // 40
        "Lead", "Lead", "Lead", "Bass", "Bass",
        "Bass", "Bass", "Bass", "Bass", "Bass", // 50
        "Bass", "Bass", "FX", "FX", "FX",
        "FX", "FX Choir", "FX", "FX", "FX", // 60
        "Supersaw", "Lead Supersaw", "Pad Supersaw", "Pluck Supersaw", "Hoover Supersaw",
        "Chord", "Chord", "Stab", "Stab", "Stab", // 70
        "Chord", "Pad", "Keys", "Strings Pad", "Strings Pad",
        "Strings Pad", "Strings Pad", "Pad", "Chord", "Chord Stab", // 80
        "Pad", "Pad", "Lead", "Hoover", "Bass",
        "Pad", "Pad", "Pad", "Bells", "Bells", // 90
        "Bells", "Pluck", "Pluck", "Pluck", "Pad Morph",
        "Bells Morph", "Lead", "Pad", "Pad", "Bells", // 100
        "Bells", "PWM", "Pad", "Pad Duo", "Bells Duo",
        "Pad Duo", "Bells", "Pad" // 110
    };
    return juce::StringArray::fromTokens (juce::isPositiveAndBelow (i, int (std::size (labels))) ? labels[i] : "Other", false);
}

inline juce::File favourite (int i)
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
        .getChildFile ("Attic Workshop/Juniper/Favourites")
        .getChildFile (juce::String (i) + ".fav");
}

inline std::vector<kh::ui::ProgramEntry> entries (bool layers)
{
    std::vector<kh::ui::ProgramEntry> items;
    int id = 0;
    for (const auto& p : presets())
    {
        const int i = id++;
        if (layers && !p.second.empty()) continue;
        auto name = juce::String::fromUTF8 (p.name);
        auto bank = name.contains (": ") ? name.upToFirstOccurrenceOf (": ", false, false) : juce::String ("Factory");
        auto group = !p.second.empty() ? "A + B" : (!p.morphB.empty() ? "Morph" : "Single");
        items.push_back ({ i, name.fromFirstOccurrenceOf (": ", false, false), bank,
                           juce::String (i+1).paddedLeft ('0', 3), group, tags (i), favourite (i).existsAsFile() });
    }
    return items;
}
}

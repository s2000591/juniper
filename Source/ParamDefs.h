#pragma once
// Parametrien määrittelyt yhdessä paikassa (ei JUCEa): tunniste, nimi, alue, oletus, näyttömuoto ja
// asetus moottorin Params-rakenteeseen. Plugin rakentaa näistä APVTS-layoutin, ja testit käyttävät samoja
// määrittelyjä presettien renderöintiin.
// HUOM: tunnisteita ei saa muuttaa (tallennetut projektit), uudet valinnat aina listojen loppuun.
#include <cmath>
#include <string>
#include <string_view>
#include <vector>
#include "Engine.h"

namespace jp
{
enum Fmt { fmPct, fmBi, fmHz, fmSec, fmSt, fmCents, fmOct, fmDb, fmInt, fmChoice, fmBool };
using Setter = void (*) (Params&, float);
using Names = std::vector<const char*>;

struct Def
{
    const char* id;
    const char* name;
    float lo, hi, def;
    float centre;          // vinoutus: arvo nupin keskellä (0 = lineaarinen, < 0 = logaritminen)
    Fmt fmt;
    const Names* choices;  // fmChoice
    Setter set;
};

inline int toI (float v) { return (int) std::lround (v); }

inline const Names& filterNames()
{
    static const Names n { "IR3109 (Juno)", "Moog", "SEM", "MS-20 (Korg35)", "Polivoks", "Wasp", "Steiner-Parker", "VCS3",
                           "Z-plane", "Serge VCFQ", "Kumiankka (303)", "Villapaita", "Katkarapu LP", "Katkarapu BP",
                           "Katkarapu HP", "Avaruusradio", "Muovi 12 dB (2002)", "Muovi 24 dB (2002)",
                           "Muovi Moog (2002)", "MS-20 (OTA)", "MRG LPF/a", "Kuikka LP" };
    return n;
}
inline const Names& satNames() { static const Names n { "Pois", "Nauha", "Putki", "Muuntaja", "Konsoli" }; return n; }
inline const Names& distNames()
{
    static const Names n = []
    {
        Names v;
        for (int i = 0; i < kfx::dCount; ++i) v.push_back (kfx::distTypeName (i));
        return v;
    }();
    return n;
}
inline const Names& lfoShapeNames() { static const Names n { "Sini", "Kolmio", "Saha ylös", "Saha alas", "Kantti", "S&H" }; return n; }
inline const Names& syncNames()
{
    static const Names n { "Vapaa", "4 tahtia", "2 tahtia", "1 tahti", "1/2", "1/4", "1/8", "1/16", "1/4T", "1/8T", "1/16T",
                           "1/2.", "1/4.", "1/8." };
    return n;
}
inline const Names& delayNames()
{
    static const Names n { "1/16", "1/8T", "1/16.", "1/8", "1/4T", "1/8.", "1/4", "1/2T", "1/4.", "1/2", "1 tahti" };
    return n;
}
inline const Names& pwmSrcNames() { static const Names n { "LFO 1", "LFO 2", "ENV 1", "Käsi" }; return n; }
inline const Names& octNames() { static const Names n { "32'", "16'", "8'", "4'", "2'" }; return n; }
inline const Names& subOctNames() { static const Names n { "−1 okt", "−2 okt" }; return n; }
inline const Names& glideModeNames() { static const Names n { "Pois", "Aina", "Legato" }; return n; }
inline const Names& penvDestNames() { static const Names n { "Molemmat", "Osc 2" }; return n; }
inline const Names& hpfNames() { static const Names n { "0", "1", "2", "3" }; return n; }
inline const Names& voiceModeNames() { static const Names n { "Poly", "Mono", "Legato" }; return n; }
inline const Names& chorusNames() { static const Names n { "Pois", "I", "II", "I+II" }; return n; }
inline const Names& phRateNames() { static const Names n { "4 tahtia", "2 tahtia", "1 tahti", "1/2", "1/4", "1/8", "1/16" }; return n; }
inline const Names& dlModeNames() { static const Names n { "Stereo", "Ping-pong", "Ristiin" }; return n; }
inline const Names& rvTypeNames() { static const Names n { "Sali", "Levy", "Huone", "Jousi", "Musta aukko", "Meri" }; return n; }
inline const Names& chordNames()
{
    static const Names n = []
    {
        Names v;
        for (int i = 0; i < kChordCount; ++i) v.push_back (chordTable()[i].name);
        return v;
    }();
    return n;
}
inline const Names& superNames() { static const Names n { "Saha", "Super" }; return n; }
inline const Names& oscStartNames() { static const Names n { "Vapaa", "Reunasta", "Nollasta" }; return n; }
inline const Names& aliasNames() { static const Names n { "Siisti", "Aliasoi" }; return n; }
inline const Names& morphSrcNames() { static const Names n { "Pois", "Modpyörä", "Aftertouch" }; return n; }
inline const Names& onOffNames() { static const Names n { "Pois", "Päällä" }; return n; }
inline const Names& arpModeNames() { static const Names n { "Ylös", "Alas", "Ylös-alas", "Satunnainen", "Soittojärjestys" }; return n; }
inline const Names& arpRateNames() { static const Names n { "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32" }; return n; }
inline const Names& retrigNames() { static const Names n { "Vapaa", "Nuotti" }; return n; }

#define JP_SET(expr) +[] (Params& p, float x) { const float v = x; expr; }

template <int O>
inline void addOsc (std::vector<Def>& d)
{
    static const std::string pre = "o" + std::to_string (O + 1);
    static const std::string nm = "Osc " + std::to_string (O + 1) + " ";
    static const std::string ids[] = { pre + "saw", pre + "pulse", pre + "pwsaw", pre + "pw", pre + "pwm", pre + "pwmSrc",
                                       pre + "oct", pre + "semi", pre + "fine" };
    static const std::string names[] = { nm + "saha", nm + "pulssi", nm + "PWM-saha", nm + "leveys", nm + "PWM",
                                         nm + "PWM-lähde", nm + "oktaavi", nm + "viritys", nm + "hieno" };
    d.push_back ({ ids[0].c_str(), names[0].c_str(), 0, 1, 1.0f, 0, fmPct, nullptr, JP_SET (p.osc[O].saw = v) });
    d.push_back ({ ids[1].c_str(), names[1].c_str(), 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[O].pulse = v) });
    d.push_back ({ ids[2].c_str(), names[2].c_str(), 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[O].pwsaw = v) });
    d.push_back ({ ids[3].c_str(), names[3].c_str(), 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[O].pw = v) });
    d.push_back ({ ids[4].c_str(), names[4].c_str(), 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[O].pwm = v) });
    d.push_back ({ ids[5].c_str(), names[5].c_str(), 0, 3, 0, 0, fmChoice, &pwmSrcNames(), JP_SET (p.osc[O].pwmSrc = toI (v)) });
    d.push_back ({ ids[6].c_str(), names[6].c_str(), 0, 4, 2, 0, fmChoice, &octNames(), JP_SET (p.osc[O].oct = toI (v) - 2) });
    d.push_back ({ ids[7].c_str(), names[7].c_str(), -24, 24, 0, 0, fmSt, nullptr, JP_SET (p.osc[O].semi = (float) toI (v)) });
    d.push_back ({ ids[8].c_str(), names[8].c_str(), -50, 50, 0, 0, fmCents, nullptr, JP_SET (p.osc[O].fine = v) });
}

template <int L>
inline void addLfo (std::vector<Def>& d)
{
    static const std::string pre = "l" + std::to_string (L + 1);
    static const std::string nm = "LFO " + std::to_string (L + 1) + " ";
    static const std::string ids[] = { pre + "shape", pre + "rate", pre + "sync", pre + "delay", pre + "retrig",
                                       pre + "pitch", pre + "cut", pre + "amp" };
    static const std::string names[] = { nm + "muoto", nm + "nopeus", nm + "tahti", nm + "viive", nm + "vaihe",
                                         nm + "-> sävel", nm + (L == 0 ? "-> cutoff (ei käytössä)" : "-> cutoff"), nm + "-> taso" };
    d.push_back ({ ids[0].c_str(), names[0].c_str(), 0, 5, 1, 0, fmChoice, &lfoShapeNames(), JP_SET (p.lfo[L].shape = toI (v)) });
    d.push_back ({ ids[1].c_str(), names[1].c_str(), 0.03f, 30, L == 0 ? 5.0f : 0.5f, 2.0f, fmHz, nullptr, JP_SET (p.lfo[L].rate = v) });
    d.push_back ({ ids[2].c_str(), names[2].c_str(), 0, 13, 0, 0, fmChoice, &syncNames(), JP_SET (p.lfo[L].sync = toI (v)) });
    d.push_back ({ ids[3].c_str(), names[3].c_str(), 0, 5, 0, 0.8f, fmSec, nullptr, JP_SET (p.lfo[L].delay = v) });
    d.push_back ({ ids[4].c_str(), names[4].c_str(), 0, 1, L == 0 ? 1.0f : 0.0f, 0, fmChoice, &retrigNames(), JP_SET (p.lfo[L].retrig = v > 0.5f) });
    d.push_back ({ ids[5].c_str(), names[5].c_str(), 0, 12, 0, 1.0f, fmSt, nullptr, JP_SET (p.lfo[L].toPitch = v) });
    d.push_back ({ ids[6].c_str(), names[6].c_str(), -4, 4, 0, 0, fmOct, nullptr, JP_SET (p.lfo[L].toCut = v) });
    d.push_back ({ ids[7].c_str(), names[7].c_str(), 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.lfo[L].toAmp = v) });
}

template <int E>
inline void addEnv (std::vector<Def>& d)
{
    static const std::string pre = "e" + std::to_string (E + 1);
    static const std::string nm = "ENV " + std::to_string (E + 1) + " ";
    static const std::string ids[] = { pre + "a", pre + "d", pre + "s", pre + "r" };
    static const std::string names[] = { nm + "attack", nm + "decay", nm + "sustain", nm + "release" };
    d.push_back ({ ids[0].c_str(), names[0].c_str(), 0.001f, 10, 0.003f, 0.4f, fmSec, nullptr,
                   JP_SET ((E == 0 ? p.env1 : p.env2).a = v) });
    d.push_back ({ ids[1].c_str(), names[1].c_str(), 0.002f, 15, 0.6f, 1.0f, fmSec, nullptr,
                   JP_SET ((E == 0 ? p.env1 : p.env2).d = v) });
    d.push_back ({ ids[2].c_str(), names[2].c_str(), 0, 1, E == 0 ? 0.5f : 0.9f, 0, fmPct, nullptr,
                   JP_SET ((E == 0 ? p.env1 : p.env2).s = v) });
    d.push_back ({ ids[3].c_str(), names[3].c_str(), 0.002f, 15, 0.35f, 1.0f, fmSec, nullptr,
                   JP_SET ((E == 0 ? p.env1 : p.env2).r = v) });
}

inline const std::vector<Def>& defs()
{
    static const std::vector<Def> d = []
    {
        std::vector<Def> v;
        addOsc<0> (v);
        addOsc<1> (v);
        v.push_back ({ "o1super", "Osc 1 supersaha", 0, 1, 0, 0, fmChoice, &superNames(), JP_SET (p.osc[0].super = v > 0.5f) });
        v.push_back ({ "o2super", "Osc 2 supersaha", 0, 1, 0, 0, fmChoice, &superNames(), JP_SET (p.osc[1].super = v > 0.5f) });
        v.push_back ({ "ssDet", "Super-detune", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.ssDet = v) });
        v.push_back ({ "alias", "Aliasointi", 0, 1, 0, 0, fmChoice, &aliasNames(), JP_SET (p.alias = v > 0.5f) });
        v.push_back ({ "oscStart", "Alkuvaihe", 0, 2, 0, 0, fmChoice, &oscStartNames(), JP_SET (p.oscStart = toI (v)) });
        v.push_back ({ "ssMix", "Super-mix", 0, 1, 0.6f, 0, fmPct, nullptr, JP_SET (p.ssMix = v) });
        v.push_back ({ "sync", "Sync", 0, 1, 0, 0, fmBool, nullptr, JP_SET (p.sync = v > 0.5f) });
        // MIKSERI
        v.push_back ({ "lvl1", "Osc 1 taso", 0, 1, 1, 0, fmPct, nullptr, JP_SET (p.lvl1 = v) });
        v.push_back ({ "lvl2", "Osc 2 taso", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.lvl2 = v) });
        v.push_back ({ "sub", "Sub", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.sub = v) });
        v.push_back ({ "subOct", "Sub-oktaavi (ei käytössä)", 0, 1, 0, 0, fmChoice, &subOctNames(), JP_SET (p.subOct = toI (v)) });
        v.push_back ({ "noise", "Kohina", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.noise = v) });
        // SÄVEL
        v.push_back ({ "glide", "Glide", 0, 5, 0, 0.3f, fmSec, nullptr, JP_SET (p.glide = v) });
        v.push_back ({ "glideMode", "Glide-tila", 0, 2, 1, 0, fmChoice, &glideModeNames(), JP_SET (p.glideMode = toI (v)) });
        v.push_back ({ "penvAmt", "Pitch-env määrä", -48, 48, 0, 0, fmSt, nullptr, JP_SET (p.penvAmt = v) });
        v.push_back ({ "penvTime", "Pitch-env aika", 0.01f, 5, 0.3f, 0.4f, fmSec, nullptr, JP_SET (p.penvTime = v) });
        v.push_back ({ "penvDest", "Pitch-env kohde", 0, 1, 0, 0, fmChoice, &penvDestNames(), JP_SET (p.penvDest = toI (v)) });
        v.push_back ({ "bend", "Taivutusalue", 0, 24, 2, 0, fmInt, nullptr, JP_SET (p.bend = (float) toI (v)) });
        v.push_back ({ "mwVib", "Modpyörä -> vibrato", 0, 2, 0.5f, 0, fmSt, nullptr, JP_SET (p.mwVib = v) });
        addLfo<0> (v);
        addLfo<1> (v);
        // SUODIN
        v.push_back ({ "hpf", "HPF", 0, 3, 1, 0, fmChoice, &hpfNames(), JP_SET (p.hpf = toI (v)) });
        v.push_back ({ "ftype", "Suodin", 0, (float) fCount - 1, 0, 0, fmChoice, &filterNames(), JP_SET (p.filterType = toI (v)) });
        v.push_back ({ "cutoff", "Cutoff", 20, 20000, 9000, -1, fmHz, nullptr, JP_SET (p.cutoff = v) });
        v.push_back ({ "reso", "Resonanssi", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.reso = v) });
        v.push_back ({ "drive", "Drive", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.drive = v) });
        v.push_back ({ "envAmt", "Env-määrä", -1, 1, 0, 0, fmBi, nullptr, JP_SET (p.envAmt = v) });
        v.push_back ({ "keyTrack", "Seuranta", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.keyTrack = v) });
        v.push_back ({ "velCut", "Velocity -> cutoff", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.velCut = v) });
        v.push_back ({ "luonne", "Luonne", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.luonne = v) });
        addEnv<0> (v);
        addEnv<1> (v);
        v.push_back ({ "velAmp", "Velocity -> taso", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.velAmp = v) });
        // ÄÄNET
        v.push_back ({ "vmode", "Äänitila", 0, 2, 0, 0, fmChoice, &voiceModeNames(), JP_SET (p.voiceMode = toI (v)) });
        v.push_back ({ "voices", "Ääniä", 1, 16, 8, 0, fmInt, nullptr, JP_SET (p.voices = toI (v)) });
        v.push_back ({ "unison", "Unison", 1, 7, 1, 0, fmInt, nullptr, JP_SET (p.unison = toI (v)) });
        v.push_back ({ "detune", "Detune", 0, 1, 0.3f, 0, fmPct, nullptr, JP_SET (p.detune = v) });
        v.push_back ({ "spread", "Leveys", 0, 1, 0.6f, 0, fmPct, nullptr, JP_SET (p.spread = v) });
        v.push_back ({ "analog", "Analogisuus", 0, 1, 0.35f, 0, fmPct, nullptr, JP_SET (p.analog = v) });
        // EFEKTIT
        v.push_back ({ "distType", "Särötyyppi", 0, (float) kfx::dCount - 1, 0, 0, fmChoice, &distNames(), JP_SET (p.distType = toI (v)) });
        v.push_back ({ "dist", "Särö", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.dist = v) });
        v.push_back ({ "distTone", "Särön sävy", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.distTone = v) });
        v.push_back ({ "distMix", "Särö-mix", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.distMix = v) });
        v.push_back ({ "satModel", "Saturaatiomalli", 0, 4, 0, 0, fmChoice, &satNames(), JP_SET (p.satModel = toI (v)) });
        v.push_back ({ "satDrive", "Saturaatio", 0, 1, 0.4f, 0, fmPct, nullptr, JP_SET (p.satDrive = v) });
        v.push_back ({ "satChar", "Saturaation luonne", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.satChar = v) });
        v.push_back ({ "chorus", "Chorus", 0, 3, 0, 0, fmChoice, &chorusNames(), JP_SET (p.chorus = toI (v)) });
        v.push_back ({ "phAmt", "Phaser", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.phAmt = v) });
        v.push_back ({ "phRate", "Phaser-nopeus", 0, 6, 2, 0, fmChoice, &phRateNames(), JP_SET (p.phRate = toI (v)) });
        v.push_back ({ "phFb", "Phaser-feedback", 0, 0.95f, 0.4f, 0, fmPct, nullptr, JP_SET (p.phFb = v) });
        v.push_back ({ "dlTime", "Delay-aika", 0, 10, 6, 0, fmChoice, &delayNames(), JP_SET (p.dlTime = toI (v)) });
        v.push_back ({ "dlMode", "Delay-tila", 0, 2, 1, 0, fmChoice, &dlModeNames(), JP_SET (p.dlMode = toI (v)) });
        v.push_back ({ "dlFb", "Delay-feedback", 0, 1, 0.35f, 0, fmPct, nullptr, JP_SET (p.dlFb = v) });
        v.push_back ({ "dlMix", "Delay-mix", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.dlMix = v) });
        v.push_back ({ "rvType", "Kaikutyyppi", 0, 5, 0, 0, fmChoice, &rvTypeNames(), JP_SET (p.rvType = toI (v)) });
        v.push_back ({ "rvTime", "Kaiun pituus", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.rvTime = v) });
        v.push_back ({ "rvMix", "Kaiku-mix", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.rvMix = v) });
        v.push_back ({ "volume", "Voimakkuus", -36, 12, 0, 0, fmDb, nullptr, JP_SET (p.volumeDb = v) });
        // lisätty 2.12.2026 (listan loppuun: tunnisteet pysyvät)
        v.push_back ({ "rvWidth", "Kaiun leveys", 0, 1, 1, 0, fmPct, nullptr, JP_SET (p.rvWidth = v) });
        v.push_back ({ "chord", "Sointu", 0, (float) kChordCount - 1, 0, 0, fmChoice, &chordNames(), JP_SET (p.chord = toI (v)) });
        v.push_back ({ "chord1", "Oma sointu 1", -24, 24, 7, 0, fmSt, nullptr, JP_SET (p.chordIv[0] = toI (v)) });
        v.push_back ({ "chord2", "Oma sointu 2", -24, 24, 12, 0, fmSt, nullptr, JP_SET (p.chordIv[1] = toI (v)) });
        v.push_back ({ "chord3", "Oma sointu 3", -24, 24, 0, 0, fmSt, nullptr, JP_SET (p.chordIv[2] = toI (v)) });
        // lisätty 4.12.2026: exciter ja arpeggiaattori
        v.push_back ({ "excAmt", "Exciter", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.excAmt = v) });
        v.push_back ({ "excHz", "Exciter-taajuus", 1000, 10000, 3000, -1, fmHz, nullptr, JP_SET (p.excHz = v) });
        v.push_back ({ "arpOn", "Arpeggiaattori", 0, 1, 0, 0, fmChoice, &onOffNames(), JP_SET (p.arpOn = v > 0.5f) });
        v.push_back ({ "arpMode", "Arp-tila", 0, (float) amCount - 1, 0, 0, fmChoice, &arpModeNames(), JP_SET (p.arpMode = toI (v)) });
        v.push_back ({ "arpRate", "Arp-tahti", 0, 5, 3, 0, fmChoice, &arpRateNames(), JP_SET (p.arpRate = toI (v)) });
        v.push_back ({ "arpOct", "Arp-oktaavit", 1, 4, 1, 0, fmInt, nullptr, JP_SET (p.arpOct = toI (v)) });
        v.push_back ({ "arpGate", "Arp-gate", 0.05f, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.arpGate = v) });
        v.push_back ({ "arpLatch", "Arp-latch", 0, 1, 0, 0, fmChoice, &onOffNames(), JP_SET (p.arpLatch = v > 0.5f) });
        // v0.7 (aina loppuun: tunnisteiden järjestys ei saa muuttua): sini ja kolmio, FM, rengasmodulaatio
        v.push_back ({ "o1sine", "Osc 1 sini", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[0].sine = v) });
        v.push_back ({ "o1tri", "Osc 1 kolmio", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[0].tri = v) });
        v.push_back ({ "o2sine", "Osc 2 sini", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[1].sine = v) });
        v.push_back ({ "o2tri", "Osc 2 kolmio", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[1].tri = v) });
        v.push_back ({ "fm", "FM", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.fm = v) });
        v.push_back ({ "fmEnv", "ENV 1 -> FM", -1, 1, 0, 0, fmBi, nullptr, JP_SET (p.fmEnv = v) });
        v.push_back ({ "ring", "Rengasmodulaatio", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.ring = v) });
        v.push_back ({ "l1exc", "LFO 1 -> exciter", -3, 3, 0, 0, fmOct, nullptr, JP_SET (p.lfo[0].toExc = v) });
        v.push_back ({ "l2exc", "LFO 2 -> exciter (ei käytössä)", -3, 3, 0, 0, fmOct, nullptr, JP_SET (p.lfo[1].toExc = v) });
        // v0.8: delayn DAMP, morph (modpyörä / aftertouch kohti tallennettua B-tilaa)
        v.push_back ({ "dlDamp", "Delay-damp", 0, 1, 0.4f, 0, fmPct, nullptr, JP_SET (p.dlDamp = v) });
        v.push_back ({ "morphSrc", "Morph-lähde", 0, 2, 0, 0, fmChoice, &morphSrcNames(), JP_SET (p.morphSrc = toI (v)) });
        v.push_back ({ "shine", "Loiste", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.shine = v) });
        v.push_back ({ "o1alpha", "Osc 1 Alpha PWM", 0, 1, 0, 0, fmBool, nullptr, JP_SET (p.osc[0].alpha = v > 0.5f) });
        v.push_back ({ "o2alpha", "Osc 2 Alpha PWM", 0, 1, 0, 0, fmBool, nullptr, JP_SET (p.osc[1].alpha = v > 0.5f) });
        v.push_back ({ "layerOn", "Layer A+B", 0, 1, 0, 0, fmBool, nullptr, JP_SET (p.layerOn = v > 0.5f) });
        v.push_back ({ "balance", "Layer A/B", 0, 1, 0.5f, 0, fmPct, nullptr, JP_SET (p.balance = v) });
        v.push_back ({ "e1midTime", "ENV 1 Väliaika", 0, 10, 0, 0.45f, fmSec, nullptr, JP_SET (p.env1.midTime = v) });
        v.push_back ({ "e1midLevel", "ENV 1 Välitaso", 0, 1, 0.4f, 0, fmPct, nullptr, JP_SET (p.env1.midLevel = v) });
        v.push_back ({ "o1dual", "DCO 1 Dual Sine", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[0].dual = v) });
        v.push_back ({ "o1harm", "DCO 1 Osasävel", 2, 12, 2, 0, fmInt, nullptr, JP_SET (p.osc[0].harmonic = toI (v)) });
        v.push_back ({ "e2midTime", "ENV 2 Väliaika", 0, 10, 0, 0.45f, fmSec, nullptr, JP_SET (p.env2.midTime = v) });
        v.push_back ({ "e2midLevel", "ENV 2 Välitaso", 0, 1, 0.4f, 0, fmPct, nullptr, JP_SET (p.env2.midLevel = v) });
        v.push_back ({ "o2dual", "DCO 2 Dual Sine", 0, 1, 0, 0, fmPct, nullptr, JP_SET (p.osc[1].dual = v) });
        v.push_back ({ "o2harm", "DCO 2 Osasävel", 2, 12, 2, 0, fmInt, nullptr, JP_SET (p.osc[1].harmonic = toI (v)) });
        return v;
    }();
    return d;
}
#undef JP_SET

inline bool extended (const Def& d)
{
    const std::string_view id (d.id);
    if (id.size() < 3) return false;
    const auto suffix = id.substr (2);
    return suffix == "midTime" || suffix == "midLevel" || suffix == "dual" || suffix == "harm";
}

// Vain äänenmuodostus kahdennetaan. Yhteinen arpeggiaattori ja efektiketju.
inline bool perLayer (std::string_view id)
{
    for (auto prefix : { "arp", "chord", "dist", "sat", "dl", "rv", "exc", "ph" })
        if (id.find (prefix) == 0) return false;
    return id != "layerOn" && id != "balance" && id != "volume" && id != "morphSrc"
        && id != "chorus" && id != "l1exc" && id != "l2exc" && id != "subOct" && id != "l1cut";
}

// v0.8 MORPH: jatkuvat arvot liukuvat nykyisestä (A) tallennettuun B-tilaan; valinnat, kytkimet ja kokonaisluvut eivät
// muutu. Logaritmiset ja vinoutetut alueet (taajuudet, ajat) liukuvat geometrisesti, kuten nupin asento.
inline bool morphable (const Def& d) { return d.fmt != fmChoice && d.fmt != fmBool && d.fmt != fmInt && std::string (d.id) != "morphSrc"; }
inline float morphValue (const Def& d, float a, float b, double m)
{
    if (m <= 0.0 || a == b) return a;
    if (d.centre != 0.0f && d.lo > 0.0f && a > 0.0f && b > 0.0f) return (float) (a * std::pow ((double) b / a, m));
    return (float) (a + (b - a) * m);
}

inline const Def* findDef (const std::string& id)
{
    for (auto& d : defs()) if (id == d.id) return &d;
    return nullptr;
}

inline int defIndex (const std::string& id)
{
    const auto& d = defs();
    for (size_t i = 0; i < d.size(); ++i) if (id == d[i].id) return (int) i;
    return -1;
}

inline Params defaultParams()
{
    Params p;
    for (auto& d : defs()) d.set (p, d.def);
    return p;
}
} // namespace jp

#pragma once
// Juniper — polyfoninen VA-syntikka Junon hengessä (ei JUCEa, C++17).
//
// Ääni (enintään 16 soivaa, 24 äänipaikkaa varastamisen pehmeitä häivytyksiä varten):
//   2 × DCO (saha, pulssi, PWM-saha, sini, kolmio) unisonina 1–7 kerrosta, sync (DCO 1 aloittaa DCO 2:n jakson),
//   FM (DCO 1 moduloi DCO 2:n sinin ja kolmion vaihetta, määrä myös ENV 1:stä), rengasmodulaatio, sub (−1/−2 okt), kohina
//   -> HPF (Junon 4 asentoa) -> suodin (kaikki kirjaston tyypit) -> VCA
//   ENV 1 (suodin, PWM), ENV 2 (VCA), pitch-envelope, glide, 2 × LFO (viive, tempo, retrig)
// Analogisuus: jokaisella äänipaikalla oma "äänikortti" (virityspoikkeama, cutoffin ja verhojen hajonta),
//   oskillaattorien hidas ryömintä ja suotimien komponenttihajonta.
// Efektit (globaalit): särö -> saturaatio -> Juno-chorus (I / II / I+II) -> phaser -> delay -> kaiku.
//
// Oskillaattorit ovat PolyBLEP-korjattuja yhden näytteen viiveellä, joten myös sync-hypyt ja
// PWM-sahan reunat ovat kaistarajattuja.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include "KhFilters.h"
#include "Classics.h"
#include "Suotimet.h"   // kirjasto: Kuikka ja sen tasonsovitus
#include "AvaruusradioFilter.h"
#include "Fx.h"
#include "Delays.h"
#include "Supersaw.h"
#include "JunoChorus.h"
#include "Saturate.h"   // kirjasto: saturaatio (nauha, putki, muuntaja, konsoli)

namespace jp
{
constexpr double kPi = 3.14159265358979323846;

// uudet tyypit aina loppuun (presetit viittaavat numeroon)
enum FilterType { fIr3109 = 0, fMoog, fSem, fMs20, fPolivoks, fWasp, fSteiner, fVcs3, fZPlane, fSerge,
                  fKumiankka, fVillapaita, fKatkarapuLP, fKatkarapuBP, fKatkarapuHP, fAvaruusradio,
                  fMuovi12, fMuovi24, fMuoviMoog, fMs20Ota, fMrgLpfA, fKuikka, fCount };   // fMs20 = Korg35, fMs20Ota = uudempi OTA-versio, fMrgLpfA = MRG LPF/a
enum LfoShape { lSine = 0, lTri, lSawUp, lSawDown, lSquare, lSH, lShapeCount };
enum PwmSrc { pLfo1 = 0, pLfo2, pEnv1, pManual };
enum VoiceMode { vmPoly = 0, vmMono, vmLegato };
enum GlideMode { gOff = 0, gAlways, gLegato };
// DCO:iden alkuvaihe uudella nuotilla (legato ei koskaan nollaa): vapaa (kuten Juno), sahan reunasta (terävä,
// aina samanlainen isku: esim. psytrance-basso kickin perään) tai sahan nollakohdasta (pehmeä, napsuton, aina sama)
enum OscStart { osFree = 0, osEdge, osZero, osCount };

// LFO:n tahdistus (iskuina); 0 = vapaa (Hz)
inline double syncBeats (int idx)
{
    static const double b[] = { 0.0, 16.0, 8.0, 4.0, 2.0, 1.0, 0.5, 0.25, 2.0 / 3.0, 1.0 / 3.0, 1.0 / 6.0, 3.0, 1.5, 0.75 };
    return b[std::clamp (idx, 0, 13)];
}
// arpeggiaattorin tahti (iskuina): 1/4, 1/8, 1/8T, 1/16, 1/16T, 1/32
inline double arpBeats (int idx)
{
    static const double b[] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125 };
    return b[std::clamp (idx, 0, 5)];
}
enum ArpMode { amUp = 0, amDown, amUpDown, amRandom, amPlayed, amCount };
// delayn DAMP 0..1 -> takaisinkytkennän alipäästö: 0 = 20 kHz (kirkas), 0.4 = 7 kHz (ennen v0.8 kiinteä), 1 = noin 1,4 kHz
inline double dampHz (double d) { return 20000.0 * std::pow (7000.0 / 20000.0, std::clamp (d, 0.0, 1.0) / 0.4); }
inline double delayBeats (int idx)
{
    static const double b[] = { 0.25, 1.0 / 3.0, 0.375, 0.5, 2.0 / 3.0, 0.75, 1.0, 4.0 / 3.0, 1.5, 2.0, 4.0 };
    return b[std::clamp (idx, 0, 10)];
}

struct OscP
{
    float saw = 1.0f, pulse = 0.0f, pwsaw = 0.0f; // aaltojen tasot
    int harmonic = 2; float dual = 0.0f;
    float sine = 0.0f, tri = 0.0f;                // v0.7: sini ja kolmio (FM:n kantoaalto ja modulaattori)
    float pw = 0.0f;       // 0 = kantti / PWM-saha oktaavi ylös, 1 = kapea
    float pwm = 0.0f;      // modulaation määrä
    int pwmSrc = pLfo1;
    int oct = 0;           // -2..+2
    float semi = 0.0f;     // puolisävelet
    float fine = 0.0f;     // sentit
    bool alpha = false;    // PWM-saha: oktaavipulssilla katkottu ramppi
    bool super = false;    // saha -> supersaha (kirjaston kfx::Supersaw, JP-8000-henkinen)
};
struct LfoP
{
    int shape = lTri;
    float rate = 5.0f;     // Hz (vapaa)
    int sync = 0;          // syncBeats-indeksi
    float delay = 0.0f;    // s
    bool retrig = true;    // nuotti aloittaa vaiheen alusta (äänikohtainen)
    float toPitch = 0.0f;  // puolisävelet
    float toCut = 0.0f;    // oktaavit (±)
    float toAmp = 0.0f;    // 0..1 tremolo
    float toExc = 0.0f;    // v0.7: exciterin taajuus, oktaavit (±); globaali LFO (ei äänikohtaista viivettä)
};
struct Adsr { float a = 0.005f, d = 0.4f, s = 0.8f, r = 0.4f, midTime = 0, midLevel = 0.4f; };

struct Params
{
    OscP osc[2];
    bool sync = false;
    float shine = 0.0f; // Loiste: koskettimen oktaaviparit ennen suodinta
    float fm = 0.0f, fmEnv = 0.0f, ring = 0.0f;   // v0.7: FM-määrä (DCO 1 -> DCO 2), ENV 1 -> FM (±), rengasmodulaation taso
    float lvl1 = 1.0f, lvl2 = 0.0f, sub = 0.0f, noise = 0.0f;
    float ssDet = 0.5f, ssMix = 0.6f;        // supersahan detune ja mix (molemmat DCO:t)
    bool alias = false;                      // oskillaattorit ilman BLEP-korjausta (lofi, supersaha JP-tilaan)
    int subOct = 0;                          // 0 = −1 okt, 1 = −2 okt
    int oscStart = osFree;                   // OscStart
    float glide = 0.0f; int glideMode = gOff;
    float penvAmt = 0.0f, penvTime = 0.3f; int penvDest = 0; // 0 = molemmat, 1 = osc 2
    float bend = 2.0f, mwVib = 0.5f;         // taivutusalue (st), modulaatiopyörä -> vibrato (st)
    LfoP lfo[2];
    int hpf = 1;                             // 0 = bassokorostus, 1 = ohi, 2, 3 = ylipäästö
    int filterType = fIr3109;
    float cutoff = 12000.0f, reso = 0.0f, drive = 0.0f, envAmt = 0.0f, keyTrack = 0.5f, velCut = 0.0f, luonne = 0.0f;
    Adsr env1, env2;
    float velAmp = 0.5f;
    int voiceMode = vmPoly, voices = 8, unison = 1;
    float detune = 0.3f, spread = 0.6f, analog = 0.35f;
    int distType = 0; float dist = 0.5f, distTone = 0.5f, distMix = 0.0f;
    int satModel = 0; float satDrive = 0.4f, satChar = 0.5f;   // 0 = pois, 1.. = kfx::SatModel + 1
    int chorus = 0;                          // 0 pois, 1 I, 2 II, 3 I+II
    float phAmt = 0.0f; int phRate = 2; float phFb = 0.4f;
    int dlTime = 6, dlMode = 1; float dlFb = 0.35f, dlMix = 0.0f;
    int rvType = 0; float rvTime = 0.5f, rvMix = 0.0f;   // 0 Sali, 1 Levy, 2 Huone, 3 Jousi, 4 Musta aukko, 5 Meri
    float rvWidth = 1.0f;                    // kaiun stereoleveys (0 = mono, 1 = täysi)
    int chord = 0;                           // chord memory: 0 = pois, muuten chordTable()-rivi
    int chordIv[3] = { 7, 12, 0 };           // Oma sointu: lisäsävelet puolisävelinä (0 = ei)
    float volumeDb = 0.0f;
    bool layerOn = false;
    float balance = 0.5f;
    int morphSrc = 0;                        // v0.8: 0 pois, 1 modpyörä, 2 aftertouch (laskenta pluginissa: Morph.h)
    float dlDamp = 0.4f;                     // v0.8: delayn toistojen diskantin vaimennus (0.4 = 7 kHz kuten ennen)
    float excAmt = 0.0f, excHz = 3000.0f;    // exciter (phaserin jälkeen, ennen delayta ja kaikua); 0 = pois
    bool arpOn = false, arpLatch = false;    // arpeggiaattori
    int arpMode = amUp, arpRate = 3, arpOct = 1;
    float arpGate = 0.5f;
};

// ---------------------------------------------------------------------------
// Exciter (Aphex-henkinen): ylipäästö (12 dB/okt) -> epäsymmetrinen särö -> ylipäästö uudelleen (särön alapään
// tulot ja tasavirta pois) -> lisätään kuivaan. Lisää yläsäveliä taajuuden yläpuolelle; 0 = täysin ohi.
class Herate
{
public:
    void prepare (double fs_) { fs = fs_; for (auto& c : ch) c = {}; set (amount, hz); }
    void set (double amt, double f)
    {
        amount = std::clamp (amt, 0.0, 1.0); hz = std::clamp (f, 500.0, 0.4 * fs);
        hp (pre, hz); hp (post, hz);
        atk = 1.0 - std::exp (-1.0 / (0.0005 * fs)); rel = 1.0 - std::exp (-1.0 / (0.03 * fs));
    }
    void process (float& l, float& r)
    {
        if (amount <= 0.0) return;
        l = (float) tick (ch[0], l); r = (float) tick (ch[1], r);
    }
private:
    struct Bq { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; };
    struct St { double x1 = 0, x2 = 0, y1 = 0, y2 = 0; };
    struct Chan { St s[4]; double env = 0; };
    double fs = 48000, amount = 0, hz = 3000;
    Bq pre, post;
    Chan ch[2];
    void hp (Bq& q, double f)
    {
        const double w = 2.0 * 3.14159265358979 * f / fs, cw = std::cos (w), al = std::sin (w) / (2.0 * 0.7071);
        const double a0 = 1.0 + al;
        q.b0 = (1.0 + cw) / 2.0 / a0; q.b1 = -(1.0 + cw) / a0; q.b2 = q.b0; q.a1 = -2.0 * cw / a0; q.a2 = (1.0 - al) / a0;
    }
    static double run (const Bq& q, St& s, double x)
    {
        const double y = q.b0 * x + q.b1 * s.x1 + q.b2 * s.x2 - q.a1 * s.y1 - q.a2 * s.y2;
        s.x2 = s.x1; s.x1 = x; s.y2 = s.y1; s.y1 = y;
        return y;
    }
    double tick (Chan& c, double x)
    {
        double h = run (pre, c.s[0], x);
        h = run (pre, c.s[1], h);                                  // 24 dB/okt: vain diskantti särkyy
        // tasosta riippumaton särö: diskanttikaista normalisoidaan verhoseuraajalla, särötetään ja palautetaan
        const double a = std::abs (h);
        c.env += (a > c.env ? atk : rel) * (a - c.env);
        const double u = h / (c.env + 1e-5);
        const double k = 1.0 + 4.0 * amount;
        const double y = std::tanh (k * u + 0.4 * k * u * std::abs (u)) * c.env;   // parittomat + parilliset
        double o = run (post, c.s[2], y);
        o = run (post, c.s[3], o);
        return x + amount * 4.0 * o;
    }
    double atk = 0.1, rel = 0.001;
};

// ---------------------------------------------------------------------------
struct Rng
{
    uint32_t s = 1;
    void seed (uint32_t x) { s = x * 2654435761u + 0x9E3779B9u; if (s == 0) s = 1; }
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    double uni() { return (double) (next() >> 8) * (1.0 / 16777216.0); }   // 0..1
    double bi() { return 2.0 * uni() - 1.0; }                              // -1..1
};

// ---------------------------------------------------------------------------
// DCO: aallon muoto (tasot ja pulssin leveys), naiivi arvo vaiheesta ja reunojen BLEP-korjaus.
struct Shape
{
    double a = 1, b = 0, c = 0, pw = 0.5; // saha, pulssi, PWM-saha, pulssin osuus (0.04..0.5)
    double d = 0, e = 0;                   // sini, kolmio (ei reunoja; FM siirtää näiden vaihetta)
    double partial = 0; int harmonic = 2;
    double sm = 0;                         // v0.8: sinin sisäinen FM 1:1 (LEVEYS): sin (2πp + sm sin 2πp), NL3:n Dual Sine -henkinen
    bool alpha = false;
    bool raw = false;                      // aliasointi: reunat ilman BLEP-korjausta (lofi)
    // pm = vaihemodulaatio jaksoina (FM): vaikuttaa siniin ja kolmioon; saha ja pulssit pysyvät (reunakorjaus säilyy)
    double at (double p, double pm = 0.0) const
    {
        const double s = 2.0 * p - 1.0;
        const double q = (p < pw ? 1.0 : -1.0) - (2.0 * pw - 1.0);   // AC-kytketty pulssi
        double p2 = p + pw; if (p2 >= 1.0) p2 -= 1.0;
        double y = a * s + b * q;
        if (alpha)
        {
            // Alpha Juno Saw 3 -tulkinta: nouseva 0..1 ramppi, portti auki
            // kummankin puolijakson lopussa. Vähennä tarkka jakson keskiarvo.
            const double gate = p < 0.5 ? 0.5 : 1.0;
            const double dc = pw * (0.75 - 0.25 * pw);
            y += c * 1.6 * ((p >= gate - 0.5 * pw ? p : 0.0) - dc);
        }
        else y += c * 0.5 * (s + 2.0 * p2 - 1.0);
        if (d != 0.0 || e != 0.0)
        {
            double pp = p + pm; pp -= std::floor (pp);
            if (d != 0.0) y += d * std::sin (2.0 * kPi * pp + sm * std::sin (2.0 * kPi * pp));
            if (partial > 0 && d != 0)
                y += d * partial * std::sin (2.0 * kPi * harmonic * pp);
            if (e != 0.0) y += e * (pp < 0.25 ? 4.0 * pp : pp < 0.75 ? 2.0 - 4.0 * pp : 4.0 * pp - 4.0);
        }
        return y;
    }
    // reunat välillä (p0, p1]; tEnd = segmentin lopun etäisyys näytteeseen n
    void edges (double p0, double p1, double inc, double tEnd, double& before, double& after, double lastPw = -1.0) const
    {
        if (raw) return;
        // useimmissa näytteissä ei ole yhtään reunaa (reunat: jakson alku, pw ja 1 - pw)
        if (! alpha && p1 < 1.0 && ! (pw > p0 && pw <= p1) && ! (1.0 - pw > p0 && 1.0 - pw <= p1)) return;
        auto hit = [&] (double e, double h)
        {
            if (h == 0.0) return;
            for (double ea : { e, e + 1.0 })
                if (ea > p0 && ea <= p1)
                {
                    const double d = std::clamp ((p1 - ea) / inc + tEnd, 0.0, 1.0);
                    before += 0.5 * h * d * d;
                    after -= 0.5 * h * (1.0 - d) * (1.0 - d);
                }
        };
        if (! alpha)
        {
            hit (0.0, -2.0 * a + 2.0 * b - c);
            hit (pw, -2.0 * b);
            hit (1.0 - pw, -c);
            return;
        }
        const double gain = 1.6 * c;
        hit (0.0, -2.0 * a + 2.0 * b - gain);
        hit (pw, -2.0 * b);
        hit (0.5, -0.5 * gain);
        // Liikkuvat avausreunat. PWM voi ohittaa vaiheen myös takaperin.
        const double from = lastPw < 0 ? pw : lastPw;
        for (double end : { 0.5, 1.0, 1.5 })
        {
            const double u = p0 + 0.5 * from - end;
            const double v = p1 + 0.5 * pw - end;
            if ((u < 0) == (v < 0)) continue;
            const double frac = -u / (v - u);
            const double h = gain * (end - (end > 1 ? 1 : 0) - 0.5 * (from + frac * (pw - from)));
            const double jump = v > u ? h : -h;
            const double d = std::clamp ((p1 - p0) * (1.0 - frac) / inc + tEnd, 0.0, 1.0);
            before += 0.5 * jump * d * d;
            after -= 0.5 * jump * (1.0 - d) * (1.0 - d);
        }
    }
};

struct Dco
{
    double ph = 0.0, y1 = 0.0, previousPw = -1.0;
    double tick (const Shape& sh, double inc, bool& wrapped, double& dWrap, double pm = 0.0)
    {
        const double p0 = ph;
        double p1 = p0 + inc, bef = 0.0, aft = 0.0;
        sh.edges (p0, p1, inc, 0.0, bef, aft, previousPw);
        previousPw = sh.alpha ? sh.pw : -1.0;
        wrapped = p1 >= 1.0;
        if (wrapped) { dWrap = (p1 - 1.0) / inc; p1 -= 1.0; }
        ph = p1;
        const double out = y1 + bef;
        y1 = sh.at (p1, pm) + aft;
        return out;
    }
    // hard sync: isäntä pyörähti dm näytettä ennen näytettä n
    double tickSync (const Shape& sh, double inc, double dm, double pm = 0.0)
    {
        const double p0 = ph, pe = p0 + inc * (1.0 - dm);
        double bef = 0.0, aft = 0.0;
        const double splitPw = previousPw < 0 ? sh.pw : sh.pw + dm * (previousPw - sh.pw);
        Shape first = sh;
        if (sh.alpha) first.pw = splitPw;
        first.edges (p0, pe, inc, dm, bef, aft, previousPw);
        const double h = first.at (0.0, pm) - first.at (pe >= 1.0 ? pe - 1.0 : pe, pm);
        if (! sh.raw)
        {
            bef += 0.5 * h * dm * dm;
            aft -= 0.5 * h * (1.0 - dm) * (1.0 - dm);
        }
        const double p1 = inc * dm;
        sh.edges (0.0, p1, inc, 0.0, bef, aft, splitPw);
        previousPw = sh.alpha ? sh.pw : -1.0;
        ph = p1;
        const double out = y1 + bef;
        y1 = sh.at (p1, pm) + aft;
        return out;
    }
};

// ---------------------------------------------------------------------------
// ADSR: analoginen (attack kohti 1,3:a, decay ja release eksponentiaalisia)
struct Env
{
    enum Stage { Idle, Attack, Middle, Decay, Release } st = Idle;
    // Display position: phase number plus normalized time within that phase.
    uint64_t ticks = 0;
    double displayRate = 48000;
    float position (const Adsr& shape) const
    {
        const double seconds = (double) ticks / displayRate;
        auto fraction = [seconds] (float time) { return (float) std::min (0.99999, seconds / std::max (0.0005, (double) time)); };
        switch (st)
        {
            case Attack: return fraction (shape.a);
            case Middle: return 1 + (float) middlePos;
            case Decay: return seconds < shape.d ? 2 + fraction (shape.d) : 3.5f;
            case Release: return 4 + fraction (shape.r);
            default: return -1;
        }
    }
    double middleStep = 0, middlePos = 0, middleLevel = 0;
    double v = 0.0, kA = 0.01, kD = 0.001, kR = 0.001, sus = 0.8;
    void set (const Adsr& e, double fs, double scale)
    {
        auto k = [&] (double t, double div) { return 1.0 - std::exp (-1.0 / (std::max (0.0005, t * scale / div) * fs)); };
        kA = k (e.a, 1.466); kD = k (e.d, 4.6); kR = k (e.r, 4.6); sus = e.s;
        middleStep = e.midTime >= 0.001f ? 1.0 / (e.midTime * scale * fs) : 0;
        middleLevel = e.midLevel; displayRate = fs * scale;
    }
    void gateOn() { st = Attack; ticks = 0; }
    void gateOff() { if (st != Idle && st != Release) { st = Release; ticks = 0; } }
    double tick()
    {
        ++ticks;
        switch (st)
        {
            case Attack: v += (1.3 - v) * kA; if (v >= 1.0) { v = 1.0; middlePos = 0; ticks = 0; st = middleStep > 0 ? Middle : Decay; } break;
            case Middle:
                if (middleStep == 0) { ticks = 0; st = Decay; break; }
                v += (middleLevel - v) * std::min (1.0, middleStep / (1.0 - middlePos));
                middlePos += middleStep;
                if (middlePos >= 1.0 - 1e-10) { ticks = 0; st = Decay; }
                break;
            case Decay: v += (sus - v) * kD; break;
            case Release: v -= v * kR; if (v < 1.0e-5) { v = 0.0; st = Idle; } break;
            default: break;
        }
        return v;
    }
};

// ---------------------------------------------------------------------------
inline double lfoWave (int shape, double ph, double sh)
{
    switch (shape)
    {
        case lSine: return std::sin (2.0 * kPi * ph);
        case lTri: return ph < 0.5 ? 4.0 * ph - 1.0 : 3.0 - 4.0 * ph;
        case lSawUp: return 2.0 * ph - 1.0;
        case lSawDown: return 1.0 - 2.0 * ph;
        case lSquare: return ph < 0.5 ? 1.0 : -1.0;
        default: return sh;
    }
}

// Yhden äänen suodin: kaikki kirjaston tyypit yhden valitsimen takana
struct VoiceFilter
{
    kh::ClassicFilter cls;
    kh::KumiankkaFilter kum;
    kh::VillapaitaFilter vil;
    kh::KatkarapuFilter kat;
    kh::AvaruusradioFilter ar;
    kh::KuikkaFilter kui; kh::KuikkaParams kuiP; double kuiG = 0.58, kuiT = 0.58, kuiK = 1.0;   // v0.13.0
    kh::MuoviFilter muo;       // 2000-luvun alun "muovinen" digitaalinen suodin (vertailukohta)
    int type = -1;

    static int classicOf (int t)
    {
        static const int m[] = { kh::cIr3109, kh::cMoog, kh::cSem, kh::cMs20, kh::cPolivoks, kh::cWasp,
                                 kh::cSteiner, kh::cVcs3, kh::cZPlane, kh::cSerge };
        if (t == fMs20Ota) return kh::cMs20Ota;
        if (t == fMrgLpfA) return kh::cMrgLpfA;
        return t >= 0 && t <= fSerge ? m[t] : -1;
    }
    // tasot karkeasti samoiksi (mitattu sahalla, reso 0,3, cutoff 1,2 kHz; tests/engine_test.cpp)
    static double gain (int t)
    {
        static const double g[fCount] = { 1.0, 1.0, 0.63, 0.6, 0.6, 0.575, 0.575, 2.3, 0.53, 2.0,
                                          0.97, 0.82, 0.75, 2.7, 1.8, 1.0, 0.51, 0.46, 1.11, 0.6, 1.27, 1.0 };
        return g[std::clamp (t, 0, fCount - 1)];
    }
    void prepare (double fs, uint32_t seed)
    {
        cls.prepare (fs, seed);
        kum.prepare (fs); vil.prepare (fs); kat.prepare (fs);
        ar.prepare (fs); ar.setSeed (seed); ar.setRadio (0.0); ar.setRate (5.0);
        muo.prepare (fs); kui.prepare (fs); kuiK = 1.0 - std::exp (-1.0 / (0.006 * std::max (8000.0, fs)));
        type = -1;
    }
    void setType (int t)
    {
        if (t == type) return;
        type = t;
        if (classicOf (t) >= 0) { cls.setType (classicOf (t)); cls.reset(); }
        else if (t == fKumiankka) kum.reset();
        else if (t == fVillapaita) vil.reset();
        else if (t == fAvaruusradio) ar.reset();
        else if (t == fKuikka) { kui.reset(); kuiG = kuiT; }
        else if (t >= fMuovi12) { muo.setMode (t - fMuovi12); muo.reset(); }
        else kat.reset();
    }
    void reset() { const int t = type; type = -1; setType (t); }
    void set (double c, double reso, double drive, double luonne, double analog)
    {
        switch (type)
        {
            case fKumiankka: kum.set (c, reso, drive); break;
            // kuten kh::Suodin: pari aina päällä, LUONNE = Varjo, taso sovitetaan resonanssin mukaan
            case fKuikka: kuiP = { c, reso, 1.0, luonne, drive, 0.5 }; kuiT = kh::Suodin::kuikkaMakeup (reso); break;
            case fVillapaita: vil.setAcid (luonne); vil.set (c, reso, 0.35 + 0.65 * drive); break;
            case fKatkarapuLP: case fKatkarapuBP: case fKatkarapuHP: kat.set (c, reso, drive); break;
            case fMuovi12: case fMuovi24: case fMuoviMoog: muo.set (c, reso, drive); break;
            case fAvaruusradio:
            {
                // cutoff valitsee vokaalin (a ... u), Luonne = mutina, Drive = huono kuuluvuus
                const double v = std::clamp (std::log2 (c / 150.0) / std::log2 (8000.0 / 150.0), 0.0, 1.0);
                ar.setVowel (1.0 - v); ar.setSharpness (reso); ar.setBabble (luonne); ar.setRadio (drive);
                break;
            }
            default:
                cls.set (c, type == fSerge ? 0.7 * reso : reso, drive, 0, luonne, analog);
                break;
        }
    }
    double process (float x)
    {
        const double g = gain (type);
        switch (type)
        {
            case fKumiankka: return g * kum.process (x);
            case fKuikka: kuiG += kuiK * (kuiT - kuiG); return g * kuiG * kui.process (x, kuiP);
            case fVillapaita: return g * vil.process (x);
            case fKatkarapuLP: return g * kat.process (x).lp;
            case fKatkarapuBP: return g * kat.process (x).bp;
            case fKatkarapuHP: return g * kat.process (x).hp;
            case fAvaruusradio: return g * ar.process (x);
            case fMuovi12: case fMuovi24: case fMuoviMoog: return g * muo.process (x);
            // MS-20: resonanssin rajoitus riippuu tasosta; mallin nimellistaso on tulon huippu 1 (yksi saha täällä 0,5)
            case fMs20: case fMs20Ota: return g * 0.5 * cls.process (2.0f * x);
            // MRG LPF/a: tuloasteen kyllästys riippuu tasosta, sama nimellistaso (tulon huippu 1)
            case fMrgLpfA: return g * 0.5 * cls.process (2.0f * x);
            default: return g * cls.process (x);
        }
    }
    // stereopari: VCS3 lasketaan molemmille kanaville samalla kertaa (sama tulos kuin kahdella process-kutsulla)
    static void processPair (VoiceFilter& l, VoiceFilter& r, float xl, float xr, double& yl, double& yr)
    {
        if (l.type != fVcs3 || r.type != fVcs3) { yl = l.process (xl); yr = r.process (xr); return; }
        float a, b;
        kh::ClassicFilter::processPair (l.cls, r.cls, xl, xr, a, b);
        yl = gain (fVcs3) * a; yr = gain (fVcs3) * b;
    }
};

// ---------------------------------------------------------------------------
// Ohjausnopeudella (8 näytteen välein) lasketut globaalit tiedot äänille
struct Ctx
{
    const Params* p = nullptr;
    double fs = 48000.0;
    double bendSt = 0.0, modWheel = 0.0, bpm = 120.0;
    const double* glfo[2] {};    // globaalit (ei-retrig) LFO-arvot ohjausaskelittain
    int nSteps = 1;
};

class Voice
{
public:
    static constexpr int kMaxUni = 7, kCtl = 8;

    void prepare (double sampleRate, int index)
    {
        fs = sampleRate;
        idx = index;
        rng.seed ((uint32_t) (index * 7919 + 17));
        // äänikortti: pysyvät yksilölliset poikkeamat
        cardTune = rng.bi(); cardCut = rng.bi(); cardEnv = rng.bi(); cardPw = rng.bi();
        for (auto& d : cardDet) d = rng.bi();
        for (auto& o : osc) for (auto& d : o) d.ph = rng.uni();
        for (int o = 0; o < 2; ++o)
            for (int k = 0; k < kMaxUni; ++k) ss[o][k].reset ((uint32_t) (index * 97 + o * 31 + k * 7 + 5));
        subO.ph = rng.uni();
        auto seed = rng; // vanhojen ohjelmien satunnaisjono ei muutu
        for (auto& h : sheen) h = { seed.uni(), 0, 0 };
        shineNow = 0;
        filt[0].prepare (fs, (uint32_t) (index * 2 + 1));
        filt[1].prepare (fs, (uint32_t) (index * 2 + 2));
        hpL.reset(); hpR.reset();
        env1 = {}; env2 = {};
        state = Off;
    }

    bool isOff() const { return state == Off; }
    bool isHeld() const { return state == On && ! released; }
    bool isReleased() const { return state == On && released; }
    bool isFading() const { return state == Fading; }
    int note() const { return curNote; }
    const Env& envelope (int index) const { return index == 0 ? env1 : env2; }
    double level() const { return env2.v; }
    long age() const { return startedAt; }
    bool sustained = false;

    void start (int note_, float vel, double fromPitch, bool glide, bool retrigger, long stamp, const Params& p)
    {
        const bool wasOn = state == On;
        curNote = note_;
        target = note_;
        pitch = glide && p.glide > 0.0005f ? fromPitch : (double) note_;
        velocity = vel;
        released = false;
        sustained = false;
        startedAt = stamp;
        state = On;
        fade = 1.0;
        if (retrigger || ! wasOn)
        {
            env1.gateOn(); env2.gateOn();
            penv = 1.0;
            lfoT = 0.0;
            for (int i = 0; i < 2; ++i) if (p.lfo[i].retrig) { lfoPh[i] = 0.0; lfoSh[i] = rng.bi(); }
        }
        if (! wasOn)
        {
            shineNow = p.shine;
            filt[0].reset(); filt[1].reset(); y1L = y1R = 0;
            // unison: kopiot satunnaisesta vaiheesta, ettei iskuun tule toistuvaa vaihepyyhkäisyä
            if (p.unison > 1 && p.oscStart == osFree) for (auto& o : osc) for (auto& d : o) d.ph = rng.uni();
        }
        if (p.oscStart != osFree && (retrigger || ! wasOn)) resetPhase (p);
        ctr = 0;
    }
    // alkuvaihe: kopio 0 alkaa valitusta kohdasta, unisonin muut kultaisen leikkauksen välein (sama joka nuotilla)
    void resetPhase (const Params& p)
    {
        const double base = p.oscStart == osEdge ? 0.0 : 0.5;
        for (int o = 0; o < 2; ++o)
            for (int k = 0; k < kMaxUni; ++k)
            {
                auto& d = osc[(size_t) o][(size_t) k];
                d.ph = std::fmod (base + 0.6180339887 * k, 1.0);
                d.y1 = sh[o].at (d.ph);
                ss[o][k].reset ((uint32_t) (idx * 97 + o * 31 + k * 7 + 5));
            }
        subO.ph = 0.0; subO.y1 = subShape.at (0.0);
    }
    // legato: sävel vaihtuu, verhokäyrät jatkavat
    void legatoTo (int note_, bool glide, const Params& p)
    {
        curNote = note_; target = note_;
        if (! (glide && p.glide > 0.0005f)) pitch = note_;
        released = false;
    }
    void release() { released = true; env1.gateOff(); env2.gateOff(); }
    void steal() { if (state == On) { state = Fading; } }
    void kill() { state = Off; env1 = {}; env2 = {}; }

    // lisää äänen L:ään ja R:ään
    void render (float* L, float* R, int n, const Ctx& c)
    {
        if (state == Off) return;
        const Params& p = *c.p;
        const int uni = std::clamp (p.unison, 1, kMaxUni);
        const bool stereo = (uni > 1 || p.shine > 0 || shineNow > 0) && p.spread > 0.01f;
        const double kFade = std::exp (-1.0 / (0.004 * fs));
        const int ft = std::clamp (p.filterType, 0, fCount - 1);
        filt[0].setType (ft); filt[1].setType (ft);
        const double an = p.analog;
        env1.set (p.env1, fs, 1.0 + 0.12 * an * cardEnv);
        env2.set (p.env2, fs, 1.0 - 0.10 * an * cardEnv);
        const double velAmp = 1.0 - p.velAmp * (1.0 - velocity);
        const double uniNorm = 1.0 / std::sqrt ((double) uni);
        const double lvl1 = p.lvl1, lvl2 = p.lvl2, subL = p.sub, noiseL = p.noise, ringL = p.ring;
        const bool fmOn = p.fm > 0.0005f || std::abs (p.fmEnv) > 0.0005f;
        const double kFm = 1.0 - std::exp (-1.0 / (0.002 * fs));
        setupHpf (p.hpf);

        // kerrosten panorointi (NL3-henkinen stereo-unison): paikka ei seuraa viritystä, vaan ±-parit
        // vuorottelevat puolia, jolloin kumpaankin kanavaan tulee sekä alas että ylös viritettyjä kopioita
        // ja kanavat huojuvat eri tahdissa. DCO 2 on peilikuva DCO 1:stä. Monosumma ei muutu.
        double gl[2][kMaxUni], gr[2][kMaxUni];
        {
            double pos[kMaxUni] {};
            const int pairs = uni / 2;
            for (int j = 1; j <= pairs; ++j)
            {
                const int lo = pairs - j, hi = uni - 1 - (pairs - j);   // j. pari keskeltä ulospäin
                const double mag = (double) j / pairs;
                const double sgn = (j & 1) ? 1.0 : -1.0;               // pariton pari: matala vasemmalle
                pos[lo] = -sgn * mag; pos[hi] = sgn * mag;
            }
            for (int o = 0; o < 2; ++o)
                for (int k = 0; k < uni; ++k)
                {
                    const double th = (0.5 + 0.5 * p.spread * (o == 0 ? pos[k] : -pos[k])) * 0.5 * kPi;
                    gl[o][k] = std::cos (th) * std::sqrt (2.0);
                    gr[o][k] = std::sin (th) * std::sqrt (2.0);
                }
        }

        for (int i = 0; i < n; ++i)
        {
            if (ctr == 0) control (c, std::min (i / kCtl, c.nSteps - 1), uni);
            ctr = (ctr + 1) % kCtl;

            const double e1 = env1.tick();
            const double e2 = env2.tick();
            envNow1 = e1;
            if (state == Fading) { fade *= kFade; if (fade < 1.0e-4) { kill(); return; } }
            else if (env2.st == Env::Idle && released) { kill(); return; }

            fmNow += (fmTarget - fmNow) * kFm;
            double sL = 0.0, sR = 0.0;
            for (int k = 0; k < uni; ++k)
            {
                bool w; double dw = 0.0;
                double o1 = osc[0][k].tick (sh[0], inc[0][k], w, dw);
                double o2;
                const bool syncNow = p.sync && w;
                // FM: DCO 1:n lähtö (ennen mikseriä, joten DCO 1:n tason voi vetää nollaan) siirtää DCO 2:n sinin ja kolmion vaihetta
                const double pm = fmOn ? fmNow * o1 * (1.0 / (2.0 * kPi)) : 0.0;
                if (syncNow) o2 = osc[1][k].tickSync (sh[1], inc[1][k], dw, pm);
                else { bool w2; double d2; o2 = osc[1][k].tick (sh[1], inc[1][k], w2, d2, pm); }
                const double rm = ringL > 0.0 ? ringL * o1 * o2 : 0.0;
                if (superL[0] > 0.0) o1 += superL[0] * ss[0][k].tick (inc[0][k]);
                if (superL[1] > 0.0) o2 += superL[1] * ss[1][k].tick (inc[1][k], syncNow ? dw : -1.0);
                if (stereo) { sL += gl[0][k] * lvl1 * o1 + gl[1][k] * (lvl2 * o2 + rm); sR += gr[0][k] * lvl1 * o1 + gr[1][k] * (lvl2 * o2 + rm); }
                else sL += lvl1 * o1 + lvl2 * o2 + rm;
            }
            sL *= uniNorm; sR *= uniNorm;
            if (p.shine > 0 || shineNow > 0)
            {
                shineNow += kFm * (p.shine - shineNow);
                if (shineNow < 1e-7 && p.shine == 0) shineNow = 0;
                double pair[2] {};
                for (int j = 0; j < 12; ++j)
                {
                    auto& h = sheen[j];
                    if (h.gain == 0) continue;
                    h.phase += h.step;
                    if (h.phase >= 1.0) h.phase -= 1.0;
                    pair[j & 1] += h.gain * std::sin (2.0 * kPi * h.phase);
                }
                const double amount = shineNow * (0.18 + 0.82 * e1) * (0.45 + 0.55 * velocity);
                const double mid = amount * (pair[0] + pair[1]);
                const double side = stereo ? amount * p.spread * (pair[0] - pair[1]) : 0.0;
                sL += mid + side;
                sR += mid - side;
            }
            bool ws; double ds;
            const double so = subL > 0.0 ? subL * subO.tick (subShape, subInc, ws, ds) : 0.0;
            const double no = noiseL > 0.0 ? noiseL * rng.bi() : 0.0;
            const double common = so + no;
            double xL = 0.5 * (sL + common);
            double xR = 0.5 * (sR + common);

            xL = hpf (hpL, xL);
            double yL, yR;
            if (stereo) { xR = hpf (hpR, xR); VoiceFilter::processPair (filt[0], filt[1], (float) xL, (float) xR, yL, yR); }
            else yL = yR = filt[0].process ((float) xL);

            const double amp = e2 * velAmp * trem * fade;
            L[i] += (float) (yL * amp);
            R[i] += (float) (yR * amp);
        }
    }

private:
    enum State { Off, On, Fading } state = Off;
    double fs = 48000.0;
    int idx = 0;
    Rng rng;
    double cardTune = 0, cardCut = 0, cardEnv = 0, cardPw = 0;
    struct Partial { double phase = 0, step = 0, gain = 0; };
    Partial sheen[12];
    double shineNow = 0;
    double cardDet[kMaxUni] {};   // äänipaikan oma pieni detune-poikkeama: soinnun sävelet eivät huoju samassa tahdissa
    std::array<std::array<Dco, kMaxUni>, 2> osc {};
    kfx::Supersaw ss[2][kMaxUni];
    double superL[2] {};   // supersahan taso (0 = pois)
    Dco subO;
    Shape sh[2], subShape { 0, 1, 0, 0.5 };
    double inc[2][kMaxUni] {};
    double subInc = 0.0;
    VoiceFilter filt[2];
    Env env1, env2;
    double envNow1 = 0.0;
    double fmNow = 0.0, fmTarget = 0.0;
    int curNote = 60;
    double target = 60, pitch = 60, velocity = 1.0, penv = 0.0, lfoT = 0.0, fade = 1.0, trem = 1.0;
    double lfoPh[2] {}, lfoSh[2] {};
    double drift[2] {}, driftT[2] {};
    int driftN = 0;
    bool released = false;
    long startedAt = 0;
    int ctr = 0;
    double y1L = 0, y1R = 0;

    // HPF: Junon 4 asentoa (0 = bassokorostus, 1 = ohi, 2 = 240 Hz, 3 = 720 Hz)
    struct OnePole { double z = 0; void reset() { z = 0; } };
    OnePole hpL, hpR;
    int hpfMode = 1;
    double hpA = 0.0;
    void setupHpf (int m)
    {
        hpfMode = std::clamp (m, 0, 3);
        const double fc = hpfMode == 0 ? 110.0 : hpfMode == 2 ? 240.0 : 720.0;
        hpA = 1.0 - std::exp (-2.0 * kPi * fc / fs);
    }
    double hpf (OnePole& s, double x)
    {
        if (hpfMode == 1) return x;
        s.z += (x - s.z) * hpA;          // alipäästö
        if (hpfMode == 0) return x + 0.7 * s.z;   // bassokorostus (~+4,6 dB alhaalla)
        return x - s.z;
    }

    void control (const Ctx& c, int step, int uni)
    {
        const Params& p = *c.p;
        const double dtc = kCtl / fs;
        const double an = p.analog;

        // glide (RC-tyylinen) ja pitch-envelope
        if (p.glide > 0.0005f) pitch += (target - pitch) * (1.0 - std::exp (-dtc / (p.glide / 3.0)));
        else pitch = target;
        penv *= std::exp (-dtc / std::max (0.005, (double) p.penvTime / 4.6));

        // oskillaattorien hidas ryömintä
        if (--driftN <= 0)
        {
            driftT[0] = rng.bi(); driftT[1] = rng.bi();
            driftN = (int) ((0.4 + 1.2 * rng.uni()) * fs / kCtl);
        }
        for (int i = 0; i < 2; ++i) drift[i] += (driftT[i] - drift[i]) * (dtc / 0.8);

        // LFO:t
        lfoT += dtc;
        double lv[2];
        for (int i = 0; i < 2; ++i)
        {
            const LfoP& l = p.lfo[i];
            if (l.retrig)
            {
                const double beats = syncBeats (l.sync);
                const double hz = beats > 0.0 ? c.bpm / 60.0 / beats : (double) l.rate;
                lfoPh[i] += hz * dtc;
                if (lfoPh[i] >= 1.0) { lfoPh[i] -= std::floor (lfoPh[i]); lfoSh[i] = rng.bi(); }
                lv[i] = lfoWave (l.shape, lfoPh[i], lfoSh[i]);
            }
            else lv[i] = c.glfo[i][step];
            if (l.delay > 0.001f)
                lv[i] *= std::clamp ((lfoT - 0.5 * l.delay) / (0.5 * l.delay), 0.0, 1.0);
        }

        // sävel
        const double vib = lv[0] * (p.lfo[0].toPitch + c.modWheel * p.mwVib) + lv[1] * p.lfo[1].toPitch;
        const double base = pitch + c.bendSt + vib + an * (0.06 * cardTune);
        const double pe = p.penvAmt * penv;
        if (p.shine > 0 || shineNow > 0)
        {
            // Erillinen rekisteri seuraa soivaa kosketinta, ei DCO:n oktaavivalintaa.
            const double step = 440.0 * std::exp2 ((base - 69.0) / 12.0) / fs;
            constexpr double level[] = { 0.12, 0.18, 0.33, 0.30, 0.22, 0.14 };
            constexpr double offset[] = { -0.0031, 0.0036, 0.0025, -0.0038, -0.0022, 0.0019,
                                           0.0014, -0.0017, -0.0009, 0.0011, 0.00065, -0.00052 };
            for (int j = 0; j < 12; ++j)
            {
                auto& h = sheen[j];
                h.step = step * (2 << (j / 2)) * (1.0 + offset[j] * (1.0 + 0.1 * cardTune));
                h.gain = level[j / 2] * std::clamp ((0.46 - h.step) / 0.10, 0.0, 1.0);
            }
        }
        for (int o = 0; o < 2; ++o)
        {
            const OscP& op = p.osc[o];
            double st = base + 12.0 * op.oct + op.semi + 0.01 * op.fine + an * 0.05 * drift[o];
            if (o == 1 || p.penvDest == 0) st += pe;
            const double f = 440.0 * std::exp2 ((st - 69.0) / 12.0);
            for (int k = 0; k < uni; ++k)
            {
                const double off = uni > 1 ? (2.0 * k / (uni - 1) - 1.0) : 0.0;
                // detune: 0..1 -> enintään ±50 senttiä, kerrokset hieman epätasaisesti kuten supersahassa
                const double cents = 50.0 * p.detune * p.detune * off * (1.0 + 0.08 * (k & 1 ? 1 : -1) * std::abs (off))
                                     * (1.0 + (0.06 + 0.10 * an) * cardDet[k]);
                inc[o][k] = std::min (0.45, f * std::exp2 (cents / 1200.0) / fs);
            }
            // pulssin leveys
            double mod = 0.0;
            switch (op.pwmSrc)
            {
                case pLfo1: mod = 0.5 * (lv[0] + 1.0); break;
                case pLfo2: mod = 0.5 * (lv[1] + 1.0); break;
                case pEnv1: mod = envNow1; break;
                default: break;
            }
            const double w = std::clamp (op.pw + op.pwm * mod + 0.02 * an * cardPw, 0.0, 0.92);
            sh[o].a = op.super ? 0.0 : op.saw; sh[o].b = op.pulse; sh[o].c = op.pwsaw; sh[o].d = op.sine; sh[o].e = op.tri;
            sh[o].alpha = op.alpha && op.pwsaw > 0.0f;
            // Fade out the added partial near Nyquist, allowing for unison spread.
            sh[o].harmonic = op.harmonic;
            sh[o].partial = op.dual * std::clamp ((0.46 - 1.04 * op.harmonic * f / fs) / 0.10, 0.0, 1.0);
            sh[o].raw = p.alias;
            subShape.raw = p.alias;
            superL[o] = op.super ? 1.15 * op.saw : 0.0;
            if (op.super)
                for (int k = 0; k < uni; ++k) { ss[o][k].set (p.ssDet, p.ssMix); ss[o][k].setAliasing (p.alias); }
            sh[o].pw = 0.5 - 0.46 * w;
            sh[o].sm = 2.0 * w * w;   // v0.8: LEVEYS (ja PWM) kirkastaa siniä: 0 = puhdas, ylhäällä sahamainen (neliöllinen: alkupää hienovarainen)
            if (o == 0)
                subInc = std::min (0.45, f / 2.0 / fs);   // v0.8: aina −1 okt (sub-oktaavin valinta poistettu)
        }

        // FM: määrä 0..1 (+ ENV 1) -> indeksi 0..12 rad (neliöllinen: alkupää tarkka)
        {
            const double a = std::clamp ((double) p.fm + p.fmEnv * envNow1, 0.0, 1.0);
            fmTarget = 12.0 * a * a;
        }
        // suodin
        const double kt = p.keyTrack * (pitch - 60.0) / 12.0;
        const double envOct = 7.0 * p.envAmt * envNow1;
        const double velOct = 3.0 * p.velCut * (velocity - 0.5);
        const double lfoOct = lv[1] * p.lfo[1].toCut;   // v0.8: vain LFO 2 -> cutoff (LFO 1 -> exciter)
        const double anOct = an * 0.12 * cardCut;
        const double cut = std::clamp (p.cutoff * std::exp2 (kt + envOct + velOct + lfoOct + anOct), 20.0, 20000.0);
        filt[0].set (cut, p.reso, p.drive, p.luonne, an);
        if ((uni > 1 || p.shine > 0 || shineNow > 0) && p.spread > 0.01f) filt[1].set (cut * (1.0 + 0.01 * an), p.reso, p.drive, p.luonne, an);

        // tremolo
        trem = 1.0;
        for (int i = 0; i < 2; ++i) trem *= 1.0 - p.lfo[i].toAmp * 0.5 * (1.0 - lv[i]);
    }
};

// ---------------------------------------------------------------------------
// Chord memory: yksi kosketin soittaa soinnun (rave- ja trance-stabit). Lisäsävelet perussävelen päälle.
struct ChordDef { const char* name; int n; int iv[4]; };
inline const ChordDef* chordTable()
{
    static const ChordDef t[] = {
        { "Pois", 0, { 0, 0, 0, 0 } },
        { "Kvintti", 1, { 7, 0, 0, 0 } },
        { "Oktaavi", 1, { 12, 0, 0, 0 } },
        { "Kvintti + okt", 2, { 7, 12, 0, 0 } },
        { "Duuri", 2, { 4, 7, 0, 0 } },
        { "Molli", 2, { 3, 7, 0, 0 } },
        { "Duuri 7", 3, { 4, 7, 11, 0 } },
        { "Molli 7", 3, { 3, 7, 10, 0 } },
        { "Sus2", 2, { 2, 7, 0, 0 } },
        { "Sus4", 2, { 5, 7, 0, 0 } },
        { "Molli 9 (rave)", 3, { 3, 7, 14, 0 } },
        { "Kvartit", 2, { 5, 10, 0, 0 } },
        { "Molli + okt", 3, { 3, 7, 12, 0 } },
        { "Duuri + okt", 3, { 4, 7, 12, 0 } },
        { "Oma", 0, { 0, 0, 0, 0 } },
    };
    return t;
}
constexpr int kChordCount = 15, kChordOwn = 14;

// ---------------------------------------------------------------------------
// Kaksi erillistä äänipankkia. Nuottien jako, sustain, LFO:t ja vapautukset
// pysyvät kerroskohtaisina myös silloin, kun vain toinen kerros on monofoninen.
class VoiceBank
{
public:
    static constexpr int kPool = 24, kMaxVoices = 16;
    void prepare (double rate, int offset, size_t count)
    {
        fs = rate;
        for (int i = 0; i < kPool; ++i) voices[(size_t) i].prepare (fs, i + offset);
        for (auto& v : glfo) v.reserve (count / Voice::kCtl + 2);
        grng.seed ((uint32_t) (99 + offset));
        glfoPh[0] = glfoPh[1] = glfoSh[0] = glfoSh[1] = 0;
        sus = false;
    }
    void stop (bool hard)
    {
        nHeld = 0;
        for (auto& v : voices)
        {
            v.sustained = false;
            if (hard) v.kill(); else v.release();
        }
    }
    void sustainPedal (bool down)
    {
        sus = down;
        if (! down)
            for (auto& v : voices)
                if (v.sustained) { v.sustained = false; v.release(); }
    }

    void noteOnRaw (int note, float vel, const Params& p)
    {
        ++stamp;
        const bool anyHeld = nHeld > 0;
        const double from = lastPitch < 0 ? note : lastPitch;
        const bool glide = p.glideMode == gAlways || (p.glideMode == gLegato && anyHeld);
        push (note);
        lastPitch = note;

        if (p.voiceMode != vmPoly)
        {
            Voice& v = voices[0];
            const bool legato = p.voiceMode == vmLegato && anyHeld && v.isHeld();
            if (legato) v.legatoTo (note, glide, p);
            else v.start (note, vel, from, glide, true, stamp, p);
            return;
        }

        // sama nuotti soi jo -> sama ääni (ei kasaudu)
        for (auto& v : voices)
            if (! v.isOff() && ! v.isFading() && v.note() == note) { v.start (note, vel, from, glide, true, stamp, p); return; }

        const int limit = std::clamp (p.voices, 1, kMaxVoices);
        int active = 0;
        for (auto& v : voices) if (! v.isOff() && ! v.isFading()) ++active;
        if (active >= limit)
        {
            // varastetaan: ensin hiljaisin vapautettu, muuten vanhin pohjassa oleva
            Voice* victim = nullptr;
            for (auto& v : voices)
                if (v.isReleased() && (! victim || v.level() < victim->level())) victim = &v;
            if (! victim)
                for (auto& v : voices)
                    if (v.isHeld() && (! victim || v.age() < victim->age())) victim = &v;
            if (victim) victim->steal();
        }
        // vapaa äänipaikka kiertävässä järjestyksessä (eri äänikortit vuorotellen)
        Voice* slot = nullptr;
        for (int k = 0; k < kPool && ! slot; ++k)
        {
            Voice& v = voices[(size_t) ((rr + k) % kPool)];
            if (v.isOff()) { slot = &v; rr = (rr + k + 1) % kPool; }
        }
        if (! slot)
            for (auto& v : voices) if (v.isFading()) { v.kill(); slot = &v; break; }
        if (slot) slot->start (note, vel, from, glide, true, stamp, p);
    }

    void noteOffRaw (int note, const Params& p)
    {
        remove (note);
        if (p.voiceMode != vmPoly)
        {
            Voice& v = voices[0];
            if (v.note() != note) return;
            if (nHeld > 0)
            {
                const int back = held[(size_t) nHeld - 1];
                const bool glide = p.glideMode != gOff;
                if (p.voiceMode == vmLegato) v.legatoTo (back, glide, p);
                else v.start (back, 0.8f, v.note(), glide, true, ++stamp, p);
                lastPitch = back;
            }
            else if (sus) v.sustained = true;
            else v.release();
            return;
        }
        for (auto& v : voices)
            if (v.isHeld() && v.note() == note)
            {
                if (sus) v.sustained = true;
                else v.release();
            }
    }

    void render (float* L, float* R, int n, const Params& p, double bpm,
                 double ppq, bool playing, double bendNorm, double mw)
    {
        // globaalit LFO:t ohjausaskelittain (vapaa vaihe tai tahdistettuna isännän ppq:sta)
        const int steps = n / Voice::kCtl + 2;
        for (int i = 0; i < 2; ++i)
        {
            if ((int) glfo[i].size() < steps) glfo[i].resize ((size_t) steps);
            const LfoP& l = p.lfo[i];
            const double beats = syncBeats (l.sync);
            const double hz = beats > 0.0 ? bpm / 60.0 / beats : (double) l.rate;
            if (beats > 0.0 && playing) glfoPh[i] = ppq / beats - std::floor (ppq / beats);
            for (int s = 0; s < steps; ++s)
            {
                glfo[i][(size_t) s] = lfoWave (l.shape, glfoPh[i], glfoSh[i]);
                if (s * Voice::kCtl < n)
                {
                    glfoPh[i] += hz * Voice::kCtl / fs;
                    if (glfoPh[i] >= 1.0) { glfoPh[i] -= std::floor (glfoPh[i]); glfoSh[i] = grng.bi(); }
                }
            }
        }
        Ctx c;
        c.p = &p; c.fs = fs; c.bpm = bpm;
        c.bendSt = bendNorm * p.bend;
        c.modWheel = mw;
        c.glfo[0] = glfo[0].data(); c.glfo[1] = glfo[1].data();

        c.nSteps = steps;
        for (auto& v : voices) v.render (L, R, n, c);

    }
    const Voice* latest() const
    {
        const Voice* last = nullptr;
        for (const auto& voice : voices)
            if (!voice.isOff() && !voice.isFading() && (!last || voice.age() > last->age())) last = &voice;
        return last;
    }
    int activeVoices() const
    {
        int a = 0;
        for (auto& v : voices) if (! v.isOff()) ++a;
        return a;
    }

    std::vector<double> glfo[2];
private:
    double fs = 48000;
    bool sus = false;
    std::array<Voice, kPool> voices;
    int rr = 0;
    long stamp = 0;
    double lastPitch = -1.0;
    std::array<int, 32> held {};
    int nHeld = 0;
    double glfoPh[2] {}, glfoSh[2] {};
    Rng grng;

    void push (int note)
    {
        remove (note);
        if (nHeld == (int) held.size()) { std::rotate (held.begin(), held.begin() + 1, held.end()); --nHeld; }
        held[(size_t) nHeld++] = note;
    }
    void remove (int note)
    {
        for (int i = 0; i < nHeld; ++i)
            if (held[(size_t) i] == note)
            {
                for (int j = i; j < nHeld - 1; ++j) held[(size_t) j] = held[(size_t) j + 1];
                --nHeld;
                return;
            }
    }
};

class Engine
{
public:
    static constexpr int kPool = VoiceBank::kPool, kMaxVoices = VoiceBank::kMaxVoices;
    static constexpr double kMaster = 0.8;

    void prepare (double sampleRate, int maxBlock = 4096)
    {
        fs = sampleRate;
        const size_t count = (size_t) std::max (4096, maxBlock);
        leftB.reserve (count); rightB.reserve (count);
        a.prepare (fs, 0, count);
        b.prepare (fs, kPool, count);
        blend = p.layerOn ? p.balance : 0.0;
        blendRate = 1.0 - std::exp (-1.0 / (0.008 * fs));
        for (auto& d : dist) d.prepare (fs);
        for (auto& channel : distDl) channel.fill (0.0f);
        distDw = 0;
        sat.setFixedLatency (true); sat.prepare (fs);
        chorus.prepare (fs);
        exciter.prepare (fs);
        for (auto& ph : phaser) ph.prepare (fs);
        delay.prepare (fs, 6.0);
        sali.prepare (fs, 11);
        levy.prepare (fs, 12);
        huone.prepare (fs, 13);
        jousi.prepare (fs, 14);
        aukko.prepare (fs, 15);
        meri.prepare (fs, 16);
        allNotesOff (true);
        applyFx();
    }
    static constexpr int latencySamples() { return kh::Oversampler2x::latency() + kfx::Dist::latency() + kfx::Saturaatio::latency(); }

    void setParams (const Params& np) { setLayers (np, np); }

    void setLayers (const Params& np, const Params& second)
    {
        if (second.voiceMode != layerB.voiceMode) b.stop (false);
        if (! np.layerOn && p.layerOn) b.stop (false);
        layerB = second;
        if (np.voiceMode != p.voiceMode) allNotesOff (false);
        if (np.arpOn != p.arpOn) { arpStop(); arpN = 0; arpDown = 0; allNotesOff (false); }
        if (! np.arpLatch && p.arpLatch && arpDown == 0) { arpStop(); arpN = 0; }   // LATCH pois: pidetyt pois
        p = np;
        applyFx();
    }
    void setTransport (double bpm_, double ppq_, bool playing_)
    {
        bpm = bpm_ > 1.0 ? bpm_ : 120.0;
        playing = playing_;
        if (playing_) { ppq = ppq_; arpClock = ppq_; }
    }
    void pitchBend (double norm) { bendNorm = std::clamp (norm, -1.0, 1.0); }
    void modWheel (double v) { mw = std::clamp (v, 0.0, 1.0); }

    void sustainPedal (bool down) { a.sustainPedal (down); b.sustainPedal (down); }
    void noteOnRaw (int note, float vel)
    {
        a.noteOnRaw (note, vel, p);
        if (p.layerOn) b.noteOnRaw (note, vel, layerB);
    }
    void noteOffRaw (int note)
    {
        a.noteOffRaw (note, p);
        if (p.layerOn) b.noteOffRaw (note, layerB);
    }

    // soitetut nuotit: arpeggiaattorin kautta, jos se on päällä
    void noteOn (int note, float vel) { if (p.arpOn) arpKeyDown (note, vel); else playNote (note, vel); }
    void noteOff (int note) { if (p.arpOn) arpKeyUp (note); else stopNote (note); }

    // chord memory: perussävel + soinnun lisäsävelet (vain poly-tilassa)
    void playNote (int note, float vel)
    {
        noteOnRaw (note, vel);
        int iv[4]; const int k = chordNotes (iv);
        for (int i = 0; i < k; ++i) if (note + iv[i] >= 0 && note + iv[i] <= 127) noteOnRaw (note + iv[i], vel);
    }
    void stopNote (int note)
    {
        noteOffRaw (note);
        int iv[4]; const int k = chordNotes (iv);
        for (int i = 0; i < k; ++i) if (note + iv[i] >= 0 && note + iv[i] <= 127) noteOffRaw (note + iv[i]);
    }
    int chordNotes (int* iv) const
    {
        if (p.voiceMode != vmPoly || p.chord <= 0 || p.chord >= kChordCount) return 0;
        if (p.chord == kChordOwn)
        {
            int k = 0;
            for (int x : p.chordIv) if (x != 0) iv[k++] = x;
            return k;
        }
        const auto& c = chordTable()[p.chord];
        for (int i = 0; i < c.n; ++i) iv[i] = c.iv[i];
        return c.n;
    }

    void allNotesOff (bool hard)
    {
        a.stop (hard); b.stop (hard);
        arpStop(); arpN = 0; arpDown = 0;
        if (hard)
        {
            chorus.prepare (fs);
            exciter.prepare (fs);
            delay.reset(); sali.reset(); levy.reset(); huone.reset(); jousi.reset(); aukko.reset(); meri.reset();
        }
    }

    // arpeggiaattori: lohko pilkotaan askelten ja gaten kohdista (näytetarkka)
    void render (float* L, float* R, int n)
    {
        if (! p.arpOn || arpN == 0) { arpClock += n * bpm / 60.0 / fs; renderBlock (L, R, n); return; }
        const double bps = bpm / 60.0 / fs;   // iskua / näyte
        int pos = 0;
        while (pos < n)
        {
            // seuraava tapahtuma: askel tai gaten loppu
            double nextB = arpNext;
            if (arpCur >= 0 && arpOffAt < nextB) nextB = arpOffAt;
            int k = (int) std::ceil ((nextB - arpClock) / bps - 1e-9);
            k = std::clamp (k, 0, n - pos);
            if (k > 0) { renderBlock (L + pos, R + pos, k); pos += k; arpClock += k * bps; }
            if (pos >= n && arpClock < nextB - 1e-9) break;
            if (arpCur >= 0 && arpClock >= arpOffAt - 1e-9) { stopNote (arpCur); arpCur = -1; }
            if (arpClock >= arpNext - 1e-9) arpStep();
            if (arpN == 0) { if (pos < n) { renderBlock (L + pos, R + pos, n - pos); arpClock += (n - pos) * bps; } return; }
        }
    }

    void renderBlock (float* L, float* R, int n)
    {
        a.render (L, R, n, p, bpm, ppq, playing, bendNorm, mw);
        if (p.layerOn || blend > 0)
        {
            leftB.resize ((size_t) n); rightB.resize ((size_t) n);
            std::fill (leftB.begin(), leftB.end(), 0.0f);
            std::fill (rightB.begin(), rightB.end(), 0.0f);
            b.render (leftB.data(), rightB.data(), n, layerB, bpm, ppq, playing, bendNorm, mw);
            const double target = p.layerOn ? p.balance : 0.0;
            for (int i = 0; i < n; ++i)
            {
                blend += (target - blend) * blendRate;
                L[i] += (float) (blend * (leftB[(size_t) i] - L[i]));
                R[i] += (float) (blend * (rightB[(size_t) i] - R[i]));
            }
            if (! p.layerOn && blend < 0.00001) { b.stop (true); blend = 0; }
        }
        const auto& glfo = a.glfo;
        const int steps = n / Voice::kCtl + 2;
        const double vol = kMaster * std::pow (10.0, p.volumeDb / 20.0);
        const bool doDist = p.distMix > 0.001f, doPh = p.phAmt > 0.001f, doDl = p.dlMix > 0.001f, doRv = p.rvMix > 0.001f, doExc = p.excAmt > 0.001f;
        const double dPpq = bpm / 60.0 / fs;
        const double phOff = 0.25 * kfx::phaserQuarters (p.phRate);
        const bool excMod = doExc && std::abs (p.lfo[0].toExc) > 0.001f;   // v0.8: vain LFO 1 -> exciter
        for (int i = 0; i < n; ++i)
        {
            if (excMod && (i % Voice::kCtl) == 0)   // LFO -> exciterin taajuus (ohjausnopeus)
            {
                const size_t st = (size_t) std::min (i / Voice::kCtl, steps - 1);
                exciter.set (p.excAmt, p.excHz * std::exp2 (p.lfo[0].toExc * glfo[0][st]));
            }
            float l = L[i], r = R[i];
            if (doDist) { l = dist[0].process (l); r = dist[1].process (r); }
            else
            {
                // särö pois: sama viive kuin särössä (8x-ylinäytteistys, 38 näytettä), jotta ilmoitettu viive pitää
                distDl[0][(size_t) distDw] = l; distDl[1][(size_t) distDw] = r;
                const int rd = (distDw - kfx::Dist::latency()) & 63;
                l = distDl[0][(size_t) rd]; r = distDl[1][(size_t) rd];
            }
            distDw = (distDw + 1) & 63;
            { double sl = l, sr = r; sat.process (sl, sr); l = (float) sl; r = (float) sr; }   // vakioviive myös pois päältä
            chorus.process (l, r);
            if (doPh)
            {
                l = (float) phaser[0].process (l, ppq);
                r = (float) phaser[1].process (r, ppq + phOff);
            }
            if (doExc) exciter.process (l, r);
            if (doDl) delay.process (l, r);
            if (doRv)
            {
                const float dl = l, dr = r;
                switch (p.rvType)
                {
                    case 1: levy.process (l, r); break;
                    case 2: huone.process (l, r); break;
                    case 3: jousi.process (l, r); break;
                    case 4: aukko.process (l, r); break;
                    case 5: meri.process (l, r); break;
                    default: sali.process (l, r); break;
                }
                if (p.rvWidth < 0.999f)
                {
                    // kaiun leveys: märkä osa kohti monoa (kuiva ennallaan)
                    const float wl = l - dl, wr = r - dr, m = 0.5f * (wl + wr), sd = 0.5f * (wl - wr) * p.rvWidth;
                    l = dl + m + sd; r = dr + m - sd;
                }
            }
            ppq += dPpq;
            L[i] = (float) (l * vol);
            R[i] = (float) (r * vol);
        }
    }

    // Read on the audio thread only. Pack each point into one lock-free word.
    std::array<uint32_t,2> indicators (bool second) const
    {
        std::array<uint32_t,2> points {};
        if (second && !p.layerOn) return points;
        if (auto* voice = (second ? b : a).latest())
        {
            const auto& patch = second ? layerB : p;
            for (int i=0; i<2; ++i)
            {
                const auto& env = voice->envelope (i);
                const auto pos = env.position (i ? patch.env2 : patch.env1);
                if (pos >= 0)
                    points[(size_t)i] = ((1u + (uint32_t)(pos * 10000)) << 16) | (uint32_t)(env.v * 65535);
            }
        }
        return points;
    }
    int activeVoices() const { return a.activeVoices() + b.activeVoices(); }

private:
    double fs = 48000.0, bpm = 120.0, ppq = 0.0, bendNorm = 0.0, mw = 0.0;
    bool playing = false;
    Params p, layerB;
    VoiceBank a, b;
    double blend = 0, blendRate = 1;
    std::vector<float> leftB, rightB;

    // arpeggiaattori: pidetyt koskettimet soittojärjestyksessä (LATCH: jäävät, kunnes uusi otteen aloitus)
    std::array<int, 32> arpKey {}; std::array<float, 32> arpVel {};
    int arpN = 0, arpDown = 0, arpIdx = 0, arpCur = -1;
    double arpClock = 0.0, arpNext = 0.0, arpOffAt = 0.0;
    Rng arpRng;
    void arpKeyDown (int note, float vel)
    {
        if (p.arpLatch && arpDown == 0) arpN = 0;   // uusi ote korvaa lukitun
        ++arpDown;
        for (int i = 0; i < arpN; ++i) if (arpKey[(size_t) i] == note) { arpVel[(size_t) i] = vel; return; }
        if (arpN == (int) arpKey.size()) return;
        const bool start = arpN == 0;
        arpKey[(size_t) arpN] = note; arpVel[(size_t) arpN] = vel; ++arpN;
        if (start)
        {
            // pysähdyksissä heti, isännän soittaessa seuraavaan tahdin askeleeseen
            const double sb = arpBeats (p.arpRate);
            arpIdx = 0;
            arpNext = playing ? std::ceil (arpClock / sb - 1e-6) * sb : arpClock;
        }
    }
    void arpKeyUp (int note)
    {
        arpDown = std::max (0, arpDown - 1);
        if (p.arpLatch) return;
        for (int i = 0; i < arpN; ++i)
            if (arpKey[(size_t) i] == note)
            {
                for (int j = i; j < arpN - 1; ++j) { arpKey[(size_t) j] = arpKey[(size_t) j + 1]; arpVel[(size_t) j] = arpVel[(size_t) j + 1]; }
                --arpN; break;
            }
        if (arpN == 0) arpStop();
    }
    void arpStop() { if (arpCur >= 0) stopNote (arpCur); arpCur = -1; }
    void arpStep()
    {
        const double sb = arpBeats (p.arpRate);
        arpNext += sb;
        if (arpNext <= arpClock) arpNext = arpClock + sb;
        if (arpCur >= 0) { stopNote (arpCur); arpCur = -1; }
        if (arpN == 0) return;
        // sävelet: koskettimet (järjestettyinä tai soittojärjestyksessä) x oktaavit
        int base[32]; float bv[32];
        for (int i = 0; i < arpN; ++i) { base[i] = arpKey[(size_t) i]; bv[i] = arpVel[(size_t) i]; }
        if (p.arpMode != amPlayed)
            for (int i = 1; i < arpN; ++i)
                for (int j = i; j > 0 && base[j] < base[j - 1]; --j) { std::swap (base[j], base[j - 1]); std::swap (bv[j], bv[j - 1]); }
        const int oct = std::clamp (p.arpOct, 1, 4), len = arpN * oct;
        int k = 0;
        switch (p.arpMode)
        {
            case amDown: k = len - 1 - arpIdx % len; break;
            case amUpDown: { const int per = std::max (1, 2 * len - 2); const int q = arpIdx % per; k = len == 1 ? 0 : (q < len ? q : per - q); break; }
            case amRandom: k = (int) (arpRng.uni() * len) % len; break;
            default: k = arpIdx % len; break;
        }
        ++arpIdx;
        const int note = base[k % arpN] + 12 * (k / arpN);
        if (note < 0 || note > 127) return;
        playNote (note, bv[k % arpN]);
        arpCur = note;
        const double g = std::clamp ((double) p.arpGate, 0.05, 1.0);
        arpOffAt = g >= 0.995 ? arpNext - 1e-6 : arpNext - sb + g * sb;
    }

    Herate exciter;
    kfx::Dist dist[2];
    std::array<float, 64> distDl[2] {}; int distDw = 0;   // särön ohituksen viive
    static_assert (kfx::Dist::latency() < 64, "distDl liian lyhyt");
    kfx::Saturaatio sat;
    kfx::JunoChorus chorus;
    kfx::Phaser phaser[2];
    kfx::Perusviive delay;
    kfx::Sali sali;
    kfx::Levy levy;
    kfx::Huone huone;
    kfx::Jousi jousi;
    kfx::MustaAukko aukko;
    kfx::Meri meri;

    void applyFx()
    {
        for (auto& d : dist) d.set (p.dist, p.distTone, p.distMix, p.distType, 800.0, 0.0);
        {
            kfx::Saturaatio::Params sp;
            sp.model = std::max (0, p.satModel - 1); sp.drive = p.satModel > 0 ? p.satDrive : 0.0; sp.character = p.satChar;
            sat.set (sp);
        }
        chorus.setMode (p.chorus);
        exciter.set (p.excAmt, p.excHz);
        for (auto& ph : phaser) ph.set (p.phAmt, p.phRate, p.phFb);
        delay.set (std::min (5.9, kfx::beatsToSeconds (bpm, delayBeats (p.dlTime))), 1.0, p.dlFb, p.dlMix);
        delay.setMode (p.dlMode);
        delay.setFilters (120.0, dampHz (p.dlDamp));
        const double t = p.rvTime;
        sali.set (0.35 + 0.6 * t, 0.5 + 11.5 * t * t, 0.55, 0.8, 0.35, 1.0, 0.35, p.rvMix);
        levy.set (0.3 + 0.6 * t, 0.3 + 0.68 * t, 0.35, 0.9, 0.75, 0.35, p.rvMix);
        huone.set (0.2 + 0.8 * t, 0.15 + 2.3 * t, 0.35, 0.6, 0.4, 0.8, p.rvMix);
        jousi.set (0.5, 0.6 + 4.0 * t, 0.5, 0.5, 0.2, 0.2, 3, p.rvMix);
        aukko.set (0.5 + 0.5 * t, 0.35 + 0.6 * t, 0.4, 0.3, 0.45, 0.4 + 0.4 * t, 0.0, p.rvMix);
        meri.set (0.4 + 0.6 * t, 0.3 + 0.7 * t, 0.5, 20.0, p.rvMix);
    }

};
} // namespace jp

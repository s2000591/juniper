// Juniperin moottoritesti ilman JUCEa:
//   g++ -O2 -std=c++17 -I Source -I lib/kirjasto/include tests/engine_test.cpp -o build/engine_test
//   build/engine_test [kansio]
// Tarkistaa NaN:t ja tasot, mittaa suodintyyppien tasoerot ja CPU:n, renderöi presetit WAVeiksi.
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include "ParamDefs.h"
#include "Presets.h"

using namespace jp;

static const double SR = 48000.0;

struct Ev { double t; int note; bool on; float vel; };

static void writeWav (const std::string& path, const std::vector<float>& L, const std::vector<float>& R)
{
    FILE* f = std::fopen (path.c_str(), "wb");
    if (! f) return;
    const uint32_t n = (uint32_t) L.size(), data = n * 4, rate = (uint32_t) SR, byteRate = rate * 4;
    auto w32 = [&] (uint32_t x) { std::fwrite (&x, 4, 1, f); };
    auto w16 = [&] (uint16_t x) { std::fwrite (&x, 2, 1, f); };
    std::fwrite ("RIFF", 1, 4, f); w32 (36 + data); std::fwrite ("WAVEfmt ", 1, 8, f);
    w32 (16); w16 (1); w16 (2); w32 (rate); w32 (byteRate); w16 (4); w16 (16);
    std::fwrite ("data", 1, 4, f); w32 (data);
    for (uint32_t i = 0; i < n; ++i)
    {
        int16_t s[2] = { (int16_t) std::lround (std::clamp (L[i], -1.0f, 1.0f) * 32767.0f),
                         (int16_t) std::lround (std::clamp (R[i], -1.0f, 1.0f) * 32767.0f) };
        std::fwrite (s, 2, 2, f);
    }
    std::fclose (f);
}

struct Result { std::vector<float> L, R; double peak = 0, rms = 0; bool bad = false; double cpu = 0; };

static Result render (const Params& p, std::vector<Ev> ev, double seconds, std::function<void (Engine&, double)> perBlock = nullptr)
{
    static Engine e; // iso: ei pinoon
    e.setParams (p);
    e.prepare (SR);
    e.setTransport (128.0, 0.0, true);
    Result r;
    const int total = (int) (seconds * SR), B = 256;
    r.L.assign ((size_t) total, 0.0f); r.R.assign ((size_t) total, 0.0f);
    std::stable_sort (ev.begin(), ev.end(), [] (const Ev& a, const Ev& b) { return a.t < b.t; });
    size_t k = 0;
    const auto t0 = std::chrono::steady_clock::now();
    for (int pos = 0; pos < total; )
    {
        const int blockEnd = std::min (total, pos + B);
        if (perBlock) perBlock (e, pos / SR);
        while (pos < blockEnd)
        {
            int next = blockEnd;
            if (k < ev.size()) next = std::min (next, std::max (pos, (int) std::lround (ev[k].t * SR)));
            if (next > pos) { e.render (r.L.data() + pos, r.R.data() + pos, next - pos); pos = next; }
            while (k < ev.size() && (int) std::lround (ev[k].t * SR) <= pos)
            {
                if (ev[k].on) e.noteOn (ev[k].note, ev[k].vel); else e.noteOff (ev[k].note);
                ++k;
            }
        }
    }
    r.cpu = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count() / seconds;
    double s = 0;
    for (int i = 0; i < total; ++i)
    {
        const double a = std::max (std::abs (r.L[(size_t) i]), std::abs (r.R[(size_t) i]));
        if (! std::isfinite (a)) { r.bad = true; continue; }
        r.peak = std::max (r.peak, a);
        s += 0.5 * (r.L[(size_t) i] * r.L[(size_t) i] + r.R[(size_t) i] * r.R[(size_t) i]);
    }
    r.rms = std::sqrt (s / total);
    return r;
}

static double db (double x) { return 20.0 * std::log10 (std::max (1e-9, x)); }

// testikuviot
static std::vector<Ev> chordSeq()
{
    std::vector<Ev> ev;
    const int ch[4][4] = { { 48, 55, 60, 64 }, { 45, 52, 57, 60 }, { 41, 48, 53, 57 }, { 43, 50, 55, 59 } };
    for (int c = 0; c < 4; ++c)
        for (int n : ch[c]) { ev.push_back ({ c * 1.5, n, true, 0.8f }); ev.push_back ({ c * 1.5 + 1.3, n, false, 0 }); }
    return ev;
}
static std::vector<Ev> melody (int base = 60)
{
    const int m[16] = { 0, 3, 7, 10, 12, 10, 7, 3, 0, 5, 8, 12, 15, 12, 8, 5 };
    std::vector<Ev> ev;
    const double step = 60.0 / 128.0 / 2.0;
    for (int i = 0; i < 16; ++i) { ev.push_back ({ i * step, base + m[i], true, i % 4 == 0 ? 1.0f : 0.7f }); ev.push_back ({ i * step + step * 0.9, base + m[i], false, 0 }); }
    return ev;
}
static std::vector<Ev> bassline()
{
    const int m[16] = { 36, 36, 48, 36, 39, 36, 46, 36, 34, 34, 46, 34, 41, 39, 36, 31 };
    std::vector<Ev> ev;
    const double step = 60.0 / 128.0 / 4.0;
    for (int r = 0; r < 2; ++r)
        for (int i = 0; i < 16; ++i) { const double t = (r * 16 + i) * step; ev.push_back ({ t, m[i], true, 0.8f }); ev.push_back ({ t + step * 0.6, m[i], false, 0 }); }
    return ev;
}

int main (int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : "build/out";
    int fails = 0;

    // 1) suodintyyppien tasot (saha, C3, cutoff 1,2 kHz, reso 0,3) suhteessa IR3109:ään
    {
        std::printf ("Suodintasot (dB suhteessa IR3109:aan, sahan C3, cutoff 1200, reso 0.3, gain()-kertoimet mukana):\n");
        double ref = 0;
        for (int t = 0; t < fCount; ++t)
        {
            Params p = defaultParams();
            p.filterType = t; p.cutoff = 1200; p.reso = 0.3f; p.keyTrack = 0; p.analog = 0;
            auto r = render (p, { { 0.0, 48, true, 1.0f }, { 1.5, 48, false, 0 } }, 1.6);
            if (t == 0) ref = r.rms;
            std::printf ("  %-18s %+6.1f dB  huippu %.2f%s\n", filterNames()[(size_t) t], db (r.rms / ref), r.peak, r.bad ? "  NaN!" : "");
            if (r.bad) ++fails;
        }
    }

    // 2) presetit
    std::printf ("\nPresetit (%d):\n", (int) presets().size());
    int idx = 0;
    for (auto& pr : presets())
    {
        Params p = defaultParams();
        for (auto& [id, val] : pr.values)
        {
            auto* d = findDef (id);
            if (! d) { std::printf ("  TUNTEMATON PARAMETRI %s presetissä %s\n", id, pr.name); ++fails; continue; }
            if (val < d->lo - 1e-4f || val > d->hi + 1e-4f) { std::printf ("  ALUEEN ULKOPUOLELLA %s=%g presetissä %s\n", id, val, pr.name); ++fails; }
            d->set (p, val);
        }
        std::vector<Ev> ev;
        double len = 6.5;
        switch (pr.demo)
        {
            case dChords: ev = chordSeq(); len = 7.5; break;
            case dMelody: ev = melody (pr.demoNote); len = 5.0; break;
            case dBass: ev = bassline(); len = 4.5; break;
            case dHoover:
                ev = { { 0.0, 48, true, 1.0f }, { 1.4, 48, false, 0 }, { 1.5, 51, true, 1.0f }, { 2.4, 51, false, 0 },
                       { 2.5, 46, true, 1.0f }, { 3.6, 46, false, 0 }, { 3.75, 48, true, 1.0f }, { 5.5, 48, false, 0 } };
                len = 6.5;
                break;
            default: ev = { { 0.0, pr.demoNote, true, 0.9f }, { 3.0, pr.demoNote, false, 0 } }; len = 5.0; break;
        }
        auto r = render (p, ev, len);
        const bool loud = r.peak > 1.6, quiet = r.rms < 0.01;
        std::printf ("  %2d %-24s rms %6.1f dB  huippu %5.2f  cpu %4.1f %%%s%s%s\n", idx, pr.name, db (r.rms), r.peak, 100.0 * r.cpu,
                     r.bad ? "  NaN!" : "", loud ? "  LIIAN KOVA" : "", quiet ? "  LIIAN HILJAINEN" : "");
        if (r.bad || quiet) ++fails;
        char fn[256];
        std::snprintf (fn, sizeof fn, "%s/p%02d.wav", dir.c_str(), idx);
        writeWav (fn, r.L, r.R);
        ++idx;
    }

    // 3) raskas tapaus: 16 ääntä × unison 7, Moog, kaikki efektit
    {
        Params p = defaultParams();
        p.voices = 16; p.unison = 7; p.spread = 1; p.filterType = fMoog; p.reso = 0.5f; p.chorus = 1;
        p.phAmt = 0.5f; p.dlMix = 0.3f; p.rvMix = 0.3f; p.distMix = 0.5f; p.osc[1].saw = 1; p.lvl2 = 1; p.sync = true;
        std::vector<Ev> ev;
        for (int n = 0; n < 16; ++n) ev.push_back ({ 0.0, 40 + n * 3, true, 0.8f });
        auto r = render (p, ev, 3.0);
        std::printf ("\nRaskas (16 ääntä × 7 unisonia × 2 osc, stereosuotimet, kaikki efektit): cpu %.1f %% yhdestä ytimestä, huippu %.2f%s\n",
                     100.0 * r.cpu, r.peak, r.bad ? " NaN!" : "");
        if (r.bad) ++fails;
    }
    // 4) äänten varastaminen: 40 nuottia peräkkäin 4 äänellä, ei NaN:eja eikä jumiin jääviä ääniä
    {
        Params p = defaultParams();
        p.voices = 4; p.env2.r = 2.0f;
        std::vector<Ev> ev;
        for (int i = 0; i < 40; ++i) { ev.push_back ({ i * 0.05, 40 + (i * 7) % 36, true, 0.8f }); ev.push_back ({ i * 0.05 + 0.3, 40 + (i * 7) % 36, false, 0 }); }
        auto r = render (p, ev, 8.0);
        double tail = 0;
        for (size_t i = r.L.size() - 4800; i < r.L.size(); ++i) tail = std::max (tail, (double) std::abs (r.L[i]));
        std::printf ("Varastaminen: huippu %.2f, loppu %.5f%s\n", r.peak, tail, (r.bad || tail > 1e-3) ? "  VIRHE" : "");
        if (r.bad || tail > 1e-3) ++fails;
    }
    // 5) sync-pyyhkäisy: ei NaN:eja
    {
        Params p = defaultParams();
        p.sync = true; p.lvl1 = 0; p.lvl2 = 1; p.penvAmt = 36; p.penvDest = 1; p.penvTime = 2.0f;
        auto r = render (p, { { 0.0, 48, true, 1.0f }, { 2.0, 48, false, 0 } }, 2.5);
        writeWav (dir + "/sync_sweep.wav", r.L, r.R);
        std::printf ("Sync-pyyhkäisy: huippu %.2f%s\n", r.peak, r.bad ? " NaN!" : "");
        if (r.bad) ++fails;
    }
    // 6) chord memory: yksi kosketin = sama kuin soinnun käsin soittaminen, ja vapautus vapauttaa kaikki
    {
        Params p = defaultParams();
        p.analog = 0; p.env2.r = 0.2f;
        p.chord = 4; // Duuri
        auto a = render (p, { { 0.0, 60, true, 0.8f }, { 1.0, 60, false, 0 } }, 2.5);
        p.chord = 0;
        auto b = render (p, { { 0.0, 60, true, 0.8f }, { 0.0, 64, true, 0.8f }, { 0.0, 67, true, 0.8f },
                              { 1.0, 60, false, 0 }, { 1.0, 64, false, 0 }, { 1.0, 67, false, 0 } }, 2.5);
        double tail = 0;
        for (size_t i = a.L.size() - 4800; i < a.L.size(); ++i) tail = std::max (tail, (double) std::abs (a.L[i]));
        const double diff = std::abs (db (a.rms / b.rms));
        const bool bad = a.bad || diff > 1.0 || tail > 1e-3;
        std::printf ("Chord memory: ero käsin soitettuun %.2f dB, loppu %.5f%s\n", diff, tail, bad ? "  VIRHE" : "");
        if (bad) ++fails;
    }
    // 7) kaikutyypit: äärellisiä, hännät soivat, leveys 0 = mono
    {
        for (int t = 0; t < 6; ++t)
        {
            Params p = defaultParams();
            p.rvType = t; p.rvMix = 0.6f; p.rvTime = 0.8f; p.env2.r = 0.05f;
            auto r = render (p, { { 0.0, 60, true, 0.9f }, { 0.3, 60, false, 0 } }, 3.0);
            double tail = 0;
            for (size_t i = (size_t) (1.0 * SR); i < (size_t) (1.5 * SR); ++i) tail = std::max (tail, (double) std::abs (r.L[i]));
            p.rvWidth = 0;
            auto m = render (p, { { 0.0, 60, true, 0.9f }, { 0.3, 60, false, 0 } }, 3.0);
            double side = 0;
            for (size_t i = (size_t) (1.0 * SR); i < m.L.size(); ++i) side = std::max (side, (double) std::abs (m.L[i] - m.R[i]));
            const bool bad = r.bad || m.bad || tail < 1e-3 || r.peak > 2.0;
            std::printf ("Kaiku %-12s häntä %6.1f dB  huippu %.2f  mono-ero %.5f%s\n", rvTypeNames()[(size_t) t], db (tail), r.peak, side, bad ? "  VIRHE" : "");
            if (bad) ++fails;
        }
    }
    {   // alkuvaihe: REUNA/NOLLA = nuotit alkavat samasta kohdasta, VAP = DCO jatkaa siitä mihin edellinen nuotti jäi.
        // Sama ääni (mono) soittaa kolme nuottia; verrataan 2. ja 3. alkua (molempia edeltää nuotti, joten globaalin
        // ketjun tila on samankaltainen; pieni jäännösero tulee efektien ja DC-eston hännästä).
        auto d23 = [&] (int mode, int uni)
        {
            Params p; p.oscStart = mode; p.voiceMode = vmMono; p.analog = 0.0f; p.sub = 0.5f; p.unison = uni;
            auto r = render (p, { { 0.1, 36, true, 0.9f }, { 0.2137, 36, false, 0 }, { 1.5, 36, true, 0.9f }, { 1.6411, 36, false, 0 },
                                  { 2.9, 36, true, 0.9f }, { 3.0, 36, false, 0 } }, 3.0);
            const size_t a = (size_t) std::lround (1.5 * SR), b = (size_t) std::lround (2.9 * SR);
            double d = 0, e = 0;
            for (size_t i = 0; i < 2000; ++i) { d += std::abs (r.L[a + i] - r.L[b + i]); e += std::abs (r.L[a + i]); }
            return d / std::max (1e-9, e);
        };
        for (int uni : { 1, 3 })
        {
            const double fr = d23 (osFree, uni), ed = d23 (osEdge, uni), ze = d23 (osZero, uni);
            const bool bad = ! (fr > 0.5 && ed < 0.2 && ze < 0.2);
            std::printf ("Alkuvaihe unison %d: ero nuottien välillä vapaa %.3f  reuna %.3f  nolla %.3f%s\n", uni, fr, ed, ze, bad ? "  VIRHE" : "");
            if (bad) ++fails;
        }
    }
    {   // saturaatio: jokainen malli muuttaa ääntä; SAT ei nosta tasoa (kova sointu puristuu, joten taso voi laskea)
        auto one = [&] (int model)
        {
            Params p; p.satModel = model; p.satDrive = 0.6f; p.analog = 0.0f; p.oscStart = osEdge;   // toistettava vaihe
            return render (p, { { 0.05, 48, true, 0.9f }, { 0.05, 55, true, 0.9f }, { 0.5, 48, false, 0 }, { 0.5, 55, false, 0 } }, 0.7);
        };
        const auto d = one (0);
        auto rms = [] (const std::vector<float>& x) { double s = 0; for (auto v : x) s += (double) v * v; return std::sqrt (s / std::max<size_t> (1, x.size())); };
        for (int m = 1; m <= 4; ++m)
        {
            const auto w = one (m);
            double diff = 0; for (size_t i = 0; i < d.L.size(); ++i) diff += std::abs (d.L[i] - w.L[i]);
            diff /= d.L.size() * std::max (1e-9, rms (d.L));
            const double db = 20 * std::log10 (rms (w.L) / rms (d.L));
            const bool bad = ! (std::abs (db) < 9.0 && diff > (m == 4 ? 0.01 : 0.05) && diff < 1.5);   // kova sointu: puristavat mallit hiljentävät
            std::printf ("Saturaatio %d: taso %+.1f dB, ero %.2f%s\n", m, db, diff, bad ? "  VIRHE" : "");
            if (bad) ++fails;
        }
    }
    {   // exciter: lisää diskanttia (derivaatan energia), 0 = täsmälleen ennallaan
        auto one = [&] (float amt)
        {
            Params p; p.excAmt = amt; p.analog = 0.0f; p.oscStart = osEdge; p.cutoff = 6000;
            return render (p, { { 0.05, 48, true, 0.9f }, { 0.5, 48, false, 0 } }, 0.6);
        };
        // diskantin osuus: kaksinkertainen yksinapainen ylipäästö 5 kHz / kokonaisenergia
        auto bright = [] (const std::vector<float>& x)
        {
            const double a = 1.0 - std::exp (-2.0 * 3.14159265 * 5000.0 / SR);
            double z1 = 0, z2 = 0, h = 0, e = 0;
            for (float v : x) { z1 += a * (v - z1); const double h1 = v - z1; z2 += a * (h1 - z2); const double h2 = h1 - z2; h += h2 * h2; e += (double) v * v; }
            return 10 * std::log10 (h / std::max (1e-20, e));
        };
        const auto a = one (0.0f), b = one (0.6f);
        const bool bad = b.bad || ! (bright (b.L) > bright (a.L) + 2.0) || b.peak > 1.5;
        std::printf ("Exciter 60 %%: diskantti (yli 5 kHz) %+.1f dB, huippu %.2f%s\n", bright (b.L) - bright (a.L), b.peak, bad ? "  VIRHE" : "");
        if (bad) ++fails;
    }
    {   // arpeggiaattori: 1/16 tempossa 128 (117 ms), ylös 2 oktaavia kolmella koskettimella; latch
        auto onsets = [] (const std::vector<float>& x)
        {
            std::vector<double> t; double env = 0; bool up = false;
            for (size_t i = 0; i < x.size(); ++i)
            {
                env = std::max ((double) std::abs (x[i]), env * 0.9995);
                (void) up;
            }
            // nollanylitysten taajuus 10 ms:n ikkunoissa: uusi sävel = selvä hyppy
            std::vector<double> f;
            const int w = (int) (0.01 * SR);
            for (size_t a = 0; a + (size_t) w < x.size(); a += (size_t) w)
            {
                int z = 0; for (size_t i = a + 1; i < a + (size_t) w; ++i) if (x[i - 1] < 0 && x[i] >= 0) ++z;
                f.push_back (z / 0.01);
            }
            return f;
        };
        Params p; p.arpOn = true; p.arpRate = 3; p.arpOct = 2; p.arpGate = 0.5f; p.analog = 0.0f; p.cutoff = 3000; p.osc[0].saw = 1;
        p.env2.a = 0.001f; p.env2.r = 0.01f; p.voiceMode = vmPoly;
        auto r = render (p, { { 0.0, 48, true, 0.9f }, { 0.0, 52, true, 0.9f }, { 0.0, 55, true, 0.9f },
                              { 1.0, 48, false, 0 }, { 1.0, 52, false, 0 }, { 1.0, 55, false, 0 } }, 1.4);
        const double step = 60.0 / 128.0 / 4.0;
        // askel k alkaa k*step (isäntä soittaa, ppq 0 -> ensimmäinen heti); mitataan taso askeleen alussa ja gaten jälkeen
        auto lev = [&] (double a, double b) { double m = 0; for (size_t i = (size_t) (a * SR); i < (size_t) (b * SR) && i < r.L.size(); ++i) m = std::max (m, (double) std::abs (r.L[i])); return m; };
        int sounding = 0, gaps = 0;
        for (int k = 0; k < 8; ++k)
        {
            if (lev (k * step + 0.01, k * step + 0.04) > 0.02) ++sounding;
            if (lev (k * step + 0.075, k * step + 0.11) < 0.01) ++gaps;
        }
        const double after = lev (1.2, 1.4);
        // sävelet: nollanylityksistä (sahan perustaajuus): 1. askel C3 (130.8 Hz), 4. askel C4 (261.6 Hz)
        auto zc = [&] (double a) { int z = 0; for (size_t i = (size_t) (a * SR) + 1; i < (size_t) ((a + 0.04) * SR); ++i) if (r.L[i - 1] < 0 && r.L[i] >= 0) ++z; return z / 0.04; };
        const double f1 = zc (0.01), f4 = zc (3 * step + 0.01);
        const bool bad = r.bad || sounding < 8 || gaps < 7 || after > 0.01 || ! (f4 > 1.6 * f1);
        std::printf ("Arp: soivat askeleet %d/8, gate-tauot %d/8, vapautuksen jälkeen %.4f, 1. / 4. askel %.0f / %.0f Hz%s\n",
                     sounding, gaps, after, f1, f4, bad ? "  VIRHE" : "");
        if (bad) ++fails;
        (void) onsets;
        p.arpLatch = true;
        auto l = render (p, { { 0.0, 48, true, 0.9f }, { 0.3, 48, false, 0 } }, 1.0);
        double late = 0; for (size_t i = (size_t) (0.6 * SR); i < l.L.size(); ++i) late = std::max (late, (double) std::abs (l.L[i]));
        const bool bad2 = late < 0.02;
        std::printf ("Arp LATCH: soi vapautuksen jälkeen %.3f%s\n", late, bad2 ? "  VIRHE" : "");
        if (bad2) ++fails;
    }
    std::printf ("\n%s (%d virhettä)\n", fails ? "VIRHEITÄ" : "OK", fails);
    return fails ? 1 : 0;
}

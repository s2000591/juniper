// Juniperin moottoritesti ilman JUCEa:
//   g++ -O2 -std=c++17 -I Source -I lib/kirjasto/include tests/engine_test.cpp -o build/engine_test
//   build/engine_test [kansio]
// Tarkistaa NaN:t ja tasot, mittaa suodintyyppien tasoerot ja CPU:n, renderöi presetit WAVeiksi.
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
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

static Params secondTone (const Preset& pr)
{
    Params p = defaultParams();
    for (auto& kv : pr.second)
        if (perLayer (kv.first))
            if (auto* d = findDef (kv.first)) d->set (p, kv.second);
    return p;
}

static Result render (const Params& p, std::vector<Ev> ev, double seconds, std::function<void (Engine&, double)> perBlock = nullptr, const Params* second = nullptr, bool fresh = false)
{
    // Vertailuissa identtiset vapaat alkuvaiheet ja äänipaikat.
    static std::unique_ptr<Engine> instance;
    if (fresh || ! instance) instance = std::make_unique<Engine>();
    Engine& e = *instance;
    e.setLayers (p, second ? *second : p);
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
    if (argc > 3 && std::string (argv[1]) == "--render")   // presetin viritys: engine_test --render "nimi" ulos.wav [pad|pluck|bell]
    {
        for (auto& pr : presets())
            if (std::string (pr.name) == argv[2])
            {
                Params p = defaultParams();
                for (auto& kv : pr.values) if (auto* d = findDef (kv.first)) d->set (p, kv.second); else std::printf ("tuntematon %s\n", kv.first);
                const std::string pat = argc > 4 ? argv[4] : "pad";
                std::vector<Ev> ev; double secs = 6.0;
                if (pat == "aj-a" || pat == "aj-b")
                {
                    p.osc[0].alpha = pat == "aj-b";
                    if (pr.demo == dChords)
                    {
                        secs = 4.6;
                        for (int n : { 48, 55, 59, 64 })
                        {
                            ev.push_back ({ 0, n, true, 0.8f });
                            ev.push_back ({ 3.5, n, false, 0 });
                        }
                    }
                    else if (pr.demo == dHoover)
                    {
                        secs = 3.4;
                        ev = { { 0, 50, true, 0.8f }, { 1.4, 57, true, 0.8f }, { 1.5, 50, false, 0 }, { 2.7, 57, false, 0 } };
                    }
                    else
                    {
                        secs = 3.0;
                        ev = { { 0, 48, true, 0.8f }, { 2.7, 48, false, 0 } };
                    }
                }
                else if (pat == "pad") { for (int n : { 43, 55, 59, 62, 67, 71 }) { ev.push_back ({ 0.0, n, true, 0.8f }); ev.push_back ({ 4.5, n, false, 0 }); } }
                else if (pat == "bell") { for (int n : { 46, 50, 53 }) { ev.push_back ({ 0.0, n, true, 0.8f }); ev.push_back ({ 4.0, n, false, 0 }); } }
                else if (pat == "morph")   // modpyörä 0 -> 1 -> 0 kahdeksassa sekunnissa (MORPH kohti presetin B:tä)
                {
                    for (int n : { 48, 55, 60, 64, 67 }) { ev.push_back ({ 0.0, n, true, 0.8f }); ev.push_back ({ 7.5, n, false, 0 }); }
                    secs = 9.0;
                }
                else if (pat == "morphmel")
                {
                    const int m[8] = { 69, 72, 76, 81, 84, 81, 76, 72 }; secs = 9.0;
                    for (int i = 0; i < 44; ++i) { ev.push_back ({ i * 0.176, m[i % 8], true, 0.8f }); ev.push_back ({ i * 0.176 + 0.12, m[i % 8], false, 0 }); }
                }
                else { const int m[8] = { 57, 60, 64, 69, 72, 69, 64, 60 }; secs = 4.0; for (int i = 0; i < 20; ++i) { ev.push_back ({ i * 0.176, m[i % 8], true, 0.8f }); ev.push_back ({ i * 0.176 + 0.12, m[i % 8], false, 0 }); } }
                std::function<void (Engine&, double)> pb = nullptr;
                if (! pr.morphB.empty())
                {
                    Params b = p; std::vector<float> va, vb;
                    const auto& D = defs();
                    // presetin arvot (A) ja B: oletukset + presetin arvot + B:n poikkeamat
                    std::map<std::string, float> A; for (auto& d : D) A[d.id] = d.def; for (auto& kv : pr.values) A[kv.first] = kv.second;
                    std::map<std::string, float> B = A; for (auto& kv : pr.morphB) B[kv.first] = kv.second;
                    pb = [A, B, secs] (Engine& e, double t)
                    {
                        const double w = std::clamp (t < secs * 0.45 ? t / (secs * 0.45) : (secs - t) / (secs * 0.45), 0.0, 1.0);   // pyörä ylös ja alas
                        Params q = defaultParams();
                        for (auto& d : defs()) d.set (q, morphable (d) ? morphValue (d, A.at (d.id), B.at (d.id), w) : A.at (d.id));
                        e.setParams (q);
                    };
                    (void) b;
                }
                const auto second = secondTone (pr);
                if (argc > 5 && std::string (argv[5]) == "A") p.balance = 0;
                if (argc > 5 && std::string (argv[5]) == "B") p.balance = 1;
                auto r = render (p, ev, secs, pb, &second);
                writeWav (argv[3], r.L, r.R);
                std::printf ("%s: huippu %.2f rms %.1f dB%s\n", pr.name, r.peak, db (r.rms), r.bad ? " NaN!" : "");
                return 0;
            }
        std::printf ("presettiä ei löydy\n"); return 1;
    }
    const std::string dir = argc > 1 ? argv[1] : "build/out";
    int fails = 0;

    // A ja B ovat itsenäisiä, miksaus on lineaarinen ennen yhteisiä efektejä.
    {
        auto a = defaultParams(), b = defaultParams();
        a.analog = b.analog = 0;
        b.osc[0].oct = 1; b.env2.a = 0.14f;
        const std::vector<Ev> notes { { 0, 60, true, 0.7f }, { 0.32, 60, false, 0 } };
        auto solo = render (a, notes, 0.6, nullptr, nullptr, true);
        a.layerOn = true;
        a.balance = 0; auto left = render (a, notes, 0.6, nullptr, &b, true);
        a.balance = 1; auto right = render (a, notes, 0.6, nullptr, &b, true);
        a.balance = 0.5f; auto mix = render (a, notes, 0.6, nullptr, &b, true);
        double error = 0;
        for (size_t i = 0; i < mix.L.size(); ++i)
            error = std::max (error, std::abs (mix.L[i] - 0.5 * (left.L[i] + right.L[i])));
        std::printf ("Duo A %.5f B %.5f summa %.5f virhe %.9f\n", left.rms, right.rms, mix.rms, error);
        if (left.L != solo.L || right.L == left.L || right.rms < 0.001 || error > 0.0001 || mix.bad) ++fails;
    }
    // Tupla puolijaksolla kumoaa perustaajuuden, Alpha säilyttää sen.
    for (double width : { 0.5, 0.25, 0.0625 })
    {
        Shape sh;
        sh.a = 0; sh.c = 1; sh.pw = width;
        constexpr int count = 16384;
        for (bool alpha : { false, true })
        {
            sh.alpha = alpha;
            double dc = 0, re = 0, im = 0;
            for (int i = 0; i < count; ++i)
            {
                const double phase = (i + 0.5) / count;
                const double x = sh.at (phase);
                dc += x;
                re += x * std::cos (2 * kPi * phase);
                im += x * std::sin (2 * kPi * phase);
            }
            const double fundamental = 2 * std::hypot (re, im) / count;
            if (std::abs (dc / count) > 1e-8 || (alpha && fundamental < 0.01)
                || (! alpha && width == 0.5 && fundamental > 1e-8)) ++fails;
        }
    }
    // Liikkuvan avausreunan hyppy kulkee molempiin suuntiin.
    {
        Shape sh;
        sh.a = 0; sh.c = 1; sh.alpha = true;
        for (bool forward : { false, true })
        {
            sh.pw = forward ? 0.42 : 0.38;
            double before = 0, after = 0;
            sh.edges (0.299, 0.301, 0.002, 0, before, after, forward ? 0.38 : 0.42);
            if (std::abs (before - (forward ? 0.06 : -0.06)) > 1e-8 || std::abs (before + after) > 1e-8) ++fails;
        }
    }

    // Loiste toimii itsenäisesti myös yhdellä äänellä. Leveys nollassa summa pysyy keskellä.
    {
        Params p = defaultParams();
        p.lvl1 = p.lvl2 = p.analog = 0;
        p.unison = 1;
        p.shine = 0.6f;
        const std::vector<Ev> notes { { 0, 60, true, 0.8f } };
        p.spread = 0;
        auto mono = render (p, notes, 0.3);
        p.spread = 0.75f;
        auto wide = render (p, notes, 0.3);
        p.shine = 0;
        auto muted = render (p, notes, 0.3);
        if (mono.bad || wide.bad || muted.bad || mono.rms < 0.001 || mono.L != mono.R
            || wide.L == wide.R || muted.peak > 1e-5) ++fails;
    }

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
        auto second = secondTone (pr);
        if (p.layerOn != ! pr.second.empty()) ++fails;
        auto r = render (p, ev, len, nullptr, &second);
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
    // v0.7: sini, kolmio, FM ja rengasmodulaatio
    {
        // yksittäisen taajuuden taso (Goertzel) äänen vakaasta osasta
        auto tone = [] (const Result& r, double hz, double a = 0.3, double b = 0.9)
        {
            double re = 0, im = 0; const size_t i0 = (size_t) (a * SR), i1 = (size_t) (b * SR);
            for (size_t i = i0; i < i1; ++i) { const double w = 0.5 - 0.5 * std::cos (2 * kPi * (i - i0) / (double) (i1 - i0)); re += w * r.L[i] * std::cos (2 * kPi * hz * i / SR); im += w * r.L[i] * std::sin (2 * kPi * hz * i / SR); }
            return 2.0 * std::sqrt (re * re + im * im) / (0.5 * (i1 - i0));
        };
        Params p = defaultParams();
        p.osc[0].saw = 0; p.osc[0].sine = 1; p.osc[1].saw = 0; p.osc[1].sine = 1; p.lvl1 = 1; p.lvl2 = 0;
        p.cutoff = 20000; p.keyTrack = 0; p.analog = 0; p.env2.s = 1; p.env2.a = 0.001f; p.hpf = 1; p.velAmp = 0;
        const std::vector<Ev> a4 { { 0.0, 69, true, 1.0f }, { 0.95, 69, false, 0 } };
        auto r = render (p, a4, 1.0);
        const double f0 = tone (r, 440), h2 = tone (r, 880), h3 = tone (r, 1320);
        bool bad = r.bad || f0 < 0.05 || h2 > 0.01 * f0 || h3 > 0.03 * f0;   // 3. yläsävel tulee suotimen omasta säröstä (IR3109)
        std::printf ("Sini: 440 Hz %.3f, 2. ja 3. yläsävel %.1f / %.1f dB%s\n", f0, db (h2 / f0), db (h3 / f0), bad ? "  VIRHE" : "");
        if (bad) ++fails;
        p.osc[0].sine = 0; p.osc[0].tri = 1;
        r = render (p, a4, 1.0);
        const double t1 = tone (r, 440), t3 = tone (r, 1320), t2 = tone (r, 880);
        bad = r.bad || std::abs (db (t3 / t1) + 19.1) > 1.0 || t2 > 0.01 * t1;   // kolmio: 3. yläsävel 1/9 = -19,1 dB, ei parillisia
        std::printf ("Kolmio: 3. yläsävel %.1f dB (odotus -19,1), 2. %.1f dB%s\n", db (t3 / t1), db (t2 / t1), bad ? "  VIRHE" : "");
        if (bad) ++fails;
        // FM: DCO 1 (sini, 440 Hz, taso 0) moduloi DCO 2:ta (sini, +19 st = 1318,5 Hz): sivukaistat 1318,5 ± n * 440.
        // Indeksi 12 * fm^2: fm 0,4 -> 1,92 rad. Besselin J0(1,92) = 0,270, J1 = 0,581, J2 = 0,330 (suhteet kantoaaltoon ilman FM:ää)
        p.osc[0].tri = 0; p.osc[0].sine = 1; p.lvl1 = 0; p.lvl2 = 1; p.osc[1].semi = 19;
        r = render (p, a4, 1.0);
        const double fc = 440.0 * std::exp2 (19.0 / 12.0); const double c0 = tone (r, fc);
        p.fm = 0.4f;
        r = render (p, a4, 1.0);
        const double j0 = tone (r, fc) / c0, j1 = tone (r, fc + 440) / c0, j2 = tone (r, fc + 880) / c0, j1b = tone (r, fc - 440) / c0;
        bad = r.bad || std::abs (j0 - 0.270) > 0.04 || std::abs (j1 - 0.581) > 0.04 || std::abs (j2 - 0.330) > 0.04 || std::abs (j1b - 0.581) > 0.04;
        std::printf ("FM (indeksi 1,92): J0 %.3f (0,270), J1 %.3f / %.3f (0,581), J2 %.3f (0,330)%s\n", j0, j1, j1b, j2, bad ? "  VIRHE" : "");
        if (bad) ++fails;
        // ENV 1 -> FM: iskussa kirkas, hännässä puhdas sini
        p.fm = 0; p.fmEnv = 0.8f; p.env1 = { 0.001f, 0.15f, 0.0f, 0.1f };
        r = render (p, a4, 1.0);
        const double early = tone (r, fc + 880, 0.005, 0.06) / std::max (1e-9, tone (r, fc, 0.005, 0.06)), late = tone (r, fc + 880, 0.6, 0.9) / std::max (1e-9, tone (r, fc, 0.6, 0.9));
        bad = r.bad || early < 0.2 || late > 0.01;
        std::printf ("ENV 1 -> FM: sivukaista / kantoaalto alussa %.2f, lopussa %.4f%s\n", early, late, bad ? "  VIRHE" : "");
        if (bad) ++fails;
        // rengasmodulaatio: 440 x 660 Hz -> 220 ja 1100 Hz, ei alkuperäisiä
        p.fmEnv = 0; p.lvl2 = 0; p.ring = 1; p.osc[1].semi = 7; p.env1 = defaultParams().env1; p.osc[1].fine = 2;   // 660 Hz (puhdas kvintti olisi 659,3)
        r = render (p, a4, 1.0);
        const double rl = tone (r, 220.5), rh = tone (r, 1100.5), ro = tone (r, 440);
        bad = r.bad || rl < 0.02 || std::abs (db (rh / rl)) > 2.0 || ro > 0.05 * rl;
        std::printf ("Rengasmodulaatio: 220 Hz %.3f, 1100 Hz %+.1f dB, 440 Hz %.1f dB%s\n", rl, db (rh / rl), db (ro / rl), bad ? "  VIRHE" : "");
        if (bad) ++fails;
    }
    // v0.7 / v0.8: LFO 1 -> exciterin taajuus: diskantin taso vaihtelee LFO:n tahdissa
    {
        Params p = defaultParams();
        p.cutoff = 20000; p.excAmt = 0.8f; p.excHz = 3000; p.env2.s = 1; p.analog = 0; p.lfo[0].rate = 2.0f; p.lfo[0].shape = lSine;
        auto swing = [&] (float amt)
        {
            p.lfo[0].toExc = amt;
            auto r = render (p, { { 0.0, 48, true, 1.0f }, { 2.9, 48, false, 0 } }, 3.0);
            // yli 6 kHz:n energia 50 ms:n ikkunoissa (kahden näytteen erotus kahdesti = karkea ylipäästö)
            double mn = 1e9, mx = 0; bool bad = r.bad;
            for (double t = 0.5; t < 2.8; t += 0.05)
            {
                double e = 0;
                for (size_t i = (size_t) (t * SR) + 2; i < (size_t) ((t + 0.05) * SR); ++i) { const double d = r.L[i] - 2.0 * r.L[i - 1] + r.L[i - 2]; e += d * d; }
                mn = std::min (mn, e); mx = std::max (mx, e);
            }
            return bad ? -1.0 : 10.0 * std::log10 (mx / mn);
        };
        const double s0 = swing (0.0f), s1 = swing (2.0f);
        const bool bad = s0 < 0 || s1 < 0 || s1 < s0 + 2.0;
        std::printf ("LFO 1 -> exciter: diskantin vaihtelu %.1f dB -> %.1f dB%s\n", s0, s1, bad ? "  VIRHE" : "");
        if (bad) ++fails;
    }
    // v0.8: sinin LEVEYS (sisäinen FM 1:1), MORPH-interpolointi, delayn DAMP
    {
        auto tone = [] (const Result& r, double hz)
        {
            double re = 0, im = 0; const size_t i0 = (size_t) (0.3 * SR), i1 = (size_t) (0.9 * SR);
            for (size_t i = i0; i < i1; ++i) { const double w = 0.5 - 0.5 * std::cos (2 * kPi * (i - i0) / (double) (i1 - i0)); re += w * r.L[i] * std::cos (2 * kPi * hz * i / SR); im += w * r.L[i] * std::sin (2 * kPi * hz * i / SR); }
            return 2.0 * std::sqrt (re * re + im * im) / (0.5 * (i1 - i0));
        };
        Params p = defaultParams();
        p.osc[0].saw = 0; p.osc[0].sine = 1; p.cutoff = 20000; p.keyTrack = 0; p.analog = 0; p.env2.s = 1; p.env2.a = 0.001f; p.velAmp = 0;
        const std::vector<Ev> a4 { { 0.0, 69, true, 1.0f }, { 0.95, 69, false, 0 } };
        auto r0 = render (p, a4, 1.0);
        p.osc[0].pw = 0.5f;
        auto r1 = render (p, a4, 1.0);
        const double h0 = tone (r0, 880) / tone (r0, 440), h1 = tone (r1, 880) / tone (r1, 440), h3 = tone (r1, 1320) / tone (r1, 440);
        bool bad = r1.bad || h0 > 0.01 || h1 < 0.15 || h1 > 0.5 || h3 < 0.01;
        std::printf ("Sinin LEVEYS 50 %%: 2. yläsävel %.1f -> %.1f dB, 3. %.1f dB%s\n", db (h0), db (h1), db (h3), bad ? "  VIRHE" : "");
        if (bad) ++fails;
        const Def* cut = findDef ("cutoff"); const Def* fb = findDef ("dlFb");
        const float mc = morphValue (*cut, 500.0f, 8000.0f, 0.5), ml = morphValue (*fb, 0.2f, 0.6f, 0.5);
        bad = std::abs (mc - 2000.0f) > 1.0f || std::abs (ml - 0.4f) > 1e-5f || morphable (*findDef ("ftype")) || ! morphable (*cut);
        std::printf ("MORPH: cutoff 500 -> 8000 puolivälissä %.0f Hz (geometrinen 2000), FB %.2f, valinnat eivät liu'u%s\n", mc, ml, bad ? "  VIRHE" : "");
        if (bad) ++fails;
        bad = std::abs (dampHz (0.4) - 7000.0) > 1.0 || dampHz (0.0) < 19000.0 || dampHz (1.0) > 1600.0;
        std::printf ("DAMP: 0 -> %.0f Hz, 0.4 -> %.0f Hz (ennen kiinteä 7000), 1 -> %.0f Hz%s\n", dampHz (0.0), dampHz (0.4), dampHz (1.0), bad ? "  VIRHE" : "");
        if (bad) ++fails;
    }
    {
        Adsr a;
        a.midTime = 0.125f; a.midLevel = 0.25f; a.s = 0.8f;
        Env env;
        env.set (a,48000,1); env.gateOn();
        for (int n=0; n<4800 && env.st==Env::Attack; ++n) env.tick();
        bool bad = env.st != Env::Middle;
        for (int n=0; n<3000; ++n) env.tick();
        bad |= std::abs (env.v-0.625)>1e-6;
        Env early = env;
        early.gateOff();
        bad |= early.tick() >= env.v || early.st != Env::Release;
        for (int n=0; n<3000; ++n) env.tick();
        bad |= env.st != Env::Decay || std::abs (env.v-0.25)>1e-6 || env.tick() <= 0.25;
        std::printf ("Alpha ENV %s\n",bad ? "VIRHE" : "OK");
        if (bad) ++fails;
        Shape sh;
        sh.a = 0; sh.d = 1; sh.partial = 0.4; sh.harmonic = 5;
        double h5 = 0, h3 = 0;
        for (int n=0; n<1024; ++n)
        {
            const double t = n/1024.0, y = sh.at (t);
            h5 += y*std::sin (10*kPi*t)/512; h3 += y*std::sin (6*kPi*t)/512;
        }
        bad = std::abs (h5-0.4)>1e-6 || std::abs (h3)>1e-6;
        std::printf ("Dual Sine H5 %.3f H3 %.3f %s\n",h5,h3,bad ? "VIRHE" : "OK");
        if (bad) ++fails;
    }
    std::printf ("\n%s (%d virhettä)\n", fails ? "VIRHEITÄ" : "OK", fails);
    return fails ? 1 : 0;
}

// Juniper: automaattinen preset-haku referenssiääntä vasten (ei JUCEa).
//
//   g++ -O2 -std=c++17 -I Source -I lib/kirjasto/include tools/match.cpp -o build/match
//   build/match ref.wav --notes 57,61,64 --gate 0.3 --seed "Init" \
//       --params cutoff,envAmt,e1d,e2r,rvMix --iters 300 [--out paras.wav] [--set id=arvo ...] [--fix id=arvo ...]
//
// Soittaa annetut nuotit (sointu) gate-ajan, renderöi referenssin pituisen otteen ja vertaa piirteitä:
//   verho (50 ms:n kehykset, dB), kolmasosaoktaavispektri kolmessa ikkunassa (0–0,3 s, 0,3–1 s, 1–3 s)
//   ja stereo (L/R-korrelaatio, sivu/keski-suhde). Etsii parametreja (1+1)-evoluutiostrategialla ja
//   koordinaattiaskelilla. Tulostaa parhaan tuloksen preset-rivinä (Presets.h-muodossa).
//   --params: haettavat parametrit (tunnisteet ParamDefs.h:sta). Gate voidaan hakea nimellä "gate".
//   --set: arvot ennen hakua (siemenen päälle). --fix: kuten set, mutta ei haeta.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include "ParamDefs.h"
#include "Presets.h"

using namespace jp;

static const double SR = 44100.0;

// ---------------------------------------------------------------- WAV
static bool readWav (const std::string& path, std::vector<float>& L, std::vector<float>& R, double& sr)
{
    FILE* f = std::fopen (path.c_str(), "rb");
    if (! f) return false;
    std::vector<unsigned char> b;
    unsigned char buf[65536]; size_t n;
    while ((n = std::fread (buf, 1, sizeof buf, f)) > 0) b.insert (b.end(), buf, buf + n);
    std::fclose (f);
    if (b.size() < 44 || std::memcmp (b.data(), "RIFF", 4) || std::memcmp (b.data() + 8, "WAVE", 4)) return false;
    int fmt = 1, ch = 2, bits = 16; size_t pos = 12, dataPos = 0, dataLen = 0;
    auto u32 = [&] (size_t p) { return (uint32_t) b[p] | (uint32_t) b[p + 1] << 8 | (uint32_t) b[p + 2] << 16 | (uint32_t) b[p + 3] << 24; };
    auto u16 = [&] (size_t p) { return (uint16_t) (b[p] | b[p + 1] << 8); };
    while (pos + 8 <= b.size())
    {
        const uint32_t len = u32 (pos + 4);
        if (! std::memcmp (b.data() + pos, "fmt ", 4))
        {
            fmt = u16 (pos + 8); ch = u16 (pos + 10); sr = u32 (pos + 12); bits = u16 (pos + 22);
            if (fmt == 0xFFFE) fmt = u16 (pos + 32);
        }
        else if (! std::memcmp (b.data() + pos, "data", 4)) { dataPos = pos + 8; dataLen = std::min<size_t> (len, b.size() - pos - 8); break; }
        pos += 8 + len + (len & 1);
    }
    if (! dataPos) return false;
    const int bps = bits / 8; const size_t frames = dataLen / (size_t) (bps * ch);
    L.resize (frames); R.resize (frames);
    for (size_t i = 0; i < frames; ++i)
        for (int c = 0; c < std::min (ch, 2); ++c)
        {
            const size_t p = dataPos + (i * (size_t) ch + (size_t) c) * (size_t) bps;
            double v = 0;
            if (fmt == 3 && bits == 32) { float x; std::memcpy (&x, &b[p], 4); v = x; }
            else if (bits == 16) v = (int16_t) u16 (p) / 32768.0;
            else if (bits == 24) { int32_t x = (int32_t) (b[p] << 8 | b[p + 1] << 16 | b[p + 2] << 24); v = x / 2147483648.0; }
            else if (bits == 32) v = (int32_t) u32 (p) / 2147483648.0;
            (c == 0 ? L : R)[i] = (float) v;
            if (ch == 1) R[i] = (float) v;
        }
    return true;
}
static void writeWav (const std::string& path, const std::vector<float>& L, const std::vector<float>& R)
{
    FILE* f = std::fopen (path.c_str(), "wb");
    if (! f) return;
    const uint32_t n = (uint32_t) L.size(), data = n * 8, rate = (uint32_t) SR;
    auto w32 = [&] (uint32_t x) { std::fwrite (&x, 4, 1, f); };
    auto w16 = [&] (uint16_t x) { std::fwrite (&x, 2, 1, f); };
    std::fwrite ("RIFF", 1, 4, f); w32 (36 + data); std::fwrite ("WAVEfmt ", 1, 8, f);
    w32 (16); w16 (3); w16 (2); w32 (rate); w32 (rate * 8); w16 (8); w16 (32);
    std::fwrite ("data", 1, 4, f); w32 (data);
    for (uint32_t i = 0; i < n; ++i) { std::fwrite (&L[i], 4, 1, f); std::fwrite (&R[i], 4, 1, f); }
    std::fclose (f);
}

// ---------------------------------------------------------------- piirteet
struct Feat
{
    std::vector<double> env;            // dB, huippu 0
    std::vector<double> spec[3];        // dB, ikkunan 0 maksimi 0
    double winLvl[3] {};                // ikkunan taso suhteessa ikkunaan 0
    double corr[3] {}, sm[3] {};
};
static const double kFc[] = { 100, 125, 160, 200, 250, 315, 400, 500, 630, 800, 1000, 1250, 1600, 2000, 2500, 3150,
                              4000, 5000, 6300, 8000, 10000, 12500, 16000 };
static const int kNb = 23;

static void bands (const float* x, int n, double sr, std::vector<double>& out)
{
    // suora DFT kaistoittain on hidas: käytetään Goertzel-tyyppistä tiheää näytteistystä taajuuksilla
    out.assign (kNb, -150.0);
    if (n < 256) return;
    const int N = std::min (n, 16384);
    std::vector<double> w ((size_t) N);
    for (int i = 0; i < N; ++i) w[(size_t) i] = x[i] * (0.5 - 0.5 * std::cos (2 * M_PI * i / (N - 1)));
    for (int b = 0; b < kNb; ++b)
    {
        const double lo = kFc[b] * std::pow (2.0, -1.0 / 6.0), hi = kFc[b] * std::pow (2.0, 1.0 / 6.0);
        const int K = 12;
        double e = 0;
        for (int k = 0; k < K; ++k)
        {
            const double fq = lo * std::pow (hi / lo, (k + 0.5) / K);
            const double c = 2.0 * std::cos (2 * M_PI * fq / sr);
            double s1 = 0, s2 = 0;
            for (int i = 0; i < N; ++i) { const double s0 = w[(size_t) i] + c * s1 - s2; s2 = s1; s1 = s0; }
            e += s1 * s1 + s2 * s2 - c * s1 * s2;
        }
        out[(size_t) b] = 10.0 * std::log10 (e / K + 1e-20);
    }
}

static Feat features (const std::vector<float>& L, const std::vector<float>& R, double sr, double maxSec)
{
    Feat F;
    const int n = (int) std::min<size_t> (L.size(), (size_t) (maxSec * sr));
    std::vector<float> M ((size_t) n), S ((size_t) n);
    for (int i = 0; i < n; ++i) { M[(size_t) i] = 0.5f * (L[(size_t) i] + R[(size_t) i]); S[(size_t) i] = 0.5f * (L[(size_t) i] - R[(size_t) i]); }
    const int h = (int) (0.05 * sr);
    double mx = -200;
    for (int i = 0; i + h <= n; i += h)
    {
        double e = 0; for (int k = 0; k < h; ++k) e += (double) M[(size_t) (i + k)] * M[(size_t) (i + k)];
        const double d = 10 * std::log10 (e / h + 1e-20); F.env.push_back (d); mx = std::max (mx, d);
    }
    for (auto& v : F.env) v = std::max (-70.0, v - mx);
    const double w0[3] = { 0.0, 0.3, 1.0 }, w1[3] = { 0.3, 1.0, 3.0 };
    double ref = 0;
    for (int k = 0; k < 3; ++k)
    {
        const int a = (int) (w0[k] * sr), b = std::min (n, (int) (w1[k] * sr));
        if (b - a < 512) { F.spec[k].assign (kNb, -100); continue; }
        bands (M.data() + a, b - a, sr, F.spec[k]);
        double mxs = *std::max_element (F.spec[k].begin(), F.spec[k].end());
        if (k == 0) ref = mxs;
        F.winLvl[k] = mxs - ref;
        for (auto& v : F.spec[k]) v = std::max (-60.0, v - mxs);
        double sl = 0, sr2 = 0, slr = 0, em = 0, es = 0;
        for (int i = a; i < b; ++i)
        {
            sl += L[(size_t) i] * (double) L[(size_t) i]; sr2 += R[(size_t) i] * (double) R[(size_t) i]; slr += L[(size_t) i] * (double) R[(size_t) i];
            em += M[(size_t) i] * (double) M[(size_t) i]; es += S[(size_t) i] * (double) S[(size_t) i];
        }
        F.corr[k] = slr / std::sqrt (sl * sr2 + 1e-30);
        F.sm[k] = std::clamp (10 * std::log10 ((es + 1e-20) / (em + 1e-20)), -30.0, 10.0);
    }
    return F;
}

static double distance (const Feat& a, const Feat& b, double* parts = nullptr)
{
    double de = 0; int ne = 0;
    for (size_t i = 0; i < std::min (a.env.size(), b.env.size()); ++i)
        if (a.env[i] > -60 || b.env[i] > -60) { const double d = a.env[i] - b.env[i]; de += d * d; ++ne; }
    de = ne ? std::sqrt (de / ne) : 0;
    double ds = 0; int ns = 0;
    for (int k = 0; k < 3; ++k)
        for (int i = 0; i < kNb; ++i)
            if (a.spec[k][(size_t) i] > -50 || b.spec[k][(size_t) i] > -50) { const double d = a.spec[k][(size_t) i] - b.spec[k][(size_t) i]; ds += d * d; ++ns; }
    ds = ns ? std::sqrt (ds / ns) : 0;
    double dc = 0, dm = 0;
    for (int k = 0; k < 3; ++k) { dc += std::abs (a.corr[k] - b.corr[k]); dm += std::abs (a.sm[k] - b.sm[k]); }
    dc /= 3; dm /= 3;
    if (parts) { parts[0] = de; parts[1] = ds; parts[2] = dc; parts[3] = dm; }
    return de + ds + 8.0 * dc + 0.4 * dm;
}

// ---------------------------------------------------------------- renderöinti
static Engine eng;
static void renderNotes (const Params& p, const std::vector<int>& notes, double gate, double seconds, std::vector<float>& L, std::vector<float>& R)
{
    eng.setParams (p);
    eng.prepare (SR);
    eng.setTransport (138.0, 0.0, true);
    const int total = (int) (seconds * SR), off = (int) (gate * SR);
    L.assign ((size_t) total, 0.0f); R.assign ((size_t) total, 0.0f);
    for (int n : notes) eng.noteOn (n, 0.9f);
    for (int pos = 0; pos < total;)
    {
        int end = std::min (total, pos + 256);
        if (pos < off && end > off) end = off;
        eng.render (L.data() + pos, R.data() + pos, end - pos);
        pos = end;
        if (pos == off) for (int n : notes) eng.noteOff (n);
    }
}

// ---------------------------------------------------------------- haku
struct Var { std::string id; const Def* d; double lo, hi; bool log; double v; };

static double toUnit (const Var& x, double v) { return x.log ? std::log (v / x.lo) / std::log (x.hi / x.lo) : (v - x.lo) / (x.hi - x.lo); }
static double fromUnit (const Var& x, double u)
{
    u = std::clamp (u, 0.0, 1.0);
    double v = x.log ? x.lo * std::pow (x.hi / x.lo, u) : x.lo + u * (x.hi - x.lo);
    if (x.d && (x.d->fmt == fmChoice || x.d->fmt == fmInt || x.d->fmt == fmBool || x.d->fmt == fmSt)) v = std::round (v);
    return v;
}

int main (int argc, char** argv)
{
    if (argc < 2) { std::printf ("käyttö: match ref.wav --notes 57,61,64 --gate 0.3 --seed Init --params a,b,c --iters 300\n"); return 1; }
    std::string refPath = argv[1], seed = "Init", outPath, label = "Haettu";
    std::vector<int> notes { 60 };
    double gate = 0.5, maxSec = 4.0; int iters = 300; unsigned rs = 1;
    std::vector<std::string> ids;
    std::vector<std::pair<std::string, float>> sets, fixes;
    auto split = [] (const std::string& s, char c) { std::vector<std::string> v; std::stringstream ss (s); std::string t; while (std::getline (ss, t, c)) if (! t.empty()) v.push_back (t); return v; };
    for (int i = 2; i < argc; ++i)
    {
        std::string a = argv[i];
        auto next = [&] { return i + 1 < argc ? std::string (argv[++i]) : std::string(); };
        if (a == "--notes") { notes.clear(); for (auto& t : split (next(), ',')) notes.push_back (std::stoi (t)); }
        else if (a == "--gate") gate = std::stod (next());
        else if (a == "--seed") seed = next();
        else if (a == "--params") ids = split (next(), ',');
        else if (a == "--iters") iters = std::stoi (next());
        else if (a == "--secs") maxSec = std::stod (next());
        else if (a == "--out") outPath = next();
        else if (a == "--name") label = next();
        else if (a == "--rng") rs = (unsigned) std::stoul (next());
        else if (a == "--set" || a == "--fix")
        {
            auto kv = split (next(), '=');
            (a == "--set" ? sets : fixes).push_back ({ kv[0], std::stof (kv[1]) });
        }
    }
    std::vector<float> rl, rr; double rsr = 44100;
    if (! readWav (refPath, rl, rr, rsr)) { std::printf ("referenssiä ei voi lukea: %s\n", refPath.c_str()); return 1; }
    maxSec = std::min (maxSec, rl.size() / rsr);
    const Feat ref = features (rl, rr, rsr, maxSec);

    // siemen: preset + set + fix
    std::map<std::string, float> vals;
    for (auto& d : defs()) vals[d.id] = d.def;
    for (auto& pr : presets()) if (seed == pr.name) for (auto& kv : pr.values) vals[kv.first] = kv.second;
    for (auto& kv : sets) vals[kv.first] = kv.second;
    for (auto& kv : fixes) vals[kv.first] = kv.second;

    std::vector<Var> vars;
    for (auto& id : ids)
    {
        if (id == "gate") { vars.push_back ({ id, nullptr, 0.05, 3.0, true, gate }); continue; }
        const Def* d = findDef (id);
        if (! d) { std::printf ("tuntematon parametri %s\n", id.c_str()); return 1; }
        const bool lg = d->centre < 0 || d->fmt == fmSec || d->fmt == fmHz;
        double lo = d->lo, hi = d->hi;
        if (lg && lo <= 0) lo = std::max (1e-3, hi * 1e-4);
        vars.push_back ({ id, d, lo, hi, lg, std::clamp ((double) vals[id], lo, hi) });
    }

    auto build = [&] (const std::vector<Var>& vs, double& g)
    {
        std::map<std::string, float> v = vals;
        g = gate;
        for (auto& x : vs) { if (x.id == "gate") g = x.v; else v[x.id] = (float) x.v; }
        Params p;
        for (auto& d : defs()) d.set (p, v[d.id]);
        return p;
    };
    std::vector<float> L, R;
    auto eval = [&] (const std::vector<Var>& vs, double* parts = nullptr)
    {
        double g; const Params p = build (vs, g);
        renderNotes (p, notes, g, maxSec, L, R);
        double pk = 0; for (size_t i = 0; i < L.size(); ++i) pk = std::max<double> (pk, std::abs (L[i]) + std::abs (R[i]));
        if (pk < 1e-5) return 1e9;
        return distance (ref, features (L, R, SR, maxSec), parts);
    };

    std::mt19937 rng (rs);
    std::normal_distribution<double> nd (0.0, 1.0);
    std::uniform_int_distribution<int> pick (0, std::max (0, (int) vars.size() - 1));
    double parts[4];
    double best = eval (vars, parts);
    std::printf ("alku: %.2f (verho %.1f dB, spektri %.1f dB, korrelaatio %.2f, S/M %.1f dB)\n", best, parts[0], parts[1], parts[2], parts[3]);
    double sigma = 0.25;
    int accepted = 0;
    for (int it = 0; it < iters && ! vars.empty(); ++it)
    {
        auto trial = vars;
        // joko yksi parametri (koordinaattiaskel) tai kaikki pienesti
        if (rng() % 2)
        {
            auto& x = trial[(size_t) pick (rng)];
            x.v = fromUnit (x, toUnit (x, x.v) + sigma * 1.5 * nd (rng));
        }
        else
            for (auto& x : trial) x.v = fromUnit (x, toUnit (x, x.v) + sigma * 0.5 * nd (rng));
        const double d = eval (trial);
        if (d < best) { best = d; vars = trial; ++accepted; sigma = std::min (0.4, sigma * 1.15); }
        else sigma = std::max (0.01, sigma * 0.985);
        if ((it + 1) % 50 == 0) std::printf ("  %4d: %.2f (sigma %.3f)\n", it + 1, best, sigma);
    }
    eval (vars, parts);
    std::printf ("loppu: %.2f (verho %.1f dB, spektri %.1f dB, korrelaatio %.2f, S/M %.1f dB)\n", best, parts[0], parts[1], parts[2], parts[3]);
    // preset-rivi: siemenen kaikki poikkeamat oletuksista + haetut
    std::map<std::string, float> fin = vals;
    double g = gate;
    for (auto& x : vars) { if (x.id == "gate") g = x.v; else fin[x.id] = (float) x.v; }
    std::printf ("gate %.3f s\n{ \"%s\", dChords, %d, {", g, label.c_str(), notes.front());
    bool first = true;
    for (auto& d : defs())
        if (std::abs (fin[d.id] - d.def) > 1e-6f)
        {
            char b[64]; std::snprintf (b, sizeof b, "%.4g", fin[d.id]);
            std::printf ("%s { \"%s\", %s }", first ? "" : ",", d.id, b); first = false;
        }
    std::printf (" } },\n");
    if (! outPath.empty())
    {
        double gg; const Params p = build (vars, gg);
        renderNotes (p, notes, gg, maxSec, L, R);
        writeWav (outPath, L, R);
    }
    return 0;
}

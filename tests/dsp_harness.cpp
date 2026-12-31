// Offline measurement / stress harness for the SR-ACTIVE DSP core (no JUCE needed).
// Build: g++ -O2 -std=c++17 -I Source tests/dsp_harness.cpp -o build/dsp_harness
#include "dsp/SRActiveDSP.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <vector>
#ifdef _WIN32
 #include <fcntl.h>
 #include <io.h>
#endif
using namespace sractive;

static Voicing parseVoicing (int argc, char** argv, int start)
{
    Voicing v;
    for (int i = start; i + 1 < argc; i += 2)
    {
        std::string k = argv[i]; double val = std::atof (argv[i + 1]);
        if (k == "--proto") v.proto = val < 0.5 ? Prototype::A_BasicEQ : Prototype::B_Interactive;
        else if (k == "--depth") v.midDepthDb = val;
        else if (k == "--q") v.midQ = val;
        else if (k == "--sat") v.saturation = val > 0.5;
        else if (k == "--cand") v = makeCandidate ((int) val, v);   // voicing table entry
        else if (k == "--bf0") v.bassF0 = val;
        else if (k == "--bs") v.bassSlope = val;
        else if (k == "--tf0") v.trebleF0 = val;
        else if (k == "--ts") v.trebleSlope = val;
        else if (k == "--scale") v.knobScale = val;
        else if (k == "--center") v.knobCenter = val;
        else if (k == "--drive") v.driveDb = val;
        else if (k == "--satpre") v.satBeforeTreble = val > 0.5;
    }
    return v;
}

// fr <fs> <bass> <treble> [opts] : analytic magnitude (dB) & phase (deg) of the linear path
static int cmdFr (int argc, char** argv)
{
    double fs = std::atof (argv[2]), b = std::atof (argv[3]), t = std::atof (argv[4]);
    auto v = parseVoicing (argc, argv, 5);
    auto s = ToneSections::compute (fs, b, t, v);
    for (int i = 0; i < 1200; ++i)
    {
        double f = 10.0 * std::pow (10.0, i * std::log10 (std::min (24000.0, fs * 0.4999) / 10.0) / 1199.0);
        auto H = s.subsonic.responseAt (f, fs) * s.bass.responseAt (f, fs) * s.mid.responseAt (f, fs) * s.treble.responseAt (f, fs);
        std::printf ("%.4f,%.6f,%.4f\n", f, 20 * std::log10 (std::abs (H)), std::arg (H) * 180 / kPi);
    }
    return 0;
}

// process <fs> <bass> <treble> <volumeDb> [opts] : stdin float32 mono -> stdout float32 mono
static int cmdProcess (int argc, char** argv)
{
    double fs = std::atof (argv[2]);
    Engine e; auto v = parseVoicing (argc, argv, 6);
    for (int i = 6; i + 1 < argc; i += 2)
    {
        if (std::string (argv[i]) == "--gcomp") e.setGainCompensation (std::atof (argv[i + 1]));
        if (std::string (argv[i]) == "--gain")  e.setGainDb (std::atof (argv[i + 1]));
    }
    e.setVoicing (v); e.setBassDb (std::atof (argv[3])); e.setTrebleDb (std::atof (argv[4]));
    e.setVolumeDb (std::atof (argv[5])); e.prepare (fs);
#ifdef _WIN32
    // Windows: stdin/stdout default to text mode (CR/LF translation, 0x1A = EOF), which corrupts float32 data
    _setmode (_fileno (stdin), _O_BINARY); _setmode (_fileno (stdout), _O_BINARY);
#endif
    std::vector<float> buf (512);
    size_t n;
    while ((n = std::fread (buf.data(), sizeof (float), buf.size(), stdin)) > 0)
    {
        float* ch[1] = { buf.data() };
        e.process (ch, 1, (int) n);
        std::fwrite (buf.data(), sizeof (float), n, stdout);
    }
    return 0;
}

// bench : CPU cost, stereo, 48k, continuous automation (worst case) and static
static int cmdBench()
{
    for (int automate = 0; automate < 2; ++automate)
    for (int proto = 0; proto < 2; ++proto)
    {
        Engine e; Voicing v; v.proto = (Prototype) proto; e.setVoicing (v); e.prepare (48000.0);
        const int block = 128, seconds = 20, blocks = 48000 * seconds / block;
        std::vector<float> L (block), R (block); std::mt19937 rng (1); std::normal_distribution<float> nd (0, 0.1f);
        auto t0 = std::chrono::steady_clock::now();
        for (int k = 0; k < blocks; ++k)
        {
            for (int i = 0; i < block; ++i) { L[i] = nd (rng); R[i] = nd (rng); }
            if (automate) { e.setBassDb (12 * std::sin (k * 0.01)); e.setTrebleDb (13 * std::cos (k * 0.013)); }
            float* ch[2] = { L.data(), R.data() }; e.process (ch, 2, block);
        }
        double sec = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count();
        std::printf ("proto=%c automation=%d : %.3f %% of one core (stereo 48 kHz), %.1f ns/sample/ch\n",
                     proto ? 'B' : 'A', automate, 100.0 * sec / seconds, sec * 1e9 / (48000.0 * seconds * 2));
    }
    return 0;
}

// stress : NaN/Inf/huge input, denormal tails, fast automation, rate changes (default voicing = C4 product,
// plus Prototype B for DEV coverage), 44.1 ... 192 kHz
static int cmdStress()
{
    int failures = 0;
    for (double fs : { 44100.0, 48000.0, 88200.0, 96000.0, 176400.0, 192000.0 })
    for (int proto = 0; proto < 2; ++proto)
    {
        Engine e; Voicing v; v.proto = (Prototype) proto; e.setVoicing (v); e.prepare (fs);
        std::mt19937 rng (7); std::uniform_real_distribution<float> ud (-1, 1);
        std::vector<float> buf (4096);
        for (int k = 0; k < 400; ++k)
        {
            int n = 1 + (int) (rng() % 4096);                       // random buffer sizes 1..4096
            for (int i = 0; i < n; ++i) buf[i] = ud (rng) * 2.0f;
            if (k == 50) buf[3] = NAN;
            if (k == 51) buf[7] = INFINITY;
            if (k == 52) buf[0] = -1e30f;
            if (k > 300) std::fill (buf.begin(), buf.begin() + n, 0.0f);   // silence tail (denormals)
            e.setBassDb (ud (rng) * 12); e.setTrebleDb (ud (rng) * 13); e.setGainDb (ud (rng) * 12); e.setInputDb (ud (rng) * 24); e.setOutputDb (ud (rng) * 24);
            e.setVolumeDb (k % 37 == 0 ? -100.0 : ud (rng) * 12); e.setBypassed (k % 23 == 0);
            float* ch[1] = { buf.data() }; e.process (ch, 1, n);
            for (int i = 0; i < n; ++i)
            {
                if (! std::isfinite (buf[i])) { ++failures; break; }
                if (k > 390 && buf[i] != 0.0f && std::fpclassify (buf[i]) == FP_SUBNORMAL) { ++failures; break; }
            }
        }
    }
    std::printf ("stress: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}

// bypass : (1) bit-exact output once the bypass crossfade has finished and click-free fades in both directions,
// (2) while fully bypassed, any input (NaN, Inf, > +36 dBFS, denormals) comes out bit-for-bit unchanged.
// Default voicing (C4 product), BASS/TREBLE at full boost, 44.1 ... 192 kHz. Fails on any mismatch or click.
static int cmdBypass()
{
    int fails = 0;
    for (double fs : { 44100.0, 48000.0, 88200.0, 96000.0, 176400.0, 192000.0 })
    {
        const int N = (int) fs, a = N / 4, fadeEnd = N / 2, back = (3 * N) / 4;
        Engine e; e.setBassDb (12); e.setTrebleDb (13); e.prepare (fs);
        std::vector<float> in (N), out;
        for (int i = 0; i < N; ++i) in[i] = 0.25f * (float) std::sin (2 * kPi * 41.2 * i / fs);
        out = in;
        float* c1[1] = { out.data() };     e.process (c1, 1, a);
        e.setBypassed (true);
        float* c2[1] = { out.data() + a }; e.process (c2, 1, back - a);
        int mismatches = 0; for (int i = fadeEnd; i < back; ++i) if (out[i] != in[i]) ++mismatches;
        e.setBypassed (false);
        float* c3[1] = { out.data() + back }; e.process (c3, 1, N - back);
        // click check: largest sample-to-sample step inside each fade vs. the largest step of the steady
        // processed / dry signal around it (a 20 ms equal-gain fade between phase-coherent paths adds no step)
        auto maxStep = [&] (int from, int to) { double m = 0; for (int i = std::max (1, from); i < to; ++i) m = std::max (m, (double) std::abs (out[i] - out[i - 1])); return m; };
        const double steady = std::max (maxStep (a / 4, a), maxStep (fadeEnd, back));
        const double f1 = maxStep (a, a + N / 20), f2 = maxStep (back, back + N / 20);
        const bool clickFree = f1 <= steady * 1.5 && f2 <= steady * 1.5;

        // raw pass-through while fully bypassed
        std::vector<float> weird = { NAN, -NAN, INFINITY, -INFINITY, 100.0f, -1.0e30f, 64.5f, 1.0e-40f, -0.0f, 0.5f };
        std::vector<float> w2 = weird;
        float* c4[1] = { w2.data() };
        e.setBypassed (true); { std::vector<float> settle (N / 10, 0.1f); float* cs[1] = { settle.data() }; e.process (cs, 1, (int) settle.size()); }
        e.process (c4, 1, (int) w2.size());
        const bool raw = std::memcmp (w2.data(), weird.data(), weird.size() * sizeof (float)) == 0;
        std::vector<float> after (256, 0.1f); float* c5[1] = { after.data() }; e.setBypassed (false); e.process (c5, 1, 256);
        bool finiteAfter = true; for (auto x : after) finiteAfter = finiteAfter && std::isfinite (x);

        const bool ok = mismatches == 0 && clickFree && raw && finiteAfter;
        if (! ok) ++fails;
        std::printf ("fs=%6.0f bypass: bit-exact after fade %s (%d mismatches) | max step in fades %.5f / %.5f vs steady %.5f -> %s | "
                     "NaN/Inf/>36 dBFS passed unchanged while bypassed: %s | processed path finite afterwards: %s\n",
                     fs, mismatches ? "NO" : "YES", mismatches, f1, f2, steady, clickFree ? "click-free" : "CHECK",
                     raw ? "YES" : "NO", finiteAfter ? "YES" : "NO");
    }
    std::printf ("bypass: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}

// gainramp : GAIN automation. The total gain (input factor x compensation) must move monotonically from the old
// to the new value (no overshoot), for jumps between -12 / 0 / +12 dB, and land exactly on 1.0 at 0 dB.
static int cmdGainRamp()
{
    int fails = 0;
    for (double fs : { 44100.0, 48000.0, 96000.0, 192000.0 })
    for (auto [from, to] : { std::pair<double, double> { -12, 12 }, { 12, -12 }, { 0, 12 }, { 12, 0 }, { -12, 0 }, { 0, -12 } })
    {
        Engine e; e.setGainDb (from); e.prepare (fs);
        const double g0 = e.getCurrentGainFactor(), g1 = std::pow (10.0, (1.0 - kGainCompensation) * to / 20.0);
        e.setGainDb (to);
        float x = 0.0f; float* ch[1] = { &x };
        double prev = g0, lo = std::min (g0, g1), hi = std::max (g0, g1), worstOver = 0; bool mono = true;
        for (int i = 0; i < (int) (0.2 * fs); ++i)
        {
            x = 0.0f; e.process (ch, 1, 1);
            const double g = e.getCurrentGainFactor();
            if ((to > from && g < prev - 1e-15) || (to < from && g > prev + 1e-15)) mono = false;
            worstOver = std::max (worstOver, std::max (g / hi, lo / g));
            prev = g;
        }
        const bool landed = to == 0.0 ? e.getCurrentGainFactor() == 1.0 : std::abs (e.getCurrentGainFactor() / g1 - 1.0) < 1e-9;
        const double overDb = 20 * std::log10 (worstOver);
        const bool ok = mono && overDb < 1e-9 && landed;
        if (! ok) ++fails;
        std::printf ("fs=%6.0f GAIN %+5.1f -> %+5.1f dB: total gain monotonic %s, overshoot %.2e dB, landed %s -> %s\n",
                     fs, from, to, mono ? "YES" : "NO", overDb, landed ? "exactly" : "NO", ok ? "OK" : "CHECK");
    }
    std::printf ("gainramp: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}

// ceiling : output soft ceiling. Bit-exact below -1.5 dBFS, never above -0.1 dBFS, continuous and monotonic,
// CLIP peak still reports the pre-ceiling level, and an engine driven 24 dB into it stays below the ceiling.
static int cmdCeiling()
{
    int fails = 0;
    SoftCeiling sc; sc.prepare();
    const double T = SoftCeiling::threshold(), C = SoftCeiling::ceiling();
    int notExact = 0; for (int i = 0; i <= 100000; ++i) { const double a = T * i / 100000.0; if (sc.process (a) != a || sc.process (-a) != -a) ++notExact; }
    double prev = 0, maxOut = 0, maxJump = 0; bool mono = true;
    for (int i = 0; i <= 200000; ++i) { const double a = 4.0 * i / 200000.0, o = sc.process (a); if (o < prev) mono = false; maxJump = std::max (maxJump, o - prev); prev = o; maxOut = std::max (maxOut, o); }
    const double slopeAtT = (sc.process (T + 1e-7) - sc.process (T)) / 1e-7;
    std::printf ("ceiling: T=%.4f (%.2f dBFS) C=%.5f (%.2f dBFS) | bit-exact below T: %s (%d) | max out for |x|<=4: %.6f (%.3f dBFS) | monotonic: %s | slope at T: %.6f\n",
                 T, 20 * std::log10 (T), C, 20 * std::log10 (C), notExact ? "NO" : "YES", notExact, maxOut, 20 * std::log10 (maxOut), mono ? "YES" : "NO", slopeAtT);
    if (notExact || maxOut > C * (1.0 + 1e-12) || ! mono || std::abs (slopeAtT - 1.0) > 1e-3) ++fails;
    for (double fs : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        Engine e; e.setBassDb (12); e.setTrebleDb (13); e.setVolumeDb (12); e.prepare (fs);
        std::vector<float> x ((size_t) fs);
        for (size_t i = 0; i < x.size(); ++i) x[i] = 0.9f * (float) std::sin (2 * kPi * 55.0 * (double) i / fs) + 0.3f * (float) std::sin (2 * kPi * 3000.0 * (double) i / fs);
        float* ch[1] = { x.data() }; e.process (ch, 1, (int) x.size());
        float mx = 0; for (auto v : x) mx = std::max (mx, std::abs (v));
        const float clipPk = e.getLastCeilingPeak(), outPk = e.getLastOutputPeak();
        const bool ok = mx <= (float) C && clipPk >= 1.0f && e.ceilingEngaged() && std::abs (outPk - mx) < 1e-6f;   // float rounding may land exactly on C
        if (! ok) ++fails;
        std::printf ("fs=%6.0f hot input (+12 dB VOLUME, full boost): output max %.4f dBFS (<= -0.1), pre-ceiling peak %+.1f dBFS (OUT LED red) -> %s\n",
                     fs, 20 * std::log10 (mx), 20 * std::log10 (clipPk), ok ? "OK" : "CHECK");
    }
    // OUT LED inputs: normal playing never shows red; fully bypassed shows the dry level and never red
    {
        Engine e; e.prepare (48000.0);
        std::vector<float> x (48000); for (size_t i = 0; i < x.size(); ++i) x[i] = 0.25f * (float) std::sin (2 * kPi * 55.0 * (double) i / 48000.0);
        float* ch[1] = { x.data() }; e.process (ch, 1, (int) x.size());
        const bool normalOk = ! e.ceilingEngaged() && e.getLastOutputPeak() > 0.003981f;
        const float normalPk = e.getLastOutputPeak();
        e.setBassDb (12); e.setTrebleDb (13); e.setVolumeDb (12); e.setBypassed (true);
        std::vector<float> settle (4800, 0.0f); float* cs[1] = { settle.data() }; e.process (cs, 1, (int) settle.size());
        std::vector<float> hot (4800); for (size_t i = 0; i < hot.size(); ++i) hot[i] = 1.5f * (float) std::sin (2 * kPi * 55.0 * (double) i / 48000.0);
        float inMax = 0; for (auto v : hot) inMax = std::max (inMax, std::abs (v));
        float* ch2[1] = { hot.data() }; e.process (ch2, 1, (int) hot.size());
        const bool bypassOk = ! e.ceilingEngaged() && std::abs (e.getLastOutputPeak() - inMax) < 1e-6f;
        if (! normalOk || ! bypassOk) ++fails;
        std::printf ("OUT LED: normal playing (-12 dBFS, knobs centre) red=%s level %.1f dBFS -> %s | bypassed +3.5 dBFS input: red=%s, shown level %.2f dBFS (input %.2f) -> %s\n",
                     normalOk ? "no" : "YES", 20 * std::log10 (normalPk + 1e-30f), normalOk ? "OK" : "CHECK",
                     e.ceilingEngaged() ? "YES" : "no", 20 * std::log10 (e.getLastOutputPeak()), 20 * std::log10 (inMax), bypassOk ? "OK" : "CHECK");
    }
    // IN LED input: level after INPUT while active (GAIN does not move it), raw input while fully bypassed
    {
        Engine e; e.setInputDb (12); e.setGainDb (-12); e.prepare (48000.0);
        std::vector<float> x (4800); for (size_t i = 0; i < x.size(); ++i) x[i] = 0.1f * (float) std::sin (2 * kPi * 55.0 * (double) i / 48000.0);
        auto run = [&] { auto y = x; float* ch[1] = { y.data() }; e.process (ch, 1, (int) y.size()); return e.getLastInputPeak(); };
        const float active = run();
        e.setBypassed (true); run();
        const float bypassed = run();
        const float rawPk = 0.1f, expected = rawPk * (float) dbToGain (12.0);
        const bool ok = std::abs (active - expected) < 1e-3f && std::abs (bypassed - rawPk) < 1e-3f;
        if (! ok) ++fails;
        std::printf ("IN LED: -20 dBFS input, INPUT +12 -> %.1f dBFS (expect -8.0) | bypassed -> %.1f dBFS (expect -20.0) -> %s\n",
                     20 * std::log10 (active), 20 * std::log10 (bypassed), ok ? "OK" : "CHECK");
    }
    // OUTPUT trim: a plain gain in front of the ceiling (+6.02 dB = exactly x2 below the threshold)
    {
        Engine a, b; b.setOutputDb (20.0 * std::log10 (2.0)); a.prepare (48000.0); b.prepare (48000.0);
        std::vector<float> x (4800); for (size_t i = 0; i < x.size(); ++i) x[i] = 0.05f * (float) std::sin (2 * kPi * 110.0 * (double) i / 48000.0);
        auto ya = x, yb = x; float* ca[1] = { ya.data() }; float* cb[1] = { yb.data() };
        a.process (ca, 1, (int) ya.size()); b.process (cb, 1, (int) yb.size());
        double worst = 0; for (size_t i = 0; i < x.size(); ++i) worst = std::max (worst, std::abs ((double) yb[i] - 2.0 * ya[i]));
        const bool ok = worst < 1e-6;
        if (! ok) ++fails;
        std::printf ("OUTPUT trim +6.02 dB: max deviation from x2 = %.2e -> %s\n", worst, ok ? "OK" : "CHECK");
    }
    std::printf ("ceiling: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}

// blocksize : output must not depend on the host buffer size (1 ... 4096, odd sizes, sizes changing
// every block, sizes larger than prepareToPlay's maximum). Parameter changes happen at fixed sample
// positions (as a host with sample-accurate automation would deliver them); every block-size schedule
// is split at those positions and compared bit-for-bit with a 1-sample-block reference.
// A second pass applies changes only at block starts (typical host) and checks for clicks.
struct Event { int at; double bass, treble, vol; bool bypass; double gain = 0, in = 0, out = 0; };
static std::vector<float> renderWith (const std::vector<float>& in, double fs, const Voicing& v,
                                      const std::vector<Event>& ev, const std::vector<int>& sizes, bool splitAtEvents)
{
    Engine e; e.setVoicing (v); e.setBassDb (0); e.setTrebleDb (0); e.setVolumeDb (0); e.prepare (fs);
    std::vector<float> out = in;
    size_t evi = 0; int pos = 0, k = 0; const int N = (int) in.size();
    while (pos < N)
    {
        int n = std::min (sizes[k++ % sizes.size()], N - pos);
        while (evi < ev.size() && ev[evi].at <= pos)
        { e.setBassDb (ev[evi].bass); e.setTrebleDb (ev[evi].treble); e.setVolumeDb (ev[evi].vol); e.setBypassed (ev[evi].bypass); e.setGainDb (ev[evi].gain); e.setInputDb (ev[evi].in); e.setOutputDb (ev[evi].out); ++evi; }
        if (splitAtEvents && evi < ev.size() && ev[evi].at < pos + n) n = ev[evi].at - pos;
        float* ch[1] = { out.data() + pos }; e.process (ch, 1, n); pos += n;
    }
    return out;
}
static int cmdBlocksize()
{
    int fails = 0;
    for (double fs : { 44100.0, 48000.0, 96000.0 })
    for (int cand = 0; cand < kNumCandidates; ++cand)
    {
        Voicing v = makeCandidate (cand);
        const int N = (int) (fs * 3.0);
        std::vector<float> in (N); std::mt19937 rng (3); std::normal_distribution<float> nd (0, 0.05f);
        for (int i = 0; i < N; ++i) in[i] = 0.4f * (float) std::sin (2 * kPi * 55.0 * i / fs) + nd (rng);
        std::vector<Event> ev = { { (int) (0.30 * fs) + 17, 9, 0, 0, false }, { (int) (0.50 * fs) + 5, 9, 10, -3, false },
                                  { (int) (0.90 * fs) + 1, -12, -13, 6, false, 12 }, { (int) (1.20 * fs) + 31, 3, 5, 0, true },
                                  { (int) (1.60 * fs) + 2, 12, 13, 0, false, -12, 18, -20 }, { (int) (2.10 * fs) + 999, 0, 0, -100, false },
                                  { (int) (2.40 * fs) + 3, 4, -4, 0, false, 0, -24, 24 } };
        auto ref = renderWith (in, fs, v, ev, { 1 }, true);
        std::vector<std::vector<int>> schedules = { { 32 }, { 64 }, { 128 }, { 256 }, { 512 }, { 1024 }, { 2048 }, { 4096 }, { 8192 },
                                                    { 7 }, { 333 }, { 1000 }, { 1, 2049, 31, 4096, 129, 17 } };
        std::vector<int> random (500); std::mt19937 r2 (11); for (auto& x : random) x = 1 + (int) (r2() % 4096);
        schedules.push_back (random);
        int mism = 0;
        for (auto& sch : schedules) { auto o = renderWith (in, fs, v, ev, sch, true); for (int i = 0; i < N; ++i) if (o[i] != ref[i]) { ++mism; break; } }
        // Typical host: changes only at block starts. Click detector: the test signal is 55 + 110 Hz only,
        // so any energy above 8 kHz in the output comes from steps / zipper noise / clicks (a smooth ramp
        // corner adds almost none). HF level = RMS over 2 ms windows after a 4th-order 8 kHz high-pass.
        // Pass: the worst window in any block-start render (32..2048) stays below
        // max(4 x the worst steady-state window of the sample-accurate render, -80 dBFS).
        // (-80 dBFS = ~70 dB below the test signal; the old 32-sample coefficient steps measured -31..-40 dBFS.)
        std::vector<float> lf (N);
        for (int i = 0; i < N; ++i) lf[i] = (float) (0.3 * std::sin (2 * kPi * 55.0 * i / fs) + 0.2 * std::sin (2 * kPi * 110.0 * i / fs));
        auto hfWindows = [&] (const std::vector<float>& x) {
            Biquad h1, h2; h1.c = h2.c = design::highPass2 (fs, 8000.0, 0.7071);
            const int w = (int) (0.002 * fs); std::vector<double> r; double acc = 0; int cnt = 0;
            for (int i = 0; i < N; ++i) { const double y = h2.process (h1.process (x[i])); acc += y * y; if (++cnt == w) { r.push_back (std::sqrt (acc / w)); acc = 0; cnt = 0; } }
            return r; };
        const auto lref = renderWith (lf, fs, v, ev, { 1 }, true);
        const auto rw = hfWindows (lref); const int w = (int) (0.002 * fs);
        double steady = 0;
        for (size_t k = 0; k <= ev.size(); ++k)
        {
            const int a = k == 0 ? (int) (0.05 * fs) : ev[k - 1].at + (int) (0.06 * fs), b = k < ev.size() ? ev[k].at : N;
            for (int j = a / w; j < b / w && j < (int) rw.size(); ++j) steady = std::max (steady, rw[(size_t) j]);
        }
        double worst = 0;
        for (int bs : { 32, 64, 128, 256, 512, 1024, 2048 })
        {
            auto o = renderWith (lf, fs, v, ev, { bs }, false);
            for (auto x : o) if (! std::isfinite (x)) { ++fails; break; }
            const auto ow = hfWindows (o);
            for (size_t j = (size_t) (0.05 * fs) / (size_t) w; j < ow.size(); ++j) worst = std::max (worst, ow[j]);
        }
        const double limit = std::max (4.0 * steady, std::pow (10.0, -80.0 / 20.0));
        const bool smooth = worst < limit;
        const double worstD2 = 20 * std::log10 (worst + 1e-30), refD2 = 20 * std::log10 (steady + 1e-30);
        if (! smooth) ++fails;
        std::printf ("fs=%6.0f cand=%d : %zu schedules bit-exact vs 1-sample reference: %s | block-start automation (32..2048): "
                     "HF(>8k) worst %.1f dBFS vs steady %.1f dBFS (limit %.1f) -> %s\n",
                     fs, cand, schedules.size(), mism ? "NO" : "YES", worstD2, refD2, 20 * std::log10 (limit), smooth ? "no clicks" : "CHECK");
        fails += mism;
    }
    std::printf ("blocksize: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}

// latency : reported latency and measured delay (impulse peak / first non-zero output sample).
// Zero latency means the output starts at the same sample as the input (no look-ahead, no oversampling).
static int cmdLatency()
{
    int fails = 0;
    for (double fs : { 44100.0, 48000.0, 96000.0 })
    for (int cand = 0; cand < kNumCandidates; ++cand)
    for (double knob : { 0.0, 1.0 })   // centre, full boost
    {
        Engine e; e.setVoicing (makeCandidate (cand)); e.setBassDb (12 * knob); e.setTrebleDb (13 * knob); e.prepare (fs);
        std::vector<float> x (4096, 0.0f); x[0] = 0.25f;
        float* ch[1] = { x.data() }; e.process (ch, 1, (int) x.size());
        int first = -1, peak = 0;
        for (int i = 0; i < (int) x.size(); ++i) { if (first < 0 && x[i] != 0.0f) first = i; if (std::abs (x[i]) > std::abs (x[peak])) peak = i; }
        std::printf ("fs=%6.0f cand=%d knobs=%s : reported %d samples, first output sample %d, impulse peak at sample %d\n",
                     fs, cand, knob > 0 ? "max " : "ctr ", e.getLatencySamples(), first, peak);
        // first == 0: no delay. The peak index is information only: an IIR shelf/peaking filter (like the
        // analog circuit it stands for) may peak a sample later because of its phase response, not a delay.
        if (e.getLatencySamples() != 0 || first != 0 || peak > 1) ++fails;
    }
    std::printf ("latency: %s\n", fails ? "FAIL" : "PASS (reported 0, output starts at sample 0 everywhere)");
    return fails ? 1 : 0;
}

// cpu : cost per host buffer size, worst case (stereo, default voicing = C4 product, BASS/TREBLE automated every
// block, 44.1 ... 192 kHz). Reports average load and the slowest single block as a fraction of that block's budget.
static int cmdCpu()
{
    for (double fs : { 44100.0, 48000.0, 96000.0, 176400.0, 192000.0 })
    for (int bs : { 32, 64, 128, 256, 512, 1024, 2048 })
    {
        Engine e; e.setVoicing (Voicing {}); e.prepare (fs);
        const int total = (int) (fs * 20); const int blocks = total / bs;
        std::vector<float> L (bs), R (bs); std::mt19937 rng (1); std::normal_distribution<float> nd (0, 0.3f);
        double sum = 0; std::vector<double> times; times.reserve (blocks);
        for (int k = 0; k < blocks; ++k)
        {
            for (int i = 0; i < bs; ++i) { L[i] = nd (rng); R[i] = nd (rng); }
            e.setBassDb (12 * std::sin (k * 0.37)); e.setTrebleDb (13 * std::cos (k * 0.29)); e.setVolumeDb (6 * std::sin (k * 0.11));
            e.setGainDb (12 * std::sin (k * 0.23));
            float* ch[2] = { L.data(), R.data() };
            auto t0 = std::chrono::steady_clock::now(); e.process (ch, 2, bs);
            double dt = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count();
            sum += dt; if (k > 10) times.push_back (dt);
        }
        std::sort (times.begin(), times.end());
        const double budget = bs / fs;
        auto pct = [&] (double q) { return 100.0 * times[(size_t) (q * (times.size() - 1))] / budget; };
        std::printf ("fs=%6.0f buffer=%5d : average %.2f %% | per-block time as %% of its %.3f ms budget: median %.2f, 99.9th %.2f, max %.1f\n",
                     fs, bs, 100.0 * sum / (blocks * budget), budget * 1000.0, pct (0.5), pct (0.999), 100.0 * times.back() / budget);
    }
    return 0;
}

int main (int argc, char** argv)
{
    if (argc < 2) { std::fprintf (stderr, "usage: fr|process|bench|stress|bypass|ceiling|gainramp|blocksize|latency|cpu\n"); return 2; }
    std::string c = argv[1];
    if (c == "fr" && argc >= 5) return cmdFr (argc, argv);
    if (c == "process" && argc >= 6) return cmdProcess (argc, argv);
    if (c == "bench") return cmdBench();
    if (c == "stress") return cmdStress();
    if (c == "bypass") return cmdBypass();
    if (c == "ceiling") return cmdCeiling();
    if (c == "gainramp") return cmdGainRamp();
    if (c == "blocksize") return cmdBlocksize();
    if (c == "latency") return cmdLatency();
    if (c == "cpu") return cmdCpu();
    return 2;
}

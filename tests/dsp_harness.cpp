// Offline measurement / stress harness for the SR-ACTIVE DSP core (no JUCE needed).
// Build: g++ -O2 -std=c++17 -I Source tests/dsp_harness.cpp -o build/dsp_harness
#include "dsp/SRActiveDSP.h"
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

// stress : NaN/Inf/huge input, denormal tails, fast automation, rate changes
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
            e.setBassDb (ud (rng) * 12); e.setTrebleDb (ud (rng) * 13);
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

// bypass : verifies bit-exact bypass after crossfade and click-free transitions
static int cmdBypass()
{
    Engine e; e.setBassDb (12); e.setTrebleDb (13); e.prepare (48000.0);
    std::vector<float> in (48000), out;
    for (int i = 0; i < 48000; ++i) in[i] = 0.5f * (float) std::sin (2 * kPi * 41.2 * i / 48000.0);
    out = in;
    float* ch[1] = { out.data() };
    e.process (ch, 1, 12000);
    e.setBypassed (true);
    float* ch2[1] = { out.data() + 12000 }; e.process (ch2, 1, 36000);
    int mismatches = 0; for (int i = 24000; i < 48000; ++i) if (out[i] != in[i]) ++mismatches;
    double maxStep = 0; for (int i = 11000; i < 14000; ++i) maxStep = std::max (maxStep, (double) std::abs (out[i] - out[i - 1]));
    double refStep = 0; for (int i = 1000; i < 11000; ++i) refStep = std::max (refStep, (double) std::abs (out[i] - out[i - 1]));
    std::printf ("bypass: bit-exact after fade: %s (%d mismatches); max sample step in fade %.5f vs steady %.5f -> %s\n",
                 mismatches ? "NO" : "YES", mismatches, maxStep, refStep, maxStep <= refStep * 1.5 ? "click-free" : "CHECK");
    return mismatches ? 1 : 0;
}

int main (int argc, char** argv)
{
    if (argc < 2) { std::fprintf (stderr, "usage: fr|process|bench|stress|bypass\n"); return 2; }
    std::string c = argv[1];
    if (c == "fr" && argc >= 5) return cmdFr (argc, argv);
    if (c == "process" && argc >= 6) return cmdProcess (argc, argv);
    if (c == "bench") return cmdBench();
    if (c == "stress") return cmdStress();
    if (c == "bypass") return cmdBypass();
    return 2;
}

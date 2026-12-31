// SR-ACTIVE — Vintage Bass Preamp
// Core DSP. Header-only, no JUCE dependency, so the exact same code is used by the
// plugin and by the offline measurement harness (tests/dsp_harness.cpp).
//
// Copyright (c) SR-AUDIO. All rights reserved.
//
// This is an original design. It takes the published nominal figures of a class of
// vintage onboard bass preamps as targets (BASS ±12 dB @ 50 Hz, TREBLE ±13 dB @ 6 kHz,
// a mid cut around 500 Hz). It is not a circuit model of any commercial product.
// See docs/DSP_Design_JA.md.
#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>

namespace sractive
{
static constexpr double kPi = 3.14159265358979323846;

inline double dbToGain (double db) noexcept { return std::pow (10.0, db / 20.0); }
inline double gainToDb (double g) noexcept  { return 20.0 * std::log10 (std::max (g, 1.0e-12)); }

//==============================================================================
/** Normalised biquad coefficients (a0 == 1). A first-order section is b2 = a2 = 0. */
struct BiquadCoeffs
{
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;

    std::complex<double> responseAt (double freqHz, double fs) const noexcept
    {
        const auto w  = 2.0 * kPi * freqHz / fs;
        const auto z1 = std::polar (1.0, -w);
        const auto z2 = z1 * z1;
        return (b0 + b1 * z1 + b2 * z2) / (1.0 + a1 * z1 + a2 * z2);
    }
    double magnitudeAt (double freqHz, double fs) const noexcept { return std::abs (responseAt (freqHz, fs)); }
};

/** Transposed direct form II, double precision. Safe for slow coefficient modulation. */
struct Biquad
{
    BiquadCoeffs c;
    double s1 = 0, s2 = 0;

    void reset() noexcept { s1 = s2 = 0; }

    inline double process (double x) noexcept
    {
        const double y = c.b0 * x + s1;
        s1 = c.b1 * x - c.a1 * y + s2;
        s2 = c.b2 * x - c.a2 * y;
        return y;
    }

    void flushDenormals() noexcept
    {
        if (std::abs (s1) < 1.0e-25) s1 = 0;
        if (std::abs (s2) < 1.0e-25) s2 = 0;
    }
};

//==============================================================================
namespace design
{
    // ---- RBJ cookbook (Prototype A) ----------------------------------------
    inline BiquadCoeffs rbjLowShelf (double fs, double f0, double slope, double gainDb)
    {
        const double A = std::pow (10.0, gainDb / 40.0), w = 2 * kPi * f0 / fs;
        const double cw = std::cos (w), sw = std::sin (w);
        const double alpha = sw / 2 * std::sqrt ((A + 1 / A) * (1 / slope - 1) + 2);
        const double sa = 2 * std::sqrt (A) * alpha;
        const double a0 = (A + 1) + (A - 1) * cw + sa;
        return { A * ((A + 1) - (A - 1) * cw + sa) / a0, 2 * A * ((A - 1) - (A + 1) * cw) / a0,
                 A * ((A + 1) - (A - 1) * cw - sa) / a0, -2 * ((A - 1) + (A + 1) * cw) / a0,
                 ((A + 1) + (A - 1) * cw - sa) / a0 };
    }

    inline BiquadCoeffs rbjHighShelf (double fs, double f0, double slope, double gainDb)
    {
        const double A = std::pow (10.0, gainDb / 40.0), w = 2 * kPi * f0 / fs;
        const double cw = std::cos (w), sw = std::sin (w);
        const double alpha = sw / 2 * std::sqrt ((A + 1 / A) * (1 / slope - 1) + 2);
        const double sa = 2 * std::sqrt (A) * alpha;
        const double a0 = (A + 1) - (A - 1) * cw + sa;
        return { A * ((A + 1) + (A - 1) * cw + sa) / a0, -2 * A * ((A - 1) + (A + 1) * cw) / a0,
                 A * ((A + 1) + (A - 1) * cw - sa) / a0, 2 * ((A - 1) - (A + 1) * cw) / a0,
                 ((A + 1) - (A - 1) * cw - sa) / a0 };
    }

    /** Peaking EQ with frequency-prewarped bandwidth (matches the analog prototype at f0). */
    inline BiquadCoeffs peaking (double fs, double f0, double q, double gainDb)
    {
        const double A = std::pow (10.0, gainDb / 40.0), w = 2 * kPi * f0 / fs;
        const double cw = std::cos (w), alpha = std::sin (w) / (2 * q);
        const double a0 = 1 + alpha / A;
        return { (1 + alpha * A) / a0, -2 * cw / a0, (1 - alpha * A) / a0, -2 * cw / a0, (1 - alpha / A) / a0 };
    }

    // ---- Analog prototypes + bilinear transform (Prototype B) ---------------
    /** 1st-order analog low shelf  H(s') = (s' + sqrt(P)) / (s' + 1/sqrt(P)),  s' = s/wc.
        |H| = P at DC, 1 at HF, sqrt(P) at fc. Bilinear, prewarped at fc. */
    inline BiquadCoeffs analogLowShelf1 (double fs, double fc, double plateauDb)
    {
        const double rp = std::pow (10.0, plateauDb / 40.0);       // sqrt(P)
        const double K  = 1.0 / std::tan (kPi * std::min (fc, 0.49 * fs) / fs);
        const double a0 = K + 1.0 / rp;
        return { (K + rp) / a0, (rp - K) / a0, 0.0, (1.0 / rp - K) / a0, 0.0 };
    }

    /** 2nd-order analog high shelf, bilinear prewarped at fc.  A = sqrt(P):
        H(s') = A (A s'^2 + sqrt(A)/Q s' + 1) / (s'^2 + sqrt(A)/Q s' + A)   ->  1 at DC, P at HF. */
    inline BiquadCoeffs analogHighShelf2 (double fs, double fc, double q, double plateauDb)
    {
        const double A  = std::pow (10.0, plateauDb / 40.0);
        const double K  = 1.0 / std::tan (kPi * std::min (fc, 0.45 * fs) / fs);
        const double K2 = K * K, sA = std::sqrt (A);
        // numerator  A*(A K^2 (1-z)^2 + sA/Q K (1-z)(1+z) + (1+z)^2)
        const double nb0 = A * (A * K2 + sA / q * K + 1), nb1 = A * (2 - 2 * A * K2), nb2 = A * (A * K2 - sA / q * K + 1);
        const double da0 = K2 + sA / q * K + A, da1 = 2 * A - 2 * K2, da2 = K2 - sA / q * K + A;
        return { nb0 / da0, nb1 / da0, nb2 / da0, da1 / da0, da2 / da0 };
    }

    /** 2nd-order Butterworth-ish high-pass (subsonic / DC protection). */
    inline BiquadCoeffs highPass2 (double fs, double fc, double q)
    {
        const double w = 2 * kPi * fc / fs, cw = std::cos (w), alpha = std::sin (w) / (2 * q);
        const double a0 = 1 + alpha;
        return { (1 + cw) / 2 / a0, -(1 + cw) / a0, (1 + cw) / 2 / a0, -2 * cw / a0, (1 - alpha) / a0 };
    }

    /** Find the shelf plateau (dB) so the *digital* response hits targetDb exactly at fTarget.
        The response at fTarget is monotonic in the plateau, so bisection is robust.
        Real-time safe (no allocation), ~30 coefficient evaluations. */
    template <typename DesignFn>
    inline BiquadCoeffs solveShelf (DesignFn&& designFn, double fs, double fTarget, double targetDb)
    {
        if (std::abs (targetDb) < 1.0e-6)
            return {};
        double lo = 0.0, hi = targetDb * 3.0;          // same sign as targetDb
        for (int i = 0; i < 26; ++i)
        {
            const double mid = 0.5 * (lo + hi);
            const double got = gainToDb (designFn (mid).magnitudeAt (fTarget, fs));
            if (std::abs (got) < std::abs (targetDb)) lo = mid; else hi = mid;
        }
        return designFn (0.5 * (lo + hi));
    }
} // namespace design

//==============================================================================
/** Control smoother: a linear ramp followed by a one-pole stage (time constant = ramp / 8).
    The one-pole stage keeps the slope continuous where a ramp starts or stops, so no corner
    (which a large treble boost would turn into an audible tick) is ever produced.
    Fully deterministic; lands exactly on the target (snap below 1e-9), so BYPASS stays bit-exact. */
struct Smoother
{
    double current = 0, target = 0, step = 0;   // current = smoothed output
    double ramp = 0;                            // linear stage
    int remaining = 0, rampLen = 1;
    double k1 = 1.0, kN = 1.0;                  // one-pole coefficients for 1 sample / controlStep samples
    int controlStep = 32;
    bool settling = false;                      // one-pole stage still moving

    void setRampLength (int samples, int controlStepSamples = 32) noexcept
    {
        rampLen = std::max (1, samples); controlStep = std::max (1, controlStepSamples);
        const double tau = std::max (1.0, rampLen / 8.0);
        k1 = 1.0 - std::exp (-1.0 / tau);
        kN = 1.0 - std::exp (-(double) controlStep / tau);
    }
    void snap (double v) noexcept { current = target = ramp = v; remaining = 0; settling = false; }
    void setTarget (double v) noexcept
    {
        if (std::abs (v - target) < 1.0e-12) return;
        target = v; remaining = rampLen; step = (target - ramp) / rampLen; settling = true;
    }
    bool isSmoothing() const noexcept { return remaining > 0 || settling; }
    /** Advance n samples (n = 1 per sample, or n = controlStep at control rate). */
    double skip (int n) noexcept
    {
        if (remaining > 0)
        {
            if (n >= remaining) { ramp = target; remaining = 0; }
            else                { ramp += step * n; remaining -= n; }
        }
        if (settling)
        {
            current += (ramp - current) * (n == 1 ? k1 : (n == controlStep ? kN : 1.0 - std::pow (1.0 - k1, n)));
            if (remaining == 0 && std::abs (current - target) < 1.0e-9) { current = target; settling = false; }
        }
        return current;
    }
};

//==============================================================================
/** Level reference ("analog calibration") — see docs/DSP_Design_JA.md §6.
    0 dBFS peak  <->  1.0 V peak at the preamp input (a hot passive / typical active bass).
    The output stage is modelled on a virtual 9 V single-supply op-amp stage biased at
    mid-rail: the usable swing is asymmetric (the positive side compresses earlier). */
struct LevelReference
{
    static constexpr double voltsPerFullScale = 1.0;   // 0 dBFS = 1 Vpk
    static constexpr double stageGainDb       = 3.0;   // nominal +3 dB stage gain (applied then removed)
    static constexpr double railPos           = 3.0;   // V, positive soft limit
    static constexpr double railNeg           = 4.5;   // V, negative soft limit (asymmetry -> even harmonics)
    static constexpr double knee              = 2.5;   // softness exponent (higher = cleaner until closer to the rail)
};

/** Asymmetric soft saturator:  f(v) = v / (1 + |v/r|^p)^(1/p),  r = railPos (v>0) / railNeg (v<0).
    Smooth everywhere (no knee edge), distortion rises gradually with level (≈ +15 dB THD per +6 dB),
    harmonic series decays fast (H7+ < -60 dB until heavy overload).
    The saturated signal itself passes a 1st-order 2 Hz DC blocker (the asymmetric curve creates DC).
    At 2 Hz the blocker costs -0.04 dB at 21.8 Hz (Drop F) and nothing audible above; the 5 Hz
    subsonic filter in front of it already defines the low end. */
struct Saturator
{
    double baseScale = 1, inScale = 1, outScale = 1, driveDb = 0;
    double dcR = 0.9997, dcX1 = 0, dcY1 = 0;   // DC blocker on the saturated signal (1st order, 2 Hz)

    void prepare (double fs)
    {
        baseScale = LevelReference::voltsPerFullScale * dbToGain (LevelReference::stageGainDb);
        setDrive (driveDb);
        dcR = std::exp (-2.0 * kPi * dcHz / fs);
        reset();
    }
    static constexpr double dcHz = 2.0;
    void reset() noexcept { dcX1 = dcY1 = 0; }
    /** Drive pushes the signal harder into the curve; the residual is scaled back, so the
        small-signal gain stays 1 and only the harmonic content grows ("denser", not louder). */
    void setDrive (double db) noexcept { driveDb = db; inScale = baseScale * dbToGain (db); outScale = 1.0 / inScale; }

    static inline double shape (double v) noexcept
    {
        static_assert (LevelReference::knee > 2.499 && LevelReference::knee < 2.501, "series below assumes p = 2.5");
        const double r = v >= 0 ? LevelReference::railPos : LevelReference::railNeg;
        const double u = std::abs (v) / r;
        const double x = u * u * std::sqrt (u);                     // u^2.5
        // (1 + x)^(-1/p): 3-term binomial series for small x (error < 1e-6), pow() otherwise
        const double g = x < 0.05 ? 1.0 - x * (0.4 - x * (0.28 - x * 0.224))
                                  : std::pow (1.0 + x, -1.0 / LevelReference::knee);
        return v * g;
    }

    inline double process (double x) noexcept
    {
        const double v = x * inScale;
        const double s = x + (shape (v) - v) * outScale;   // saturated signal (unity small-signal gain)
        const double y = s - dcX1 + dcR * dcY1;
        dcX1 = s; dcY1 = y;
        if (std::abs (dcY1) < 1.0e-25) dcY1 = 0;
        return y;
    }
};

/** Output soft ceiling, last stage of the processed (wet) path: after VOLUME, before the BYPASS crossfade.
    Bit-exact below the threshold T = -1.5 dBFS; above it a tanh knee approaches C = -0.1 dBFS:
        |y| > T :  T + (C - T) * tanh ((|y| - T) / (C - T))
    Continuous with slope 1 at T, never reaches C, no look-ahead (0 latency). */
struct SoftCeiling
{
    static constexpr double thresholdDb = -1.5, ceilingDb = -0.1;
    static double threshold() noexcept { return dbToGain (thresholdDb); }
    static double ceiling() noexcept   { return dbToGain (ceilingDb); }
    double T = 0.8413951416451951, W = 0.1471363896740737;   // set by prepare(); W = C - T
    void prepare() noexcept { T = threshold(); W = ceiling() - T; }
    inline double process (double y) const noexcept
    {
        const double a = std::abs (y);
        if (a <= T) return y;
        const double o = T + W * std::tanh ((a - T) / W);
        return y < 0 ? -o : o;
    }
};

//==============================================================================
enum class Prototype : int { A_BasicEQ = 0, B_Interactive = 1 };

/** Fixed voicing constants. Not exposed as host parameters and not stored in presets;
    the defaults below are the release voicing (S3). */
struct Voicing
{
    Prototype proto     = Prototype::A_BasicEQ;
    double midDepthDb   = -11.0;  // internal 500 Hz cut
    double midQ         = 1.45;
    bool   saturation   = true;

    // shelf placement and strength
    double bassF0       = 250.0;  // Prototype A low-shelf corner (Hz); the BASS value is rated at 50 Hz
    double bassSlope    = 0.6;    // RBJ shelf slope S (lower = wider, gentler transition)
    double trebleF0     = 1600.0; // Prototype A high-shelf corner (Hz); the TREBLE value is rated at 6 kHz
    double trebleSlope  = 0.6;
    double knobScale    = 1.6;    // max boost/cut multiplier (1.0 = ±12 dB @50 Hz / ±13 dB @6 kHz; 1.6 = ±19.2 / ±20.8)
    double knobCenter   = 0.0;    // extra knob law, DEV/harness only: n (1 + c (1 - |n|)), n = value / max.
                                  // Release builds put the curve in the parameter range instead.
    double driveDb      = 17.0;   // extra drive into the saturator (small-signal gain unchanged)
    double bassOffsetDb   = 4.0;  // fixed boost at 12 o'clock, added to the BASS / TREBLE knob (dB)
    double trebleOffsetDb = 3.25;
    bool   satBeforeTreble = true; // keeps treble boost out of the saturator: 20-35 dB less aliasing, no oversampling
};

/** BASS/TREBLE knob curve: dB = max * n (1 + c (1 - |n|)), n = rotation -1..+1.
    Lives in the parameter range (Parameters.cpp); 25 % rotation gives 65 % of the maximum. */
inline constexpr double kToneKnobCurve = 0.6;

/** Voicing table. S3 ships; the rest are kept for DEV and comparison builds. */
inline constexpr int kNumCandidates = 8;
inline Voicing makeCandidate (int index, Voicing v = {}) noexcept
{
    struct C { double bf, bs, tf, ts, scale, center, drive, mid, midQ, bOff, tOff; };
    static constexpr C table[kNumCandidates] = {
        { 100.0, 0.8, 4000.0, 0.8, 1.00, 0.0,  0.0,  -9.0, 2.0, 0.0, 0.0 },   // V1: first version
        { 160.0, 0.7, 2500.0, 0.7, 1.00, 0.0,  6.0,  -9.0, 2.0, 0.0, 0.0 },   // C1: wider bands, drive +6
        { 200.0, 0.6, 2000.0, 0.6, 1.25, 0.0,  9.0,  -9.0, 2.0, 0.0, 0.0 },   // C2: x1.25 (+-15 / +-16.3 dB), drive +9
        { 250.0, 0.6, 1800.0, 0.6, 1.50, 0.0, 12.0,  -9.0, 2.0, 0.0, 0.0 },   // C3: x1.5  (+-18 / +-19.5 dB), drive +12
        { 250.0, 0.6, 1600.0, 0.6, 1.60, 0.0, 12.0,  -9.0, 2.0, 0.0, 0.0 },   // C4: x1.6  (+-19.2 / +-20.8 dB), drive +12 (release until 2026-12-31)
        { 250.0, 0.6, 1600.0, 0.6, 1.60, 0.0, 16.0, -10.0, 1.6, 3.0, 2.5 },   // S1: C4 with built-in smile (+3 / +2.5 dB), drive +16
        { 250.0, 0.6, 1600.0, 0.6, 1.60, 0.0, 18.0, -12.0, 1.3, 5.0, 4.0 },   // S2: stronger smile (+5 / +4 dB), wider mid cut, drive +18
        { 250.0, 0.6, 1600.0, 0.6, 1.60, 0.0, 17.0, -11.0, 1.45, 4.0, 3.25 }, // S3: halfway between S1 and S2 (release)
    };
    const auto& c = table[std::max (0, std::min (index, kNumCandidates - 1))];
    v.bassF0 = c.bf; v.bassSlope = c.bs; v.trebleF0 = c.tf; v.trebleSlope = c.ts;
    v.knobScale = c.scale; v.knobCenter = c.center; v.driveDb = c.drive; v.midDepthDb = c.mid;
    v.midQ = c.midQ; v.bassOffsetDb = c.bOff; v.trebleOffsetDb = c.tOff;
    v.satBeforeTreble = index > 0;   // V1 keeps its original order
    return v;
}

#ifndef SR_ACTIVE_VOICING_INDEX
 #define SR_ACTIVE_VOICING_INDEX 7   // S3; override with -DSR_ACTIVE_VOICING=...
#endif
#ifndef SR_ACTIVE_PRODUCT_VOICING_INDEX
 #define SR_ACTIVE_PRODUCT_VOICING_INDEX 7
#endif
/** Voicing of this (non-DEV) build. */
inline Voicing buildVoicing() noexcept { return makeCandidate (SR_ACTIVE_VOICING_INDEX); }

/** Knob value (dB, as shown on the knob, ±nominal) -> effective section gain (dB). */
inline double applyKnobLaw (double knobDb, double nominalMax, const Voicing& v) noexcept
{
    const double n = std::max (-1.0, std::min (1.0, knobDb / nominalMax));
    return nominalMax * v.knobScale * n * (1.0 + v.knobCenter * (1.0 - std::abs (n)));
}

/** Pure function: compute the four tone sections for a given setting.
    Used by the engine (control rate) and by the measurement harness. */
struct ToneSections
{
    BiquadCoeffs bass, mid, treble, subsonic;

    static ToneSections compute (double fs, double bassDb, double trebleDb, const Voicing& v)
    {
        ToneSections t;
        bassDb   = applyKnobLaw (bassDb, 12.0, v) + v.bassOffsetDb;
        trebleDb = applyKnobLaw (trebleDb, 13.0, v) + v.trebleOffsetDb;
        t.subsonic = design::highPass2 (fs, 5.0, 0.6);

        if (v.proto == Prototype::A_BasicEQ)
        {
            // Prototype A: independent shelves + fixed peaking cut. Shelf gain solved so that the
            // published nominal point (50 Hz / 6 kHz) shows exactly the knob value.
            t.bass   = design::solveShelf ([&] (double g) { return design::rbjLowShelf (fs, v.bassF0, v.bassSlope, g); }, fs, 50.0, bassDb);
            t.treble = design::solveShelf ([&] (double g) { return design::rbjHighShelf (fs, v.trebleF0, v.trebleSlope, g); }, fs, 6000.0, trebleDb);
            t.mid    = design::peaking (fs, 500.0, v.midQ, v.midDepthDb);
            return t;
        }

        // Prototype B: interactive tone stack (original SR-ACTIVE voicing).
        const double b = bassDb / (12.0 * v.knobScale), tr = trebleDb / (13.0 * v.knobScale);         // normalised -1..+1
        const double bp = std::max (0.0, b), bn = std::max (0.0, -b);
        const double tp = std::max (0.0, tr), tn = std::max (0.0, -tr);

        // (1) Gain-dependent turnover: boosts open up wider (warm / airy), cuts stay narrower
        //     so a bass cut does not hollow out the low-mids and a treble cut keeps the attack.
        // (2) Shared-node loading: a treble cut lowers the bass turnover slightly and a bass cut
        //     raises the treble turnover (the two sections "pull" on each other).
        const double fBass   = 125.0 * std::pow (2.0, 0.45 * bp - 0.40 * bn - 0.20 * tn + 0.10 * tp);
        const double fTreble = 2800.0 * std::pow (2.0, -0.35 * tp + 0.40 * tn + 0.20 * bn - 0.10 * bp);

        // (3) Mid interaction: boosting either end deepens the 500 Hz scoop ("smile" gets deeper),
        //     cutting either end relaxes it. Bass boost pushes the notch up, treble boost pulls it down.
        double depth = v.midDepthDb * (1.0 + 0.55 * (bp + tp) - 0.35 * (bn + tn));
        depth = std::min (0.0, std::max (depth, -18.0));
        const double fMid = 500.0 * std::pow (2.0, 0.18 * bp - 0.15 * tp + 0.08 * tn - 0.08 * bn);
        const double qMid = v.midQ * (1.0 + 0.15 * (bp + tp));

        t.bass   = design::solveShelf ([&] (double g) { return design::analogLowShelf1 (fs, fBass, g); }, fs, 50.0, bassDb);
        t.treble = design::solveShelf ([&] (double g) { return design::analogHighShelf2 (fs, fTreble, 0.62, g); }, fs, 6000.0, trebleDb);
        t.mid    = design::peaking (fs, fMid, qMid, depth);
        return t;
    }
};

//==============================================================================
/** Share of the input GAIN taken back at the output (0 = none, 1 = level-neutral). See DSP_Design §14. */
inline constexpr double kGainCompensation = 0.5;

/** The SR-ACTIVE engine, up to 2 channels, zero latency. */
class Engine
{
public:
    static constexpr int maxChannels = 2;
    static constexpr int controlInterval = 32;  // samples between coefficient updates while smoothing

    void prepare (double sampleRate)
    {
        // A host may call prepare with 0 / NaN / nonsense before it knows the rate: fall back to 48 kHz.
        fs = (std::isfinite (sampleRate) && sampleRate >= 8000.0 && sampleRate <= 1536000.0) ? sampleRate : 48000.0;
        ceiling.prepare();
        bassS.setRampLength ((int) (0.040 * fs), controlInterval);
        trebleS.setRampLength ((int) (0.040 * fs), controlInterval);
        volumeS.setRampLength ((int) (0.030 * fs));
        inputS.setRampLength ((int) (0.030 * fs));
        outputS.setRampLength ((int) (0.030 * fs));
        gainS.setRampLength ((int) (0.030 * fs));
        bypassS.setRampLength ((int) (0.020 * fs));
        for (auto& s : sat) { s.prepare (fs); s.setDrive (voicing.driveDb); }
        reset();
    }

    /** Clears all audio state (filters, DC blocker) and lands every smoother on its target, so the
        next block starts as if the current settings had always been active (host transport jumps). */
    void reset() noexcept
    {
        bassS.snap (bassTarget); trebleS.snap (trebleTarget);
        volumeS.snap (volumeGainTarget); bypassS.snap (bypassTarget);
        inputS.snap (inputTarget); outputS.snap (outputTarget);
        gainS.snap (gainDbTarget); updateGainFactors();
        samplesToNextControl = 0;
        coefRampLeft = 0;
        updateCoefficients();
        for (int c = 0; c < maxChannels; ++c)
        {
            for (auto& f : filt[c]) f.reset();
            sat[c].reset();
        }
    }
    double getSampleRate() const noexcept { return fs; }

    // ---- parameter input (call from audio thread before process) ----------
    void setBassDb (double v) noexcept      { bassTarget = v; bassS.setTarget (v); }
    void setTrebleDb (double v) noexcept    { trebleTarget = v; trebleS.setTarget (v); }
    void setVolumeDb (double v) noexcept    { volumeGainTarget = v <= -99.0 ? 0.0 : dbToGain (v); volumeS.setTarget (volumeGainTarget); }
    /** INPUT / OUTPUT trims (dB): first and last gain of the processed path. BYPASS skips them. */
    void setInputDb (double v) noexcept     { inputTarget = dbToGain (v); inputS.setTarget (inputTarget); }
    void setOutputDb (double v) noexcept    { outputTarget = dbToGain (v); outputS.setTarget (outputTarget); }
    /** Input GAIN (dB) in front of the whole processed path. The output is compensated by
        -gainCompensation x GAIN dB after the saturator (exactly 1.0 at 0 dB: bit-identical to no GAIN). */
    void setGainDb (double v) noexcept
    {
        gainDbTarget = std::abs (v) < 1.0e-9 ? 0.0 : v;
        gainS.setTarget (gainDbTarget);
    }
    /** Current (smoothed) GAIN in dB and the two factors derived from it (test access). */
    double getCurrentGainDb() const noexcept { return gainS.current; }
    double getCurrentGainFactor() const noexcept { return gainIn * gainComp; }
    void setGainCompensation (double k) noexcept { gainCompensation = k; updateGainFactors(); }   // harness / measurement only
    void setBypassed (bool b) noexcept      { bypassTarget = b ? 1.0 : 0.0; bypassS.setTarget (bypassTarget); }
    void setVoicing (const Voicing& v) noexcept
    {
        auto ne = [] (double a, double b) { return std::abs (a - b) > 1.0e-9; };
        const bool changed = v.proto != voicing.proto || ne (v.midDepthDb, voicing.midDepthDb)
                          || ne (v.midQ, voicing.midQ) || v.saturation != voicing.saturation
                          || ne (v.bassF0, voicing.bassF0) || ne (v.bassSlope, voicing.bassSlope)
                          || ne (v.trebleF0, voicing.trebleF0) || ne (v.trebleSlope, voicing.trebleSlope)
                          || ne (v.knobScale, voicing.knobScale) || ne (v.knobCenter, voicing.knobCenter)
                          || ne (v.bassOffsetDb, voicing.bassOffsetDb) || ne (v.trebleOffsetDb, voicing.trebleOffsetDb);
        if (ne (v.driveDb, voicing.driveDb))
            for (auto& s : sat) s.setDrive (v.driveDb);
        voicing = v;
        if (changed) coeffDirty = true;
    }
    const Voicing& getVoicing() const noexcept { return voicing; }

    /** Process in place. Returns nothing; peak levels are available afterwards. */
    void process (float* const* channels, int numChannels, int numSamples) noexcept
    {
        numChannels = std::min (numChannels, maxChannels);
        inPeak = outPeak = ceilPeak = 0.0f;

        // Control-rate work (coefficient updates while BASS/TREBLE glide, denormal flush) runs on a
        // fixed grid of controlInterval samples counted continuously across blocks, so the output
        // does not depend on how the host splits the stream into buffers (1 sample ... any size).
        int pos = 0;
        while (pos < numSamples)
        {
            if (samplesToNextControl == 0)
            {
                if (bassS.isSmoothing() || trebleS.isSmoothing() || coeffDirty)
                {
                    bassS.skip (controlInterval); trebleS.skip (controlInterval);
                    startCoefficientRamp();   // glide to the new coefficients sample by sample (no zipper steps)
                }
                for (int c = 0; c < maxChannels; ++c)
                    for (auto& f : filt[c]) f.flushDenormals();
                samplesToNextControl = controlInterval;
            }
            const int n = std::min (samplesToNextControl, numSamples - pos);

            for (int i = 0; i < n; ++i)
            {
                if (coefRampLeft > 0) stepCoefficientRamp();
                volumeS.skip (1); bypassS.skip (1); inputS.skip (1); outputS.skip (1);
                if (gainS.isSmoothing()) { gainS.skip (1); updateGainFactors(); }
                const double vol = volumeS.current, gin = gainIn, comp = gainComp;
                const double trimIn = inputS.current, trimOut = outputS.current;
                const double wet = 1.0 - bypassS.current;   // equal-gain crossfade (paths are phase-coherent at LF)

                for (int c = 0; c < numChannels; ++c)
                {
                    float& sample = channels[c][pos + i];
                    const float raw = sample;
                    double x = raw;
                    if (! std::isfinite (x)) x = 0.0;                 // abnormal input guard (processed path only)
                    x = std::max (-64.0, std::min (64.0, x));       // +36 dBFS hard guard (processed path only)
                    // IN LED: level after the INPUT trim; fully bypassed, the raw input.
                    const double xin = x * trimIn;
                    inPeak = std::max (inPeak, (float) std::abs (wet > 0.0 ? xin : x));

                    // The processing path keeps running while bypassed (filter / saturator states stay
                    // current), so leaving BYPASS has no stale-state transient.
                    auto* f = filt[c];
                    double y = f[0].process (xin * gin);   // INPUT, GAIN, then subsonic
                    y = f[1].process (y);          // bass
                    y = f[2].process (y);          // mid
                    if (voicing.saturation && voicing.satBeforeTreble) y = sat[c].process (y);
                    y = f[3].process (y);          // treble
                    if (voicing.saturation && ! voicing.satBeforeTreble) y = sat[c].process (y);
                    y = y * vol;
                    y = y * comp;                  // GAIN loudness compensation (1.0 at GAIN 0 dB)
                    y = y * trimOut;               // OUTPUT, still in front of the ceiling
                    if (! std::isfinite (y)) { y = 0.0; resetChannel (c); }   // wet-side guard, before any mixing
                    if (wet > 0.0) ceilPeak = std::max (ceilPeak, (float) std::abs (y));   // OUT LED red: ceiling engaged
                    y = ceiling.process (y);

                    if (wet <= 0.0)
                    {
                        sample = raw;              // fully bypassed: the untouched input, bit-exact (any value)
                        if (std::isfinite (raw)) outPeak = std::max (outPeak, std::abs (raw));
                        continue;
                    }
                    if (wet < 1.0)
                        y = wet * y + (1.0 - wet) * x;   // crossfade uses the sanitised input
                    outPeak = std::max (outPeak, (float) std::abs (y));   // OUT LED level: final output
                    sample = (float) y;
                }
            }
            pos += n;
            samplesToNextControl -= n;
        }
    }

    /** Peak after the INPUT trim (the raw input while fully bypassed). */
    float getLastInputPeak() const noexcept  { return inPeak; }
    /** Peak of the final output (after the soft ceiling; the raw input while fully bypassed). */
    float getLastOutputPeak() const noexcept { return outPeak; }
    /** Peak of the processed signal BEFORE the soft ceiling (0 while fully bypassed). Above
        SoftCeiling::threshold() the ceiling was working: the OUT LED turns red. */
    float getLastCeilingPeak() const noexcept { return ceilPeak; }
    bool  ceilingEngaged() const noexcept { return ceilPeak > (float) SoftCeiling::threshold(); }
    int   getLatencySamples() const noexcept { return 0; }

private:
    /** GAIN is smoothed as ONE value in dB; the input factor and the compensation are both derived from
        it, so the total gain (1 - k) * GAIN dB moves monotonically (no overshoot while it glides).
        At exactly 0 dB both factors are exactly 1.0 (bit-identical to no GAIN). */
    void updateGainFactors() noexcept
    {
        const double g = gainS.current;
        if (! (std::abs (g) > 0.0)) { gainIn = gainComp = 1.0; return; }   // exactly 0 dB (the smoother snaps to it)
        gainIn   = dbToGain (g);
        gainComp = dbToGain (-gainCompensation * g);
    }

    void resetChannel (int c) noexcept { for (auto& f : filt[c]) f.reset(); sat[c].reset(); }

    /** Linear per-sample interpolation from the current to the newly designed coefficients over one
        control interval. The interpolated sections stay stable (both ends are stable, steps are tiny
        and the glide is slow), and the output stays block-size independent (same fixed grid). */
    void startCoefficientRamp() noexcept
    {
        const auto t = ToneSections::compute (fs, bassS.current, trebleS.current, voicing);
        const BiquadCoeffs* tc[4] = { &t.subsonic, &t.bass, &t.mid, &t.treble };
        const double k = 1.0 / controlInterval;
        for (int s = 0; s < 4; ++s)
        {
            const auto& a = filt[0][s].c; const auto& b = *tc[s];
            coefTarget[s] = b;
            coefStep[s] = { (b.b0 - a.b0) * k, (b.b1 - a.b1) * k, (b.b2 - a.b2) * k, (b.a1 - a.a1) * k, (b.a2 - a.a2) * k };
        }
        coefRampLeft = controlInterval;
        coeffDirty = false;
    }

    void stepCoefficientRamp() noexcept
    {
        if (--coefRampLeft == 0)
        {
            for (int c = 0; c < maxChannels; ++c) for (int s = 0; s < 4; ++s) filt[c][s].c = coefTarget[s];   // land exactly
            return;
        }
        for (int c = 0; c < maxChannels; ++c)
            for (int s = 0; s < 4; ++s)
            {
                auto& x = filt[c][s].c; const auto& d = coefStep[s];
                x.b0 += d.b0; x.b1 += d.b1; x.b2 += d.b2; x.a1 += d.a1; x.a2 += d.a2;
            }
    }

    void updateCoefficients() noexcept
    {
        const auto t = ToneSections::compute (fs, bassS.current, trebleS.current, voicing);
        for (int c = 0; c < maxChannels; ++c)
        {
            filt[c][0].c = t.subsonic; filt[c][1].c = t.bass;
            filt[c][2].c = t.mid;      filt[c][3].c = t.treble;
        }
        coeffDirty = false;
        coefRampLeft = 0;
    }

    double fs = 48000.0;
    BiquadCoeffs coefTarget[4], coefStep[4];
    int coefRampLeft = 0;
    Voicing voicing;
    bool coeffDirty = true;
    int samplesToNextControl = 0;
    double bassTarget = 0, trebleTarget = 0, volumeGainTarget = 1, bypassTarget = 0, inputTarget = 1, outputTarget = 1;
    double gainDbTarget = 0, gainIn = 1, gainComp = 1, gainCompensation = kGainCompensation;
    Smoother bassS, trebleS, volumeS, bypassS, gainS, inputS, outputS;
    Biquad filt[maxChannels][4];
    Saturator sat[maxChannels];
    SoftCeiling ceiling;
    float inPeak = 0, outPeak = 0, ceilPeak = 0;
};

} // namespace sractive

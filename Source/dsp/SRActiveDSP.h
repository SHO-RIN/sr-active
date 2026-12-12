// SR-ACTIVE — Vintage Bass Preamp
// Core DSP. Header-only, no JUCE dependency, so the exact same code is used by the
// plugin and by the offline measurement harness (tests/dsp_harness.cpp).
//
// Copyright (c) SR-AUDIO. All rights reserved.
//
// This is an original design. It takes the published nominal figures of a class of
// vintage onboard bass preamps as targets (BASS ±12 dB @ 50 Hz, TREBLE ±13 dB @ 6 kHz,
// a mid cut around 500 Hz). It is NOT a circuit model or a reproduction of any
// commercial product. See docs/DSP_Design_JA.md.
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
/** Linear ramp smoother (control values, dB domain). */
struct Smoother
{
    double current = 0, target = 0, step = 0;
    int remaining = 0, rampLen = 1;

    void setRampLength (int samples) noexcept { rampLen = std::max (1, samples); }
    void snap (double v) noexcept { current = target = v; remaining = 0; }
    void setTarget (double v) noexcept
    {
        if (std::abs (v - target) < 1.0e-12) return;
        target = v; remaining = rampLen; step = (target - current) / rampLen;
    }
    bool isSmoothing() const noexcept { return remaining > 0; }
    /** Advance n samples at once (control-rate use). */
    double skip (int n) noexcept
    {
        if (remaining <= 0) return current;
        if (n >= remaining) { current = target; remaining = 0; }
        else                { current += step * n; remaining -= n; }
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
    Only the nonlinear residual (f(v) - v) is DC-blocked, so the clean path keeps its full
    low-frequency response (Drop-F safe) and the output has no DC offset. */
struct Saturator
{
    double inScale = 1, outScale = 1;
    double dcR = 0.9993, dcX1 = 0, dcY1 = 0;   // residual DC blocker (1st order, ~5 Hz)

    void prepare (double fs)
    {
        inScale  = LevelReference::voltsPerFullScale * dbToGain (LevelReference::stageGainDb);
        outScale = 1.0 / inScale;
        dcR = std::exp (-2.0 * kPi * 5.0 / fs);
        reset();
    }
    void reset() noexcept { dcX1 = dcY1 = 0; }

    static inline double shape (double v) noexcept
    {
        static_assert (LevelReference::knee == 2.5, "series below assumes p = 2.5");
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
        const double v   = x * inScale;
        const double res = (shape (v) - v) * outScale;
        const double y   = res - dcX1 + dcR * dcY1;
        dcX1 = res; dcY1 = y;
        if (std::abs (dcY1) < 1.0e-25) dcY1 = 0;
        return x + y;
    }
};

//==============================================================================
enum class Prototype : int { A_BasicEQ = 0, B_Interactive = 1 };

/** Development-only voicing parameters. In release builds these are fixed constants
    (never changed per preset, never exposed as host parameters). */
struct Voicing
{
    // FINAL VOICING (owner listening tests 2026-12-12, rounds 1+2 on owner's bass DI):
    // Prototype A, internal 500 Hz cut -9 dB, Q 2.0. Release builds use exactly these values.
    Prototype proto     = Prototype::A_BasicEQ;
    double midDepthDb   = -9.0;   // internal 500 Hz cut
    double midQ         = 2.0;
    bool   saturation   = true;
};

/** Pure function: compute the four tone sections for a given setting.
    Used by the engine (control rate) and by the measurement harness. */
struct ToneSections
{
    BiquadCoeffs bass, mid, treble, subsonic;

    static ToneSections compute (double fs, double bassDb, double trebleDb, const Voicing& v)
    {
        ToneSections t;
        t.subsonic = design::highPass2 (fs, 5.0, 0.6);

        if (v.proto == Prototype::A_BasicEQ)
        {
            // Prototype A: independent shelves + fixed peaking cut. Shelf gain solved so that the
            // published nominal point (50 Hz / 6 kHz) shows exactly the knob value.
            t.bass   = design::solveShelf ([&] (double g) { return design::rbjLowShelf (fs, 100.0, 0.8, g); }, fs, 50.0, bassDb);
            t.treble = design::solveShelf ([&] (double g) { return design::rbjHighShelf (fs, 4000.0, 0.8, g); }, fs, 6000.0, trebleDb);
            t.mid    = design::peaking (fs, 500.0, v.midQ, v.midDepthDb);
            return t;
        }

        // Prototype B: interactive tone stack (original SR-ACTIVE voicing).
        const double b = bassDb / 12.0, tr = trebleDb / 13.0;         // normalised -1..+1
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
/** The complete SR-ACTIVE processing engine (up to 2 channels). Zero latency. */
class Engine
{
public:
    static constexpr int maxChannels = 2;
    static constexpr int controlInterval = 32;  // samples between coefficient updates while smoothing

    void prepare (double sampleRate)
    {
        fs = sampleRate;
        bassS.setRampLength ((int) (0.040 * fs));
        trebleS.setRampLength ((int) (0.040 * fs));
        volumeS.setRampLength ((int) (0.030 * fs));
        bypassS.setRampLength ((int) (0.020 * fs));
        bassS.snap (bassTarget); trebleS.snap (trebleTarget);
        volumeS.snap (volumeGainTarget); bypassS.snap (bypassTarget);
        for (auto& s : sat) s.prepare (fs);
        updateCoefficients();
        reset();
    }

    void reset() noexcept
    {
        for (int c = 0; c < maxChannels; ++c)
        {
            for (auto& f : filt[c]) f.reset();
            sat[c].reset();
        }
    }

    // ---- parameter input (call from audio thread before process) ----------
    void setBassDb (double v) noexcept      { bassTarget = v; bassS.setTarget (v); }
    void setTrebleDb (double v) noexcept    { trebleTarget = v; trebleS.setTarget (v); }
    void setVolumeDb (double v) noexcept    { volumeGainTarget = v <= -99.0 ? 0.0 : dbToGain (v); volumeS.setTarget (volumeGainTarget); }
    void setBypassed (bool b) noexcept      { bypassTarget = b ? 1.0 : 0.0; bypassS.setTarget (bypassTarget); }
    void setVoicing (const Voicing& v) noexcept
    {
        const bool changed = v.proto != voicing.proto || std::abs (v.midDepthDb - voicing.midDepthDb) > 1.0e-9
                          || std::abs (v.midQ - voicing.midQ) > 1.0e-9 || v.saturation != voicing.saturation;
        voicing = v;
        if (changed) coeffDirty = true;
    }
    const Voicing& getVoicing() const noexcept { return voicing; }

    /** Process in place. Returns nothing; peak levels are available afterwards. */
    void process (float* const* channels, int numChannels, int numSamples) noexcept
    {
        numChannels = std::min (numChannels, maxChannels);
        inPeak = outPeak = 0.0f;

        int pos = 0;
        while (pos < numSamples)
        {
            const int n = std::min (controlInterval, numSamples - pos);

            if (bassS.isSmoothing() || trebleS.isSmoothing() || coeffDirty)
            {
                bassS.skip (n); trebleS.skip (n);
                updateCoefficients();
            }

            for (int i = 0; i < n; ++i)
            {
                volumeS.skip (1); bypassS.skip (1);
                const double vol = volumeS.current;
                const double wet = 1.0 - bypassS.current;   // equal-gain crossfade (paths are phase-coherent at LF)

                for (int c = 0; c < numChannels; ++c)
                {
                    float& sample = channels[c][pos + i];
                    double x = sample;
                    if (! std::isfinite (x)) x = 0.0;                 // abnormal input guard
                    x = std::max (-64.0, std::min (64.0, x));       // +36 dBFS hard guard
                    inPeak = std::max (inPeak, (float) std::abs (x));

                    double y = x;
                    if (wet > 0.0)
                    {
                        auto* f = filt[c];
                        y = f[0].process (y);   // subsonic
                        y = f[1].process (y);   // bass
                        y = f[2].process (y);   // mid
                        y = f[3].process (y);   // treble
                        if (voicing.saturation) y = sat[c].process (y);
                        y = y * vol;
                        if (wet < 1.0) y = wet * y + (1.0 - wet) * x;
                    }
                    // fully bypassed: untouched input (bit-exact)
                    if (! std::isfinite (y)) { y = 0.0; resetChannel (c); }
                    outPeak = std::max (outPeak, (float) std::abs (y));
                    sample = (float) y;
                }
            }
            pos += n;
        }

        for (int c = 0; c < numChannels; ++c)
            for (auto& f : filt[c]) f.flushDenormals();
    }

    float getLastInputPeak() const noexcept  { return inPeak; }
    float getLastOutputPeak() const noexcept { return outPeak; }
    int   getLatencySamples() const noexcept { return 0; }

private:
    void resetChannel (int c) noexcept { for (auto& f : filt[c]) f.reset(); sat[c].reset(); }

    void updateCoefficients() noexcept
    {
        const auto t = ToneSections::compute (fs, bassS.current, trebleS.current, voicing);
        for (int c = 0; c < maxChannels; ++c)
        {
            filt[c][0].c = t.subsonic; filt[c][1].c = t.bass;
            filt[c][2].c = t.mid;      filt[c][3].c = t.treble;
        }
        coeffDirty = false;
    }

    double fs = 48000.0;
    Voicing voicing;
    bool coeffDirty = true;
    double bassTarget = 0, trebleTarget = 0, volumeGainTarget = 1, bypassTarget = 0;
    Smoother bassS, trebleS, volumeS, bypassS;
    Biquad filt[maxChannels][4];
    Saturator sat[maxChannels];
    float inPeak = 0, outPeak = 0;
};

} // namespace sractive

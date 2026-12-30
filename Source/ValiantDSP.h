#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Valiant v1.2 - Pure Algorithmic White-Box Dual-Channel Boutique British Tube Amp
 *
 * Signal Flow:
 *   INPUT -> [OPT PRE: GE-7] -> [OPT PRE: 666 Hz SPLIT SHELF]
 *         -> [CH1: EF86 PENTODE + 6-POS ROTARY (NO TMB)  |  CH2: 2204 3/4-STAGE CASCADE + 10k COLD CLIPPER + DC-CF + 33k/500pF TMB]
 *         -> [PRE-PI MASTER] -> [LTP PHASE INVERTER + HI-CUT]
 *         -> [SS RECTIFIER + CATHODE-BIAS POWER STAGE: EL84 (1974 OT) / 5881 (JTM45 OT) / EL34 (PLEXI OT)]
 *         -> [B+ TAP: VINTAGE / HIGH (affects both Power & Preamp B+ clarity/liveliness/headroom!)]
 *         -> [NFB: OFF / LIGHT (~4 dB loop)]
 *         -> [OPT POST: GE-7] -> [OPT POST: 666 Hz SPLIT SHELF] -> [OUT LVL]
 *
 * Calibrated Physical SS + Cathode-Bias B+ Rails (Idle -> Loaded / Effective Va-k / Preamp Rail):
 *   EL84 (1974 OT, 8k):
 *     VINTAGE : 320 V -> ~305 V (Vk ~11 V, Va-k ~309/294 V) | Preamp B+ = 265 V
 *     HIGH    : 355 V -> ~338 V (Vk ~13 V, Va-k ~342/325 V) | Preamp B+ = 295 V
 *   5881 (JTM45 OT, 5.8k):
 *     VINTAGE : 425 V -> ~402 V (Vk ~28 V, Va-k ~397/374 V) | Preamp B+ = 285 V
 *     HIGH    : 475 V -> ~450 V (Vk ~34 V, Va-k ~441/416 V) | Preamp B+ = 318 V
 *   EL34 (Plexi OT, 3.6k):
 *     VINTAGE : 450 V -> ~425 V (Vk ~32 V, Va-k ~418/393 V) | Preamp B+ = 290 V
 *     HIGH    : 500 V -> ~472 V (Vk ~38 V, Va-k ~462/434 V) | Preamp B+ = 325 V
 */

class ValiantOnePole
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 6.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

    inline float processEnv (float x, float coeff) noexcept
    {
        z += coeff * (x - z);
        return z;
    }

    inline float getState() const noexcept { return z; }

private:
    float z = 0.0f;
};

class ValiantSVF
{
public:
    void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

    inline float processPeak (float x, float fc, float Q, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 20.0f), fs * 0.45f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / (std::max (Q, 0.25f) * A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A * A - 1.0f) * v1;
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float k = 1.4142135623730950488f;
        const float clampedFc = std::min (std::max (fc, 20.0f), fs * 0.44f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs) / std::sqrt (A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A - 1.0f) * v1 + (A * A - 1.0f) * v2;
    }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float k = 1.4142135623730950488f;
        const float clampedFc = std::min (std::max (fc, 200.0f), fs * 0.44f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs) * std::sqrt (A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return (A * A) * x + k * (1.0f - A) * A * v1 + (1.0f - A * A) * v2;
    }

private:
    float ic1 = 0.0f;
    float ic2 = 0.0f;
};

// Small-signal unity-preserving asymmetric tube saturator (exact derivative = 1.0 at x = 0!)
static inline float tubeAsym (float x, float ceilPos, float ceilNeg) noexcept
{
    if (x >= 0.0f)
        return ceilPos * std::tanh (x / ceilPos);
    const float u = x / ceilNeg;
    return ceilNeg * (u / std::sqrt (1.0f + u * u));
}

// =============================================================================
// VOLTAGE-DEPENDENT SLEW STAGE (Higher B+ = Faster Slew & Crisper Transients!)
// =============================================================================
class ValiantSlewStage
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float process (float x, float maxSlopePerSec, float fs) noexcept
    {
        const float maxDelta = std::max (maxSlopePerSec / fs, 1.0e-4f);
        const float diff = x - z;
        z += maxDelta * std::tanh (diff / maxDelta);
        return z;
    }

private:
    float z = 0.0f;
};

// =============================================================================
// DYNAMIC MAGNETIC HYSTERESIS OUTPUT TRANSFORMER (1974 / JTM45 / PLEXI OT)
// =============================================================================
class ValiantOutputTransformer
{
public:
    void reset() noexcept
    {
        fluxLp.reset();
        dcHp.reset();
        topLp.reset();
        mState = 0.0f;
        prevLf = 0.0f;
    }

    inline float process (float x, float fluxFc, float ceilPos, float ceilNeg,
                          float hystAlpha, float domainFc, float topFc, float fs) noexcept
    {
        const float lf = fluxLp.processLP (x, fluxFc, fs);
        const float hf = x - lf;

        const float a = std::clamp (hystAlpha, 0.0f, 0.36f);
        const float hEff = (1.0f - a) * lf + a * mState;
        const float bAn = tubeAsym (hEff, ceilPos, ceilNeg);

        const float dH = std::abs (lf - prevLf);
        prevLf = lf;
        const float satAmt = std::min (std::abs (hEff) / std::min (ceilPos, ceilNeg), 1.8f);
        const float dynDomainFc = domainFc * (1.0f + 3.0f / (1.0f + 4.0f * satAmt * satAmt));
        const float baseCoeff = 1.0f - std::exp (-6.2831853f * std::min (dynDomainFc, fs * 0.28f) / fs);
        const float drag = 1.0f / (1.0f + 2.0f * satAmt * satAmt);
        const float step = std::clamp (baseCoeff * drag + 1.1f * dH, 0.002f, 0.94f);
        mState += step * (bAn - mState);

        const float hystMix = std::clamp (a * (0.18f + 1.15f * satAmt), 0.0f, 0.56f);
        const float yLf = (1.0f - hystMix) * bAn + hystMix * mState;
        const float y = dcHp.processHP (yLf, 12.0f, fs) + hf;
        // High topFc (20-26 kHz) -> ZERO treble choke when stacked before a cab sim!
        return topLp.processLP (y, topFc, fs);
    }

private:
    ValiantOnePole fluxLp, dcHp, topLp;
    float mState = 0.0f;
    float prevLf = 0.0f;
};

// =============================================================================
// CALIBRATED RAIL VOLTAGES (SS RECTIFIER + CATHODE BIAS)
// =============================================================================
struct ValiantVoltageSpec
{
    float powerIdleV;   // SS idle B+ (V)
    float powerLoadV;   // SS loaded B+ (~5.5% drop)
    float cathodeVk;    // Idle cathode bias voltage (V)
    float preampRailV;  // Preamp B+ node feeding EF86 / 12AX7 (V)
};

static inline ValiantVoltageSpec getValiantVoltages (int tubeType, bool highVoltage) noexcept
{
    const int t = std::clamp (tubeType, 0, 2);
    if (t == 0) // EL84 (1974 OT, 8k)
    {
        return highVoltage ? ValiantVoltageSpec { 355.0f, 338.0f, 13.0f, 295.0f }
                           : ValiantVoltageSpec { 320.0f, 305.0f, 11.0f, 265.0f };
    }
    if (t == 1) // 5881 (JTM45 OT, 5.8k)
    {
        return highVoltage ? ValiantVoltageSpec { 475.0f, 450.0f, 34.0f, 318.0f }
                           : ValiantVoltageSpec { 425.0f, 402.0f, 28.0f, 285.0f };
    }
    // EL34 (Plexi OT, 3.6k)
    return highVoltage ? ValiantVoltageSpec { 500.0f, 472.0f, 38.0f, 325.0f }
                       : ValiantVoltageSpec { 450.0f, 425.0f, 32.0f, 290.0f };
}

// =============================================================================
// CHANNEL 1: SINGLE EF86 PENTODE + 6-POSITION ROTARY COUPLING FILTER (NO TMB!)
// =============================================================================
class ValiantEF86Channel
{
public:
    // 6-Position Matchless/Vox-style coupling cap selector into ~680k load
    // 500pF (465Hz) | 1nF (235Hz) | 2.2nF (106Hz) | 4.7nF (50Hz) | 10nF (24Hz) | 22nF (11Hz)
    static constexpr std::array<float, 6> kRotaryFcHz = {
        465.0f, 235.0f, 106.0f, 50.0f, 24.0f, 11.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        screenAtk = 1.0f - std::exp (-1.0f / (0.012f * fs));
        screenRel = 1.0f - std::exp (-1.0f / (0.085f * fs));
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        gridLp.reset();
        cathodeShiftLp.reset();
        screenEnv.reset();
        airShelf.reset();
        chimePeak.reset();
        slew.reset();
        rotaryHp.reset();
        outDcHp.reset();
    }

    // preampRailV: 265 V .. 325 V -> directly governs EF86 screen/plate headroom, clarity, chime & slew!
    inline float process (float x, float vol01, int rotaryIdx, float preampRailV) noexcept
    {
        // Normalized preamp voltage factor: 0.0 at 265 V -> 1.0 at 325 V
        const float vNorm = std::clamp ((preampRailV - 265.0f) / 60.0f, 0.0f, 1.0f);
        const float railScale = preampRailV / 285.0f; // 0.930 at 265V -> 1.140 at 325V

        // Input impedance & subtle grid-stopper (ZERO treble choke even at 265 V: 16.5 kHz -> 22.0 kHz!)
        float sig = inHp.processHP (x, 18.0f, fs);
        sig = gridLp.processLP (sig, 16500.0f + 5500.0f * vNorm, fs);

        // EF86 Pentode Pre-Gain: rich, sensitive, 3D harmonic gain before volume control
        // Audio-taper volume curve with zero dead zone and smooth clean -> edge-of-breakup -> thick pentode drive
        const float volCurve = std::pow (std::clamp (vol01, 0.0f, 1.0f), 1.65f);
        const float driveIn = sig * (1.25f + 13.5f * volCurve);

        // Dynamic EF86 screen-grid sag (at lower B+, screen compresses earlier & warmer; at high B+, tighter & clearer!)
        const float absIn = std::abs (driveIn);
        const float scCoeff = (absIn > screenEnv.getState()) ? screenAtk : screenRel;
        const float scLoad = screenEnv.processEnv (absIn, scCoeff);
        const float sagDepth = (0.14f - 0.055f * vNorm); // Less screen sag at 325 V -> snappier transient clarity!
        const float dynRail = railScale / (1.0f + sagDepth * scLoad);

        // Pentode transfer function with realistic operating-point asymmetry (lush 3D H2 + H3 EF86 bloom!):
        //   High B+ raises both linear headroom ceiling AND transient crispness!
        //   Lower B+ compresses earlier into velvety, thicker harmonic breakup!
        const float ceilPos = 1.18f * dynRail;
        const float ceilNeg = 1.72f * dynRail;
        const float opBias  = 0.14f * dynRail;
        const float yZero   = tubeAsym (opBias, ceilPos, ceilNeg);
        const float th0     = std::tanh (opBias / ceilPos);
        const float norm0   = 1.0f / std::max (1.0f - th0 * th0, 0.35f);

        // Gentle dynamic bias shift on hard pick hits (authentic grid-leak/cathode bounce)
        const float biasShift = cathodeShiftLp.processLP (std::max (0.0f, driveIn - ceilPos * 0.72f), 28.0f, fs) * 0.24f;
        float y = (tubeAsym (driveIn + opBias - biasShift, ceilPos, ceilNeg) - yZero) * norm0;
        y = outDcHp.processHP (y, 12.0f, fs);

        // CRITICAL B+ CLARITY & LIVELINESS PHYSICS ON EF86:
        // Zero blanket even at 265V; stepping up to 325V visibly opens 3D chime, air & pick snap!
        const float chimeDb = 0.50f + 1.25f * vNorm; // +0.50 dB woody at 265V -> +1.75 dB 3D chime at 325V!
        const float airDb   = 0.20f + 1.35f * vNorm; // Open & lively at 265V -> crystalline sparkle at 325V!
        y = chimePeak.processPeak (y, 2650.0f, 0.75f, chimeDb, fs);
        y = airShelf.processHighShelf (y, 3800.0f, airDb, fs);

        // Voltage-coupled slew rate: 265V = silky vintage rounding (38k/s); 325V = ultra-lively fast snap (85k/s)!
        y = slew.process (y, 38000.0f + 47000.0f * vNorm, fs);

        // 6-Position Rotary Bass Filter (NO TMB loss -> 100% pure EF86 output straight to PI!)
        const int rIdx = std::clamp (rotaryIdx, 0, 5);
        y = rotaryHp.processHP (y, kRotaryFcHz[static_cast<size_t> (rIdx)], fs);

        // Smooth level taper so turning EF86 VOL up increases breakup & musical authority without ear-blasting jump
        const float postTaper = (vol01 < 0.005f) ? 0.0f : (0.36f + 0.52f * std::pow (vol01, 0.55f));
        return y * postTaper;
    }

private:
    float fs = 88200.0f;
    float screenAtk = 0.001f, screenRel = 0.0001f;
    ValiantOnePole   inHp, gridLp, cathodeShiftLp, screenEnv, rotaryHp, outDcHp;
    ValiantSVF       airShelf, chimePeak;
    ValiantSlewStage slew;
};

// =============================================================================
// CHANNEL 2: SOLO-FOCUSED 2204 CASCADE (3/4 STAGE + 10k COLD CLIPPER + DC-CF + 33k/500pF TMB)
// =============================================================================
class Valiant2204Channel
{
public:
    static constexpr int kBrightOff   = 0;
    static constexpr int kBright250pF = 1; // Musical lively bright cap (default)
    static constexpr int kBright1nF   = 2; // Classic aggressive 2204 1nF bright cap

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        v1aGridLp.reset();
        v1aDcHp.reset();
        v1aBiasLp.reset();
        brightShelf.reset();
        v1bHp.reset();
        v1bDcHp.reset();
        v1bBiasLp.reset();
        soloSubHp.reset();
        coldBiasLp.reset();
        coldDcHp.reset();
        snubberLp.reset();
        v2bHp.reset();
        v2bDcHp.reset();
        cfCompLp.reset();
        cfDcHp.reset();
        preBplusAir.reset();
        slew.reset();
        tmbBass.reset();
        tmbMid.reset();
        tmbTreb.reset();
    }

    inline float process (float x,
                          float gain01,
                          bool fourStage,
                          int brightMode,
                          float bass01,
                          float mid01,
                          float treb01,
                          float preampRailV) noexcept
    {
        const float vNorm = std::clamp ((preampRailV - 265.0f) / 60.0f, 0.0f, 1.0f);
        const float railScale = preampRailV / 290.0f; // 0.914 at 265V -> 1.121 at 325V

        // --- STAGE 1 (V1a): Meaty Solo Input (1.6k / 2.2 uF, full warm low-mids!) ---
        float s = inHp.processHP (x, 22.0f, fs);
        s = v1aGridLp.processLP (s, 14000.0f + 4000.0f * vNorm, fs);
        const float v1aIn = s * 3.4f;
        const float v1aShift = v1aBiasLp.processLP (std::max (0.0f, v1aIn - 1.1f * railScale), 35.0f, fs) * 0.22f;
        s = v1aDcHp.processHP (tubeAsym (v1aIn - v1aShift, 1.35f * railScale, 1.70f * railScale), 26.0f, fs);

        // --- GAIN POT + AUTHENTIC BRIGHT CAP (fades naturally as GAIN approaches 10!) ---
        const float g = std::clamp (gain01, 0.0f, 1.0f);
        const float gainDrive = 0.22f + 4.4f * std::pow (g, 1.75f);
        s *= gainDrive;

        const int bm = std::clamp (brightMode, 0, 2);
        if (bm > 0)
        {
            // Real bright-cap attenuation: maximum lift at low/mid Gain, vanishes smoothly at Gain=10!
            const float brightFade = (1.0f - g) * (1.0f - 0.45f * g);
            const float brightDb = (bm == kBright250pF ? 3.8f : 7.2f) * brightFade;
            const float brightFc = (bm == kBright250pF) ? 2600.0f : 1350.0f;
            if (brightDb > 0.05f)
                s = brightShelf.processHighShelf (s, brightFc, brightDb, fs);
        }

        // --- OPTIONAL STAGE 2 (V1b): 4-STAGE SOLO CASCADE (RECALIBRATED v1.2 FOR MASTER=10 CLARITY) ---
        if (fourStage)
        {
            // Gentle 1-pole 125 Hz pre-V1b trim removes low-string flub/IMD smear while keeping 250-400 Hz solo warmth!
            s = v1bHp.processHP (s, 125.0f, fs);
            const float v1bIn = s * 2.25f;
            const float v1bShift = v1bBiasLp.processLP (std::max (0.0f, v1bIn - 1.05f * railScale), 55.0f, fs) * 0.08f;
            s = v1bDcHp.processHP (tubeAsym (v1bIn - v1bShift, 1.32f * railScale, 1.65f * railScale), 28.0f, fs);
        }
        else
        {
            // Classic 3-stage 2204 push (BIT-EXACT UNCHANGED FROM v1.1!)
            s *= 1.48f;
        }

        // --- GENTLE SOLO SUB-BASS TRIM BEFORE 10k COLD CLIPPER (65 Hz on 3-STG, 110 Hz on 4-STG) ---
        s = soloSubHp.processHP (s, fourStage ? 110.0f : 65.0f, fs);

        // --- STAGE 3 (V2a): AUTHENTIC 10k UNBYPASSED COLD CLIPPER (THE 2204 HEART!) ---
        // Recalibrated inter-stage divider on 4-STG (2.50x) adds singing lead sustain without square-wave mush!
        const float coldIn = s * (fourStage ? 2.50f : 2.35f);
        constexpr float kColdOffset = 0.28f;
        const float cPos = 1.42f * railScale;
        const float cNeg = 0.78f * railScale; // Tight negative cold-cutoff!
        const float cShift = coldBiasLp.processLP (std::max (0.0f, coldIn - cPos * 0.65f), 42.0f, fs) * 0.28f;
        const float cZero = tubeAsym (kColdOffset, cPos, cNeg);
        float coldOut = tubeAsym (coldIn + kColdOffset - cShift, cPos, cNeg) - cZero;
        // Subtle ultrasonic snubber (9.2 kHz - 11.5 kHz with B+): tames 4-stage fizz, NEVER chokes 2-6 kHz bite!
        coldOut = snubberLp.processLP (coldDcHp.processHP (coldOut, 26.0f, fs), 9200.0f + 2400.0f * vNorm, fs);

        // --- STAGE 4 (V2b) + DC-COUPLED CATHODE FOLLOWER (Liquid Marshall Lead Compression) ---
        float cfIn = v2bHp.processHP (coldOut, 24.0f, fs) * 1.45f;
        float cfPlate = v2bDcHp.processHP (tubeAsym (cfIn, 1.38f * railScale, 1.48f * railScale), 20.0f, fs);

        // DC-Coupled Cathode Follower soft positive grid-current rounding (classic creamy Marshall lead oil!)
        const float cfSoftPos = 1.02f * railScale;
        const float cfSoftNeg = 1.65f * railScale;
        const float cfShift = cfCompLp.processLP (std::max (0.0f, cfPlate - cfSoftPos * 0.60f), 45.0f, fs) * 0.18f;
        float preOut = cfDcHp.processHP (tubeAsym (cfPlate - cfShift, cfSoftPos, cfSoftNeg), 18.0f, fs);

        // B+ liveliness & slew on 2204 preamp (higher B+ = snappier pick articulation & cleaner upper-mid sparkle)
        preOut = preBplusAir.processHighShelf (preOut, 3200.0f, -0.25f + 1.05f * vNorm, fs);
        preOut = slew.process (preOut, 42000.0f + 38000.0f * vNorm, fs);

        // --- MARSHALL 33k / 500 pF INTERACTIVE TMB TONESTACK (Thick Mid-Rich Lead Voicing, Zero Choke!) ---
        // Driven by DC-CF (low source Z) -> full treble clarity, punchy 33k/500pF upper-mid bark!
        const float b = std::clamp (bass01, 0.0f, 1.0f);
        const float m = std::clamp (mid01,  0.0f, 1.0f);
        const float t = std::clamp (treb01, 0.0f, 1.0f);

        // Authentic Marshall 33k/500pF curves centered around 5/5/5 (0.5):
        //   - Mid pot pulls classic ~550 Hz Marshall scoop down when < 0.5, pushes vocal solo hump when > 0.5
        //   - Bass pot shapes 110 Hz warm low shelf (-7.5 dB .. +6.5 dB)
        //   - Treble pot shapes 2.8 kHz presence/bite shelf (-8.5 dB .. +7.0 dB) with slight mid interaction
        const float bassDb = -7.5f + 14.0f * std::pow (b, 0.88f);
        const float midDb  = -8.5f + 13.0f * m - 1.4f * (t - 0.5f) - 1.0f * (b - 0.5f);
        const float trebDb = -8.5f + 15.5f * std::pow (t, 0.90f);

        float toned = tmbBass.processLowShelf  (preOut, 125.0f, bassDb, fs);
        toned       = tmbMid.processPeak       (toned,  580.0f, 0.72f, midDb, fs);
        toned       = tmbTreb.processHighShelf (toned,  2750.0f, trebDb, fs);

        // Calibrated output match: 3-STG untouched (0.82f); 4-STG gently trimmed (0.77f) so MASTER=10 stays open!
        return toned * (fourStage ? 0.77f : 0.82f);
    }

private:
    float fs = 88200.0f;
    ValiantOnePole   inHp, v1aGridLp, v1aDcHp, v1aBiasLp;
    ValiantOnePole   v1bHp, v1bDcHp, v1bBiasLp, soloSubHp;
    ValiantOnePole   coldBiasLp, coldDcHp, snubberLp;
    ValiantOnePole   v2bHp, v2bDcHp, cfCompLp, cfDcHp;
    ValiantSVF       brightShelf, preBplusAir, tmbBass, tmbMid, tmbTreb;
    ValiantSlewStage slew;
};

// =============================================================================
// POWER STAGE: LTP PI + HI-CUT + SS CATHODE-BIAS (EL84 / 5881 / EL34) + NFB + HYSTERESIS OT
// =============================================================================
class ValiantPowerStage
{
public:
    static constexpr int kTubeEL84 = 0; // 1974 OT (8k), 320/355 V SS Cathode-Bias
    static constexpr int kTube5881 = 1; // JTM45 OT (5.8k), 425/475 V SS Cathode-Bias
    static constexpr int kTubeEL34 = 2; // Plexi OT (3.6k), 450/500 V SS Cathode-Bias

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        ssAtk   = 1.0f - std::exp (-1.0f / (0.008f * fs));
        ssRel   = 1.0f - std::exp (-1.0f / (0.045f * fs));
        cathAtk = 1.0f - std::exp (-1.0f / (0.022f * fs)); // Cathode bypass cap charge
        cathRel = 1.0f - std::exp (-1.0f / (0.140f * fs)); // Musical cathode-bias bloom release
        reset();
    }

    void reset() noexcept
    {
        piHp.reset();
        piDcHp.reset();
        hiCutLp.reset();
        ssSagEnv.reset();
        cathSagEnv.reset();
        tubeVoiceLow.reset();
        tubeVoiceMid.reset();
        tubeVoiceTop.reset();
        nfbFilterLp.reset();
        nfbBassTight.reset();
        slew.reset();
        ot.reset();
        lastNfbSample = 0.0f;
    }

    inline float process (float x,
                          float master01,
                          float hiCut01,
                          int tubeType,
                          bool highVoltage,
                          bool nfbLight) noexcept
    {
        const float m = std::clamp (master01, 0.0f, 1.0f);
        if (m < 0.003f)
        {
            lastNfbSample = 0.0f;
            return 0.0f;
        }

        const int t = std::clamp (tubeType, 0, 2);
        const auto vSpec = getValiantVoltages (t, highVoltage);

        // Effective idle plate-to-cathode voltage Va-k normalized to EL34 Vintage (418 V)
        const float effVak = vSpec.powerIdleV - vSpec.cathodeVk; // 309/342 | 397/441 | 418/462 V
        const float hvRatio = vSpec.powerIdleV / ((t == 0) ? 320.0f : ((t == 1) ? 425.0f : 450.0f)); // 1.00 or ~1.11
        const float preScale = vSpec.preampRailV / 290.0f;

        // Smooth audio-taper Pre-PI Master:
        //   0..5 (9:00-12:00) = preamp focus with warm power-stage kiss
        //   5..10 (12:00-5:00) = progressive PI + power tube + OT saturation!
        // Proportioned per tube so EL84 still breaks up earlier & sings without collapsing into mud!
        const float masterCurve = 0.16f + 3.45f * std::pow (m, 1.85f);
        const float tubeSensitivity = (t == kTubeEL84) ? 1.18f : ((t == kTube5881) ? 0.96f : 1.00f);

        float piIn = piHp.processHP (x * masterCurve * tubeSensitivity, 24.0f, fs);

        // --- REAL NEGATIVE FEEDBACK LOOP (NFB: OFF = 0 dB | LIGHT = ~4.0 dB around PI + Power + OT!) ---
        // Subtracting ~0.36 * output into the LTP inverting tail creates true ~4 dB NFB:
        //   - Tightens low-end damping, linearizes pre-clip crossover, tames 3-6 kHz fizz, firms up attack!
        const float nfbBeta = nfbLight ? 0.36f : 0.0f;
        const float nfbFb = nfbFilterLp.processLP (lastNfbSample, 14000.0f, fs);
        const float ltpDrive = (piIn - nfbBeta * nfbFb) * (nfbLight ? 1.38f : 1.00f); // Compensate closed-loop gain!

        // Long-Tailed Pair Phase Inverter (asymmetric triode headroom scaled by Preamp B+)
        float piOut = piDcHp.processHP (tubeAsym (ltpDrive, 1.55f * preScale, 1.72f * preScale), 18.0f, fs);

        // --- POST-PI HI-CUT (0.0 = BIT-EXACT BYPASS! Works identically in NFB OFF & LIGHT!) ---
        const float hc = std::clamp (hiCut01, 0.0f, 1.0f);
        if (hc > 0.005f)
        {
            // Logarithmic sweep: 16 kHz (gentle air trim) -> 2.1 kHz (smooth warm blanket)
            const float cutFc = 16000.0f * std::pow (2100.0f / 16000.0f, std::pow (hc, 0.85f));
            piOut = hiCutLp.processLP (piOut, cutFc, fs);
        }

        // --- DYNAMIC SS SUPPLY DROP (~5.5%) + CATHODE-BIAS DYNAMIC SHIFT (Vk bloom) ---
        const float pwrDemand = std::abs (piOut);
        const float ssC = (pwrDemand > ssSagEnv.getState()) ? ssAtk : ssRel;
        const float ssLoad = ssSagEnv.processEnv (pwrDemand, ssC);
        const float ssDropFrac = 1.0f - (vSpec.powerLoadV / vSpec.powerIdleV); // ~0.052..0.056 (realistic SS!)
        const float dynRail = 1.0f / (1.0f + ssDropFrac * 2.1f * ssLoad);

        const float caC = (pwrDemand > cathSagEnv.getState()) ? cathAtk : cathRel;
        const float cathLoad = cathSagEnv.processEnv (pwrDemand, caC);
        // Cathode-bias compression is liveliest on EL84, silky on 5881, authoritative on EL34
        const float cathDepth = (t == kTubeEL84 ? 0.14f : (t == kTube5881 ? 0.11f : 0.095f)) / hvRatio;
        const float dynHeadroom = dynRail / (1.0f + cathDepth * cathLoad);

        // --- POWER TUBE PUSH-PULL TRANSFER CURVE (Distinct EL84 / 5881 / EL34 Physics!) ---
        float pwrOut = 0.0f;
        const float headScale = (effVak / 418.0f) * dynHeadroom; // Real Va-k headroom scaling!

        if (t == kTubeEL84)
        {
            // EL84 Pentode (1974): Lowest headroom ceiling, vocal compression, rich harmonic sing
            const float cP = 1.08f * headScale;
            const float cN = 1.16f * headScale;
            pwrOut = tubeAsym (piOut, cP, cN);
            pwrOut = slew.process (pwrOut, (46000.0f + 16000.0f * (hvRatio - 1.0f) * 9.0f), fs);
            // 1974 OT (8k): smaller steel core, lively mid-focused hysteresis (0.24)
            pwrOut = ot.process (pwrOut, 145.0f, 1.05f * hvRatio, 1.14f * hvRatio, 0.24f, 1650.0f, 22500.0f, fs);
            // Natural EL84 + 1974 OT acoustic fingerprint (vocal upper-mid chime, nimble lows)
            pwrOut = tubeVoiceLow.processLowShelf  (pwrOut, 130.0f, nfbLight ? -0.4f : 0.2f, fs);
            pwrOut = tubeVoiceMid.processPeak      (pwrOut, 1450.0f, 0.72f, 1.05f, fs);
            pwrOut = tubeVoiceTop.processHighShelf (pwrOut, 4200.0f, (highVoltage ? 0.85f : 0.25f), fs);
        }
        else if (t == kTube5881)
        {
            // 5881 Beam Tetrode (JTM45/SLO): Broader linear body, softer kinkless compression, silky top, big lows!
            const float cP = 1.34f * headScale;
            const float cN = 1.42f * headScale;
            // Beam-tetrode softer knee blend (tanh + soft-algebraic mix) -> fluid Soldano/JTM45 solo feel
            const float u = piOut / cP;
            const float tetrode = 0.65f * tubeAsym (piOut, cP, cN) + 0.35f * (cP * (u / std::sqrt (1.0f + u * u)));
            pwrOut = slew.process (tetrode, (58000.0f + 22000.0f * (hvRatio - 1.0f) * 9.0f), fs);
            // JTM45 / 5881 OT (5.8k): broad bass bandwidth, smooth warm steel hysteresis (0.20)
            pwrOut = ot.process (pwrOut, 110.0f, 1.32f * hvRatio, 1.40f * hvRatio, 0.20f, 1900.0f, 24500.0f, fs);
            // Natural 5881 beam-tetrode voice (deep round bass, slight smooth mid scoop, silky top)
            pwrOut = tubeVoiceLow.processLowShelf  (pwrOut, 115.0f, nfbLight ? 0.65f : 1.35f, fs);
            pwrOut = tubeVoiceMid.processPeak      (pwrOut, 1150.0f, 0.68f, -0.75f, fs);
            pwrOut = tubeVoiceTop.processHighShelf (pwrOut, 4600.0f, (highVoltage ? 1.15f : 0.55f), fs);
        }
        else // kTubeEL34
        {
            // EL34 Pentode (Plexi/2204): Highest headroom at 450/500V, assertive British upper-mid bark & punch!
            const float cP = 1.42f * headScale;
            const float cN = 1.54f * headScale;
            pwrOut = tubeAsym (piOut, cP, cN);
            pwrOut = slew.process (pwrOut, (62000.0f + 24000.0f * (hvRatio - 1.0f) * 9.0f), fs);
            // Plexi 50W OT (3.6k): big-iron authority, tight lows, classic British hysteresis (0.22)
            pwrOut = ot.process (pwrOut, 95.0f, 1.46f * hvRatio, 1.58f * hvRatio, 0.22f, 2000.0f, 24000.0f, fs);
            // Natural EL34 + Plexi OT voice (authoritative British punch & upper-mid grind)
            pwrOut = tubeVoiceLow.processLowShelf  (pwrOut, 110.0f, nfbLight ? 0.15f : 0.85f, fs);
            pwrOut = tubeVoiceMid.processPeak      (pwrOut, 1950.0f, 0.72f, 0.85f, fs);
            pwrOut = tubeVoiceTop.processHighShelf (pwrOut, 4400.0f, (highVoltage ? 1.00f : 0.35f), fs);
        }

        // Authentic NFB damping interaction (NFB: OFF gives fuller speaker-resonance bounce; LIGHT tightens sub-bass)
        if (! nfbLight)
            pwrOut = nfbBassTight.processPeak (pwrOut, 95.0f, 0.85f, 0.75f, fs);

        // Store feedback tap for next oversampled sample (1-sample loop delay at 88.2-352.8 kHz = <11 us!)
        lastNfbSample = std::clamp (pwrOut, -2.5f, 2.5f);

        // Output level calibration across Tube / Voltage so switching changes HEADROOM & TONE, not volume blasts!
        const float tubeNorm = (t == kTubeEL84) ? 0.91f : ((t == kTube5881) ? 1.06f : 1.03f);
        const float hvNorm   = highVoltage ? 0.95f : 1.00f;
        return pwrOut * tubeNorm * hvNorm * 0.42f;
    }

private:
    float fs = 88200.0f;
    float ssAtk = 0.001f, ssRel = 0.0002f;
    float cathAtk = 0.0005f, cathRel = 0.0001f;
    float lastNfbSample = 0.0f;

    ValiantOnePole           piHp, piDcHp, hiCutLp, ssSagEnv, cathSagEnv, nfbFilterLp;
    ValiantSVF               tubeVoiceLow, tubeVoiceMid, tubeVoiceTop, nfbBassTight;
    ValiantSlewStage         slew;
    ValiantOutputTransformer ot;
};

// =============================================================================
// INDEPENDENT 7-BAND GE-7 GRAPHIC EQ (OFF / PRE / POST)
// =============================================================================
class ValiantGE7
{
public:
    static constexpr int kModeOff  = 0;
    static constexpr int kModePre  = 1;
    static constexpr int kModePost = 2;

    static constexpr std::array<float, 7> kGe7Freqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        for (auto& b : ge7Bands)
            b.reset();
    }

    inline float process (float x, const std::array<float, 7>& ge7Db) noexcept
    {
        float y = x;
        for (size_t i = 0; i < 7; ++i)
        {
            if (std::abs (ge7Db[i]) >= 0.01f)
                y = ge7Bands[i].processPeak (y, kGe7Freqs[i], 1.42f, ge7Db[i], fs);
        }
        return y;
    }

private:
    float fs = 88200.0f;
    std::array<ValiantSVF, 7> ge7Bands;
};

// =============================================================================
// INDEPENDENT 666 Hz COMPLEMENTARY BUTTERWORTH SPLIT SHELF (OFF / PRE / POST)
// =============================================================================
class ValiantShelf666
{
public:
    static constexpr int kModeOff  = 0;
    static constexpr int kModePre  = 1;
    static constexpr int kModePost = 2;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        g666 = std::tan (kPi * std::min (666.0, clampedFs * 0.45) / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float process (float x, float shelfLowDb, float shelfHighDb) noexcept
    {
        if (std::abs (shelfLowDb) < 0.01f && std::abs (shelfHighDb) < 0.01f)
            return x;

        constexpr double k = 1.4142135623730950488;
        double yd = static_cast<double> (x);

        if (std::abs (shelfLowDb) >= 0.01f)
        {
            const double A = std::pow (10.0, static_cast<double> (shelfLowDb) * 0.025);
            const double g = g666 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = yd - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            yd = yd + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }

        if (std::abs (shelfHighDb) >= 0.01f)
        {
            const double A = std::pow (10.0, static_cast<double> (shelfHighDb) * 0.025);
            const double g = g666 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = yd - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            yd = (A * A) * yd + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }

        return static_cast<float> (yd);
    }

private:
    double g666 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct ValiantChannelEngine
{
    ValiantEF86Channel ef86;
    Valiant2204Channel ch2204;
    ValiantPowerStage  power;
    ValiantGE7         ge7;
    ValiantShelf666    shelf666;

    void prepare (double sampleRate) noexcept
    {
        ef86.prepare (sampleRate);
        ch2204.prepare (sampleRate);
        power.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        ef86.reset();
        ch2204.reset();
        power.reset();
        ge7.reset();
        shelf666.reset();
    }
};

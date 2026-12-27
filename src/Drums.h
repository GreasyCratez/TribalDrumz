// Drums.h - the ten sounds of Tribal Drumz, their mixer and the delay.
//
//   Synth 1..4   modulator --(pitch)--> sine / triangle --> decay
//   Noise 1, 2   white / pink / metal / crackle --> filter --> a fade that lasts so many steps
//   hats, crash  six square waves + hiss --> two bands --> decay          clap   bursts of filtered hiss --> tail
//
//   Synth 1 --+--> Ring Mod 1 (1 x 2)     Synth 2 --> Cross Mod --> pitch of Synth 1      Synth 4 --+--> Ring Mod 2 (4 x noise)
//   every sound --> Low Boost --> level, pan --> mix --> halver --> delay (left feeds right, right feeds left) --> out
//
// Nothing is a sample. Everything up to the mix runs at twice the sample rate. With Raw on it runs once, on a clock of its own at
// 39062.5 Hz without any smoothing, so fast modulation folds back the way early digital drum boxes did.
//
// SPDX-License-Identifier: MIT
#pragma once
#include "td_params.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace td {

constexpr float kTau = 6.28318531f, kRawRate = 39062.5f;
constexpr int kChunk = 16, kMost = 2 * kChunk + 4;                    // samples in a stretch, and at the inner rate
enum KnobIndex { Pitch, Depth, Speed, Type, Decay, Level, Pan, Boost };
enum TypeIndex { SawDown, Square, Triangle, Held, Hiss, Env };
enum PartIndex { Syn1, Syn2, Syn3, Syn4, Noise1, Noise2, Closed, Open, Crash, Clap };

inline float lim(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float tanhish(float x) { x = lim(x, -3.0f, 3.0f); const float q = x * x; return x * (27.0f + q) / (27.0f + 9.0f * q); }
inline float pow2(float x)                                            // within 0.01 cent
{
    x = lim(x, -60.0f, 60.0f) + 64.0f;
    const int i = (int)x; const float f = x - (float)i;
    const float m = 1.0f + f * (0.69302315f + f * (0.24140407f + f * (0.0520249f + f * 0.01354788f)));
    const uint32_t u = (uint32_t)(i - 64 + 127) << 23; float e; std::memcpy(&e, &u, 4);
    return e * m;
}
inline float sine(float ph) { const float x = ph < 0.5f ? 4 * ph * (2 - 4 * ph) : -4 * (ph - 0.5f) * (2 - 4 * (ph - 0.5f));      // a parabola, then
                              return 0.225f * (x * std::fabs(x) - x) + x; }                                                      // one correction
inline float triangle(float ph) { return ph < 0.25f ? 4 * ph : (ph < 0.75f ? 2 - 4 * ph : 4 * ph - 4); }

struct Rng
{
    uint32_t s = 0x9e3779b9u;
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float bi() { return (float)(int32_t)next() * (1.0f / 2147483648.0f); }
    float uni() { return (float)(next() >> 8) * (1.0f / 16777216.0f); }
};

// ---- from knobs to numbers (x = 0..1) -------------------------------------------------------------------------------------------
inline float pitchHz(float x) { return 20.0f * std::pow(600.0f, x); }                      // 20 Hz to 12 kHz
inline float speedHz(float x) { return 0.1f * std::pow(50000.0f, x); }                     // 0.1 Hz to 5 kHz
inline float hissHz(float x) { return 1200.0f * std::pow(15.0f, x); }                      // Mod Type Noise: how fast it can move
inline float tuneOf(float x) { return 48.0f * (x - 0.5f); }                                // hats, crash, clap: semitones
constexpr float kDepthOct = 10.0f;                                                         // Mod Depth 100 = ten octaves
inline float fadeSteps(int i) { static const float k[] = {0.25f, 0.5f, 0.75f, 1, 1.5f, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64}; return k[i]; }
inline int fadeIndex(float x) { return (int)lim(std::floor(x * (kFades - 1) + 0.5f), 0, kFades - 1); }
inline float decaySec(int part, float x)                                                   // until it is 60 dB down
{
    switch (part)
    {
    case Closed: return 0.02f * std::pow(40.0f, x);
    case Open: return 0.09f * std::pow(40.0f, x);
    case Crash: return 0.25f * std::pow(28.0f, x);
    case Clap: return 0.05f * std::pow(40.0f, x);
    default: return 0.025f * std::pow(320.0f, x);
    }
}

struct Svf                                                            // two-pole state variable filter
{
    float a = 0, b = 0, g = 0.1f, k = 1, d = 0.5f;
    void set(float hz, float q, float fs) { g = std::tan(3.14159265f * std::min(hz, 0.43f * fs) / fs); k = 1 / q; d = 1 / (1 + g * (g + k)); }
    float low = 0, band = 0;
    float run(float x)                                               // returns the high-pass
    {
        const float h = (x - (g + k) * a - b) * d;
        band = g * h + a; low = g * band + b;
        a = g * h + band; b = g * band + low;
        return h;
    }
    void clear() { a = b = low = band = 0; }
};

struct Knobs                                                          // what a part's knobs come to for one stretch
{
    float v[kKnobs] = {};                                             // 0..1
    int wave = 0;
    float ofs = 0;                                                    // semitones: the step, Tune All, the song
};

struct Modulator
{
    float ph = 0, env = 1, held = 0, slow = 0; int type = 5; float inc = 0, k = 1, lp = 1, make = 1;
    void set(float speed, int t, float fs)
    {
        type = t; const float hz = speedHz(speed);
        inc = std::min(hz / fs, 0.5f);
        k = std::exp(-hz / (2.5f * fs));                              // Envelope: Speed is how fast it falls
        if (t == Hiss) { lp = 1 - std::exp(-kTau * std::min(hissHz(speed), 0.4f * fs) / fs); make = std::sqrt((2 - lp) / lp) * 0.75f; }
    }
    void strike(Rng& r) { ph = 0; env = 1; held = r.bi(); slow = r.bi() / make; }
    float tick(Rng& r)
    {
        switch (type)
        {
        case Env: { const float o = env; env *= k; return o; }
        case Hiss: slow += lp * (r.bi() - slow); return lim(slow * make, -1.2f, 1.2f);
        default: break;
        }
        const float p = ph;
        ph += inc; if (ph >= 1) { ph -= 1; if (type == Held) held = r.bi(); }
        if (type == SawDown) return 1 - 2 * p;
        if (type == Square) return p < 0.5f ? 1.0f : -1.0f;
        if (type == Triangle) return std::fabs(4 * p - 2) - 1;        // starts high, like a struck skin
        return held;
    }
    void skip(Rng& r, int n) { for (int i = 1; i < n; ++i) tick(r); }
};

// The four metal voices of hats and crash, and the four hands of the clap. Ours: tuned by ear and by measurement, not taken from a machine.
struct Metal { float f[6]; float b1, q1, b2, q2, hp, hiss, body, gain; };
constexpr Metal kHat[4] = {
    {{263, 401, 421, 474, 587, 845}, 9800, 1.6f, 5200, 1.4f, 6800, 0.18f, 0.25f, 2.70f},          // Steel
    {{219, 331, 367, 503, 611, 701}, 8200, 0.7f, 6000, 0.7f, 5200, 1.10f, 0.20f, 1.35f},          // Dust
    {{321, 507, 629, 798, 977, 1213}, 6100, 2.6f, 3300, 2.4f, 3000, 0.08f, 0.60f, 1.60f},         // Tin
    {{431, 683, 911, 1187, 1423, 1777}, 11200, 3.2f, 7400, 3.0f, 7600, 0.10f, 0.35f, 1.75f}};     // Wire
constexpr Metal kCymbal[4] = {
    {{287, 419, 563, 733, 877, 1129}, 8600, 0.9f, 4300, 1.0f, 3400, 0.55f, 0.55f, 1.25f},         // Bright
    {{173, 251, 337, 439, 557, 691}, 5200, 0.9f, 2500, 1.0f, 1500, 0.35f, 0.75f, 1.30f},          // Dark
    {{211, 397, 449, 787, 1013, 1531}, 6900, 0.6f, 1900, 0.7f, 900, 0.95f, 0.70f, 0.95f},         // Trash
    {{97, 151, 233, 283, 359, 487}, 2900, 1.4f, 860, 2.2f, 260, 0.10f, 1.10f, 0.80f}};            // Gong
struct Hands { int bursts; float gap, fast, hz, q, hp, tail, gain; };
constexpr Hands kClap[4] = {{3, 10.5f, 7, 1150, 1.3f, 420, 0.50f, 2.7f}, {2, 7.5f, 4.5f, 1500, 1.5f, 600, 0.34f, 2.9f},
                            {1, 5, 3.2f, 2300, 3.4f, 900, 0.42f, 1.6f}, {7, 8.3f, 9, 1000, 1.0f, 330, 0.62f, 2.7f}};

struct Drum
{
    bool on = false; int part = 0, wave = 0;
    Modulator mod; Rng rng;
    float ph = 0, env = 0, env2 = 0, last = 0, tail = 0, fade = 1, fadeStep = 0, vel = 1, hz = 100, k = 1, k2 = 1;
    float sq[6] = {}; Svf f1, f2, hp1, hp2; float pink[3] = {}, spark = 0;
    double age = 0, length = 1;                                       // a noise part's fade, in inner samples
    int burst = 0; float gap = 0, fast = 0, fastK = 0.9f, slowUp = 0;
    float lo = 0, bNow = 0, gNow = 0, lNow = 0.7f, rNow = 0.7f; bool fresh = true;      // the mixer's side
    float out[kMost] = {};

    void clear() { const int p = part; const uint32_t s = rng.s; *this = Drum(); part = p; rng.s = s; }
    void strike(float v)
    {
        if (on) tail = last;                                          // what still sounded fades in 2 ms instead of stopping dead
        const bool was = on;
        on = true; vel = v; ph = 0; env = env2 = 1; fade = 1; fadeStep = 0; age = 0; spark = 0; last = 0;
        burst = 0; gap = 0; fast = 1; slowUp = 0;
        mod.strike(rng);
        if (!was) { f1.clear(); f2.clear(); hp1.clear(); hp2.clear(); for (float& x : sq) x = rng.uni(); fresh = true; }
    }
    void choke(float fs) { if (on && fadeStep == 0) fadeStep = 1 / (0.004f * fs); }

    // n inner samples at rate fs. bend = another voice that pushes the pitch (Cross Mod), stepLen = a step in inner samples
    void render(const Knobs& q, int n, float fs, float stepLen, const float* bend)
    {
        if (!on) { std::fill(out, out + n, 0.0f); if (tail != 0) finish(n, fs, false); return; }
        wave = q.wave;
        mod.set(q.v[Speed], (int)(q.v[Type] * 5 + 0.5f), fs);
        const float depth = (2 * q.v[Depth] - 1) * kDepthOct;
        if (part <= Syn4) synth(q, n, fs, depth, bend);
        else if (part <= Noise2) noise(q, n, fs, depth, stepLen);
        else if (part <= Crash) metal(q, n, fs, depth);
        else clap(q, n, fs, depth);
        finish(n, fs, true);
    }

private:
    void synth(const Knobs& q, int n, float fs, float depth, const float* bend)
    {
        const float base = pitchHz(q.v[Pitch]) * pow2(q.ofs * (1 / 12.0f)) / fs, kd = std::exp(-6.9078f / (decaySec(part, q.v[Decay]) * fs));
        float p = ph, e = env;
        for (int i = 0; i < n; ++i)
        {
            const float m = mod.tick(rng) * depth + (bend ? bend[i] * 4.0f : 0.0f);
            out[i] = (wave ? 1.15f * triangle(p) : sine(p)) * (e - 0.0002f);
            p += std::min(base * pow2(m), 0.48f); if (p >= 1) p -= 1;
            e *= kd;
        }
        ph = p; env = e;
        if (e < 0.0003f) on = false;
    }
    float squares(const Metal& m, float ratio)
    {
        float s = 0;
        for (int i = 0; i < 6; ++i) { sq[i] += std::min(m.f[i] * ratio, 0.4f); if (sq[i] >= 1) sq[i] -= 1; s += sq[i] < 0.5f ? 1.0f : -1.0f; }
        return s * 0.24f;
    }
    void noise(const Knobs& q, int n, float fs, float depth, float stepLen)
    {
        const double len = std::max(32.0f, fadeSteps(fadeIndex(q.v[Decay])) * stepLen), one = 1 / len;
        const float base = pitchHz(q.v[Pitch]) * pow2(q.ofs * (1 / 12.0f));
        for (int at = 0; at < n; at += 8)
        {
            const int m = std::min(8, n - at);
            const float hz = lim(base * pow2(mod.tick(rng) * depth), 15.0f, 0.42f * fs);
            mod.skip(rng, m);
            if (wave == 0) f1.set(hz, 0.75f, fs); else if (wave == 1) f1.set(hz, 0.8f, fs); else if (wave == 2) f1.set(std::min(hz * 5, 0.42f * fs), 1.1f, fs); else f1.set(2600, 1.4f, fs);
            const float ratio = hz / (263 * fs), chance = std::min(0.5f, hz * 0.25f / fs);
            for (int i = at; i < at + m; ++i)
            {
                const float w = rng.bi();
                float y;
                if (wave == 0) { f1.run(w); y = 1.9f * f1.band + 0.15f * w; }
                else if (wave == 1)
                {
                    pink[0] = 0.99765f * pink[0] + w * 0.0990460f; pink[1] = 0.96300f * pink[1] + w * 0.2965164f; pink[2] = 0.57000f * pink[2] + w * 1.0526913f;
                    f1.run(0.42f * (pink[0] + pink[1] + pink[2] + 0.1848f * w)); y = 1.0f * f1.low;
                }
                else if (wave == 2) { f1.run(squares(kHat[0], ratio)); y = 0.5f * f1.low + 0.8f * f1.band; }
                else { spark *= 0.5f; if (rng.uni() < chance) spark = w > 0 ? 0.5f + 0.5f * w : -0.5f + 0.5f * w; f1.run(spark * 5.5f); y = 0.8f * f1.band + 0.5f * spark; }
                const float left = (float)(1 - age * one);
                out[i] = left > 0 ? y * left * left : 0;
                age += 1;
            }
        }
        if (age >= len) on = false;
    }
    void metal(const Knobs& q, int n, float fs, float depth)
    {
        const Metal& m = part == Crash ? kCymbal[wave & 3] : kHat[wave & 3];
        const float t = decaySec(part, q.v[Decay]), kd = std::exp(-6.9078f / (t * fs)), kb = std::exp(-6.9078f / (0.45f * t * fs)), up = 1 / (0.0004f * fs);
        for (int at = 0; at < n; at += 8)
        {
            const int c = std::min(8, n - at);
            const float ratio = pow2((tuneOf(q.v[Pitch]) + q.ofs) * (1 / 12.0f) + mod.tick(rng) * depth);
            mod.skip(rng, c);
            const float g = lim(ratio, 0.05f, 12.0f), h = std::sqrt(g);                // the bands move half as far as the metal
            f1.set(m.b1 * h, m.q1, fs); f2.set(m.b2 * h, m.q2, fs); hp1.set(m.hp * h, 0.7f, fs);
            for (int i = at; i < at + c; ++i)
            {
                const float x = squares(m, g / fs) + m.hiss * rng.bi();
                f1.run(x); f2.run(x);
                slowUp = std::min(1.0f, slowUp + up);
                out[i] = hp1.run(f1.band * (env - 0.0002f) + m.body * f2.band * env2) * m.gain * slowUp;
                env *= kd; env2 *= kb;
            }
        }
        if (env < 0.0003f) on = false;
    }
    void clap(const Knobs& q, int n, float fs, float depth)
    {
        const Hands& h = kClap[wave & 3];
        const float kd = std::exp(-6.9078f / (decaySec(part, q.v[Decay]) * fs)), kf = std::exp(-1 / (0.001f * h.fast * fs));
        for (int at = 0; at < n; at += 8)
        {
            const int c = std::min(8, n - at);
            const float ratio = lim(pow2((tuneOf(q.v[Pitch]) + q.ofs) * (1 / 12.0f) + mod.tick(rng) * depth), 0.05f, 12.0f);
            mod.skip(rng, c);
            f1.set(h.hz * ratio, h.q, fs); hp1.set(h.hp * ratio, 0.7f, fs);
            for (int i = at; i < at + c; ++i)
            {
                gap += 1;
                if (burst < h.bursts && gap > 0.001f * h.gap * fs * (1 + 0.13f * (float)((burst * 5) % 3 - 1))) { gap = 0; ++burst; fast = 1; }
                fast *= kf;
                if (burst >= h.bursts) env *= kd;
                const float e = fast + (burst >= h.bursts ? h.tail * (env - 0.0002f) : 0.0f);
                slowUp += (e - slowUp) * std::min(1.0f, 1 / (0.00025f * fs));
                f1.run(rng.bi());
                out[i] = hp1.run(f1.band) * slowUp * h.gain;
            }
        }
        if (burst >= h.bursts && env < 0.0003f) on = false;
    }
    void finish(int n, float fs, bool alive)
    {
        const float kt = std::exp(-1 / (0.002f * fs));
        if (alive && fadeStep > 0)
        {
            for (int i = 0; i < n; ++i) { fade = std::max(0.0f, fade - fadeStep); out[i] *= fade; }
            if (fade <= 0) on = false;
        }
        if (tail != 0) { for (int i = 0; i < n; ++i) { out[i] += tail; tail *= kt; } if (std::fabs(tail) < 1e-5f) tail = 0; }
        last = out[n - 1];
        if (!on) last = 0;
    }
};

// Halves the sample rate: two chains of all-passes (the well known 12th order polyphase design).
struct Halver
{
    float x[2][6] = {}, y[2][6] = {};
    static float chain(const float* a, float* xs, float* ys, float v)
    {
        for (int i = 0; i < 6; ++i) { const float o = xs[i] + a[i] * (v - ys[i]); xs[i] = v; ys[i] = o; v = o; }
        return v;
    }
    float operator()(float first, float second)
    {
        static const float a[6] = {0.036681502f, 0.274631759f, 0.561098970f, 0.769741834f, 0.892260818f, 0.962094548f};
        static const float b[6] = {0.136547625f, 0.423138617f, 0.677540050f, 0.839889625f, 0.931541960f, 0.987816371f};
        return 0.5f * (chain(a, x[0], y[0], second) + chain(b, x[1], y[1], first));
    }
};

struct Echo                                                           // each side feeds the other
{
    std::vector<float> b[2]; int mask = 0, w = 0; float now = 0, to = 0, fade = 1, damp[2] = {}, wet = 0, fb = 0; bool slide = false; int idle = 1 << 30;
    void size(double sr) { int n = 1024; while (n < sr * 4.2) n *= 2; for (auto& v : b) v.assign((size_t)n, 0.0f); mask = n - 1; clear(); }
    void clear() { for (auto& v : b) std::fill(v.begin(), v.end(), 0.0f); damp[0] = damp[1] = 0; now = to; fade = 1; idle = 1 << 30; }
    float at(int c, float d) const
    {
        const int i = (int)d; const float f = d - (float)i;
        const float p = b[c][(size_t)((w - i) & mask)], q = b[c][(size_t)((w - i - 1) & mask)];
        return p + (q - p) * f;
    }
    // delay in samples. glide: the time slides like tape (Normal, Motion Seq); without it, it changes by a cross-fade
    void run(float* l, float* r, int n, float depth, float delay, bool glide, float fs)
    {
        const float ease = 1 - std::exp(-(float)n / (0.015f * fs)), one = 1.0f / (float)n, wet0 = wet, fb0 = fb;
        wet += ((depth < 0.004f ? 0 : 0.9f * std::pow(depth, 1.3f)) - wet) * ease; fb += (0.88f * depth - fb) * ease;
        if (wet < 1e-5f && depth < 0.004f) wet = 0;
        while (delay > (float)(mask - 8)) delay *= 0.5f;                // slow tempos: the same place, an octave of time lower
        const float want = std::max(32.0f, delay);
        if (now < 1) now = to = want;
        const float step = 1.0f / (0.03f * fs), lp = 1 - std::exp(-kTau * 6800.0f / fs), pull = 1 - std::exp(-1 / (0.045f * fs));
        for (int i = 0; i < n; ++i)
        {
            if (glide) { if (fade < 1) { now = to; fade = 1; } now += (want - now) * pull; to = now; }
            else if (fade >= 1) { now = to; if (std::fabs(want - to) > 0.5f) { to = want; fade = 0; } }
            const float k = (float)(i + 1) * one, wv = wet0 + (wet - wet0) * k, f = fb0 + (fb - fb0) * k;
            float a = at(0, now), c = at(1, now);
            if (fade < 1) { a += (at(0, to) - a) * fade; c += (at(1, to) - c) * fade; fade += step; }
            damp[0] += (a - damp[0]) * lp; damp[1] += (c - damp[1]) * lp;
            b[0][(size_t)w] = l[i] + tanhish(f * damp[1]);
            b[1][(size_t)w] = r[i] + tanhish(f * damp[0]);
            w = (w + 1) & mask;
            l[i] += wv * a; r[i] += wv * c;
        }
    }
};

struct Mix { bool ring1 = false, cross = false, ring2 = false, raw = false; float stepSec = 0.125f, depth = 0, delay = 10000; bool glide = false; float gain[kSounds] = {}; };

struct Kit
{
    Drum d[kSounds]; Halver half[2]; Echo echo; double sr = 44100, clock = 0; float hold[2][2] = {}, dcx[2] = {}, dcy[2] = {}, ringNow[3] = {}; bool raw = false;
    Kit() { for (int i = 0; i < kSounds; ++i) { d[i].part = i; d[i].rng.s = 0x9e3779b9u * (uint32_t)(2 * i + 1); } }
    void size(double rate) { sr = rate; echo.size(rate); }
    void clear() { for (Drum& v : d) v.clear(); for (Halver& h : half) h = Halver(); echo.clear(); for (int c = 0; c < 2; ++c) hold[c][0] = hold[c][1] = dcx[c] = dcy[c] = 0; }
    float inner() const { return raw ? kRawRate : 2 * (float)sr; }

    // n <= kChunk samples
    void run(float* l, float* r, int n, const Knobs* q, const Mix& m)
    {
        if (raw != m.raw) { raw = m.raw; clock = 0; for (Halver& h : half) h = Halver(); }
        const float fs = inner();
        // how many inner samples this stretch needs
        int k = 2 * n; float at[kChunk];
        if (raw)
        {
            k = 0; const double go = kRawRate / sr;
            for (int i = 0; i < n; ++i) { clock += go; while (clock >= 1) { clock -= 1; ++k; } at[i] = (float)k + (float)clock; }      // place in the inner stream
        }
        float L[kMost], R[kMost];
        if (k > 0) voices(L, R, k, q, m, fs);
        if (!raw) for (int i = 0; i < n; ++i) { l[i] = half[0](L[2 * i], L[2 * i + 1]); r[i] = half[1](R[2 * i], R[2 * i + 1]); }
        else
        {
            for (int c = 0; c < 2; ++c)
            {
                const float* s = c ? R : L; float* o = c ? r : l;
                auto cell = [&](int i) { return i < 2 ? hold[c][i] : s[i - 2]; };                                  // one sample late, so it can draw a line to the next
                for (int i = 0; i < n; ++i) { const int j = (int)at[i]; const float f = at[i] - (float)j; o[i] = cell(j) + (cell(j + 1) - cell(j)) * f; }
                const float a = cell(k), b = cell(k + 1); hold[c][0] = a; hold[c][1] = b;
            }
        }
        for (int i = 0; i < n; ++i)
            for (int c = 0; c < 2; ++c) { float& s = c ? r[i] : l[i]; const float y = s - dcx[c] + 0.9985f * dcy[c]; dcx[c] = s; dcy[c] = y; s = y; }
        echo.run(l, r, n, m.depth, m.delay, m.glide, (float)sr);
    }

private:
    void voices(float* L, float* R, int k, const Knobs* q, const Mix& m, float fs)
    {
        std::fill(L, L + k, 0.0f); std::fill(R, R + k, 0.0f);
        const float stepLen = m.stepSec * fs, ease = 1 - std::exp(-(float)k / (0.004f * fs));
        for (int p = kSounds - 1; p >= 0; --p) d[p].render(q[p], k, fs, stepLen, p == Syn1 && m.cross ? cross(q[Syn2]) : nullptr);
        const float to[3] = {m.ring1 ? 1.0f : 0.0f, m.cross ? 1.0f : 0.0f, m.ring2 ? 1.0f : 0.0f}, was[3] = {ringNow[0], ringNow[1], ringNow[2]};
        for (int i = 0; i < 3; ++i) { ringNow[i] += (to[i] - ringNow[i]) * ease; if (std::fabs(to[i] - ringNow[i]) < 0.001f) ringNow[i] = to[i]; }
        const float one = 1.0f / (float)k;
        // the ring modulators: the product takes the place of the first part, the second is silent
        if (was[0] > 0 || ringNow[0] > 0 || was[1] > 0 || ringNow[1] > 0)
            for (int i = 0; i < k; ++i)
            {
                const float g = was[0] + (ringNow[0] - was[0]) * (float)i * one, c = was[1] + (ringNow[1] - was[1]) * (float)i * one;
                const float a = d[Syn1].out[i], b = d[Syn2].out[i];
                d[Syn1].out[i] = a + (2.0f * a * b - a) * g; d[Syn2].out[i] = b * (1 - std::max(g, c));
            }
        if (was[2] > 0 || ringNow[2] > 0)
            for (int i = 0; i < k; ++i)
            {
                const float g = was[2] + (ringNow[2] - was[2]) * (float)i * one, a = d[Syn4].out[i], b = d[Noise1].out[i] + d[Noise2].out[i];
                d[Noise1].out[i] += (2.0f * a * b - d[Noise1].out[i]) * g; d[Noise2].out[i] *= 1 - g; d[Syn4].out[i] = a * (1 - g);
            }
        for (int p = 0; p < kSounds; ++p) mix(L, R, k, d[p], q[p], m.gain[p], ease, fs);
    }
    float bend[kMost];
    const float* cross(const Knobs& q) { const float g = q.v[Level] * q.v[Level] * 1.5f; for (int i = 0; i < kMost; ++i) bend[i] = d[Syn2].out[i] * g; return bend; }

    static void mix(float* L, float* R, int k, Drum& v, const Knobs& q, float gain, float ease, float fs)
    {
        const float pan = 2 * q.v[Pan] - 1, g = 0.75f * q.v[Level] * q.v[Level] * v.vel * gain, gl = std::sqrt(1 - pan), gr = std::sqrt(1 + pan), b = q.v[Boost];
        if (v.fresh) { v.fresh = false; v.gNow = g; v.lNow = gl; v.rNow = gr; v.bNow = b; v.lo = 0; }
        const bool quiet = !v.on && v.tail == 0 && std::fabs(v.out[0]) < 1e-6f && std::fabs(v.out[k - 1]) < 1e-6f && std::fabs(v.lo) < 1e-5f;
        if (quiet) { v.lo = 0; v.gNow = g; v.lNow = gl; v.rNow = gr; v.bNow = b; return; }
        const float one = 1.0f / (float)k, g0 = v.gNow, l0 = v.lNow, r0 = v.rNow, b0 = v.bNow;
        v.gNow += (g - g0) * ease; v.lNow += (gl - l0) * ease; v.rNow += (gr - r0) * ease; v.bNow += (b - b0) * ease;
        // Low Boost: up to 14 dB more under 110 Hz; past the middle the sum is also driven harder and harder into a soft clipper
        const float kl = 1 - std::exp(-kTau * 110.0f / fs);
        const float hard = std::max(0.0f, v.bNow - 0.5f) * 2, push = 1 + 5 * hard * hard, back = 1.45f / std::pow(push, 0.35f), wet = std::min(1.0f, v.bNow * 6);
        for (int i = 0; i < k; ++i)
        {
            const float t = (float)(i + 1) * one, bb = b0 + (v.bNow - b0) * t; float y = v.out[i];
            v.lo += (y - v.lo) * kl;
            if (wet > 0) { const float z = (y + 3.8f * bb * v.lo) * push; y += (back * tanhish(z * (1 / 1.45f)) - y) * wet; }
            y *= g0 + (v.gNow - g0) * t;
            L[i] += y * (l0 + (v.lNow - l0) * t); R[i] += y * (r0 + (v.rNow - r0) * t);
        }
    }
};

}  // namespace td

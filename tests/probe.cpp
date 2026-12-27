// Sound and behaviour checks for GreasyCratez Tribal Drumz. It runs the real plugin class, not a copy of its loop.
//
//   probe                 all checks (PASS / FAIL lines, exit code = failures);  --part N = only that part
//   probe --level I N     measures every Nth pattern from I (tools/level.py turns that into trims)
//   probe --wav DIR I N   renders the factory patterns, two rounds each
#include "mpc_plugin.h"
#include "../src/gc_preset_report.h"
#undef GC_PLUGIN_ENTRY
#define GC_PLUGIN_ENTRY(x)
#include "../src/Bank.h"
#include "../src/Drums.h"
#include <chrono>
#include <complex>
#include <cstdio>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#define private public                 // the checks look at the clock and the lamps too
#include "../src/TribalDrumz.cpp"
#undef private

using mpc::MidiEvent;
typedef std::vector<float> Buf;
static float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }

struct Rig
{
    struct Open : TribalDrumz { using mpc::Plugin::stateLoadPending_; };
    std::unique_ptr<Open> p{new Open()};
    int block = 128; double sr = 44100, bpm = 120, ppq = 0; bool playing = false; std::function<int()> sizes;
    std::vector<MidiEvent> q; Buf L, R;
    Rig() { p->internalSetSampleRate(sr); p->internalSetBlockSize(512); p->internalResume(); }
    void put(int i, float v) { p->set(i, v); }
    void press(int i) { p->set(i, p->get(i) < 0.5f ? 1.0f : 0.0f); runN(block); }       // a key: any change is a press
    void prog(int i) { p->beginLoad(); p->keepSettings(); p->setProgram(i); p->giveSettingsBack(); p->endLoad(i); runN(block); }
    void on(int n, int v = 100, int ch = 0) { q.push_back(MidiEvent::noteOn(ch, n, v)); }
    void off(int n, int ch = 0) { q.push_back(MidiEvent::noteOff(ch, n)); }
    void run(double sec) { runN((long)(sec * sr)); }
    void beats(double b) { runN((long)std::llround(b * 60 / bpm * sr)); }
    void runN(long n)
    {
        while (n > 0)
        {
            const int k = (int)std::min<long>(n, sizes ? sizes() : block);
            const size_t at = L.size(); L.resize(at + (size_t)k); R.resize(at + (size_t)k);
            float* o[2] = {&L[at], &R[at]};
            mpc::ProcessContext c; c.outputs = o; c.numOutputs = 2; c.numFrames = k; c.sampleRate = sr;
            c.midi = q.data(); c.numMidiEvents = (int)q.size();
            c.transport.valid = true; c.transport.playing = playing; c.transport.bpm = bpm; c.transport.tempoValid = true; c.transport.ppqValid = true; c.transport.ppqPos = ppq;
            if (p->stateLoadPending_.exchange(false)) p->reset();
            p->process(c);
            if (playing) ppq += k * bpm / 60 / sr;
            q.clear(); n -= k;
        }
    }
    void clear() { L.clear(); R.clear(); }
    std::vector<uint8_t> save() { return p->internalSaveState(); }
    void load(const std::vector<uint8_t>& d) { p->beginLoad(); p->internalLoadState(d.data(), d.size()); p->endLoad(-1); }
    Step at(int part, int i) { return p->pat().get(part, i); }
    int lamp(int k) { return p->getInt(p_l1 + k); }
    int partLamp(int k) { return p->getInt(p_pl1 + k); }
    std::string text(int i) { std::string s; if (!p->formatValue(i, p->get(i), s)) s = p->param(i).display(p->get(i)); return s; }
    void pick(int part) { put(p_part, (float)part); runN(block); }
    void plain(int part, float pitch = 60, float decay = 6)                              // no modulation, no boost, in the middle
    {
        const int o = p_s1_pitch + part * kPart;
        put(o + Pitch, pitch); put(o + Depth, 0); put(o + Speed, 50); put(o + Type, 0); put(o + Decay, decay); put(o + Level, 80); put(o + Pan, 0); put(o + Boost, 0);
    }
    // An empty pattern, the delay off, a short click of a sound on every synth part
    void bare() { prog(40); for (int q = 0; q < 4; ++q) plain(q); put(p_ddep, 0); put(p_acc, 0); put(p_knobs, 1); run(0.05); }
    void steps(int part, std::initializer_list<int> at, int pitch = 0) { for (int i : at) { Step s; s.on = true; s.pitch = pitch; p->pat().put(part, i, s); } }
    void hit(int part, int v = 100) { on(36 + part, v); }
};
static double rms(const Buf& b, size_t a = 0, size_t e = (size_t)-1)
{ e = std::min(e, b.size()); double s = 0; for (size_t i = a; i < e; ++i) s += (double)b[i] * b[i]; return std::sqrt(s / std::max<size_t>(1, e - a)); }
static double peak(const Buf& b) { double m = 0; for (float x : b) m = std::max(m, (double)std::fabs(x)); return m; }
static double db(double x) { return 20 * std::log10(std::max(1e-9, x)); }
static bool finite(const Buf& b) { for (float x : b) if (!std::isfinite(x)) return false; return true; }

static std::vector<double> spectrum(const Buf& b, size_t at, size_t n = 32768)      // magnitudes, Blackman-Harris
{
    std::vector<std::complex<double>> a(n);
    for (size_t i = 0; i < n; ++i)
    {
        const double t = 2 * M_PI * i / n, w = 0.35875 - 0.48829 * cos(t) + 0.14128 * cos(2 * t) - 0.01168 * cos(3 * t);
        a[i] = (at + i < b.size() ? b[at + i] : 0) * w;
    }
    for (size_t i = 1, j = 0; i < n; ++i) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[i], a[j]); }
    for (size_t len = 2; len <= n; len <<= 1)
    {
        const std::complex<double> wl = std::polar(1.0, -2 * M_PI / len);
        for (size_t i = 0; i < n; i += len) { std::complex<double> w = 1; for (size_t k = 0; k < len / 2; ++k, w *= wl) { auto u = a[i + k], v = a[i + k + len / 2] * w; a[i + k] = u + v; a[i + k + len / 2] = u - v; } }
    }
    std::vector<double> m(n / 2); for (size_t i = 0; i < n / 2; ++i) m[i] = std::abs(a[i]); return m;
}
static double centroid(const Buf& b, size_t at, size_t n = 8192)
{ auto m = spectrum(b, at, n); double s = 0, t = 0; for (size_t i = 2; i < m.size(); ++i) { s += m[i] * i; t += m[i]; } return t > 0 ? s / t * 44100 / n : 0; }
static double peakHz(const Buf& b, size_t at, double sr = 44100)
{ const size_t n = 32768; auto m = spectrum(b, at, n); size_t k = 2; for (size_t i = 2; i + 1 < m.size(); ++i) if (m[i] > m[k]) k = i;
  const double a = std::log(m[k - 1] + 1e-12), c = std::log(m[k] + 1e-12), d = std::log(m[k + 1] + 1e-12); return (k + 0.5 * (a - d) / (a - 2 * c + d)) * sr / n; }

static void wav(const std::string& path, const Buf& L, const Buf& R)
{
    std::ofstream f(path, std::ios::binary);
    auto w4 = [&](uint32_t v) { f.write((char*)&v, 4); }; auto w2 = [&](uint16_t v) { f.write((char*)&v, 2); };
    const uint32_t n = (uint32_t)L.size() * 4;
    f.write("RIFF", 4); w4(36 + n); f.write("WAVEfmt ", 8); w4(16); w2(1); w2(2); w4(44100); w4(176400); w2(4); w2(16); f.write("data", 4); w4(n);
    for (size_t i = 0; i < L.size(); ++i) { w2((uint16_t)(int16_t)(clampf(L[i], -1, 1) * 32767)); w2((uint16_t)(int16_t)(clampf(R[i], -1, 1) * 32767)); }
}


static std::vector<double> onsets(const Buf& b, double sr, size_t from = 0, size_t silence = 300)          // times at which a sound starts after silence
{
    std::vector<double> t; size_t still = 1000;
    for (size_t i = from; i < b.size(); ++i) { if (std::fabs(b[i]) > 0.004f) { if (still > silence) t.push_back((double)(i - from) / sr); still = 0; } else ++still; }
    return t;
}
static double apart(const std::vector<double>& a, const std::vector<double>& b)       // the worst distance in ms, 999 when the counts differ
{ if (a.size() != b.size()) { std::printf("  (%zu onsets, %zu wanted)\n", a.size(), b.size()); return 999; } double m = 0; for (size_t i = 0; i < a.size(); ++i) m = std::max(m, std::fabs(a[i] - b[i])); return m * 1000; }

static int fails = 0, only = 0;
static bool part(int n) { return only == 0 || only == n; }
constexpr int kChecks = 14;
static void check(bool ok, const char* fmt, double a = 0, double b = 0)
{ char t[256]; std::snprintf(t, sizeof t, fmt, a, b); std::printf("%s: %s\n", ok ? "PASS" : "FAIL", t); if (!ok) ++fails; }


struct HostCount { int last = -1; long all = 0, early = 0; bool open = false; static HostCount& it() { static HostCount h; return h; } };
static VstIntPtr countingHost(AEffect*, VstInt32 op, VstInt32 i, VstIntPtr, void*, float)
{ if (op == audioMasterVersion) return 2400; if (op == audioMasterAutomate) { HostCount::it().last = i; ++HostCount::it().all; if (!HostCount::it().open) ++HostCount::it().early; } return 0; }

int main(int argc, char** argv)
{
    const std::string mode = argc > 1 ? argv[1] : "";
    const int first = argc > 2 ? std::atoi(argv[2]) : 0;
    if (mode == "--state")                                                      // what the panel shows a moment into the first pattern, for the skin's pictures
    {
        Rig r; r.prog(first); r.run(3); r.press(p_play); r.beats(2.03);
        std::printf("{\n");
        for (int i = 0; i < Count; ++i) std::printf(" \"%s\": %.4f, \"%s_text\": \"%s\"%s\n", r.p->param(i).id.c_str(), r.p->get(i), r.p->param(i).id.c_str(), r.text(i).c_str(), i + 1 < Count ? "," : "");
        std::printf("}\n");
        return 0;
    }
    if (mode == "--level")                                                      // name, loudest second, peak, left/right, then loudness and brightness of each part alone
    {
        for (int i = first; i < kFactoryCount; i += std::atoi(argv[3]))
        {
            Rig r; r.prog(i); r.clear(); r.press(p_play); r.beats(16);
            double best = 0;
            for (size_t a = 0; a + 44100 < r.L.size(); a += 11025) best = std::max(best, std::sqrt((std::pow(rms(r.L, a, a + 44100), 2) + std::pow(rms(r.R, a, a + 44100), 2)) / 2));
            std::printf("%s\t%.2f\t%.3f\t%+.2f", kFactory[i].name, db(best), std::max(peak(r.L), peak(r.R)), db(rms(r.L) / rms(r.R)));
            for (int k = 0; k < kSounds; ++k)
            {
                Rig m; m.prog(i); m.run(0.1); const bool one = k == 0 && (m.p->getBool(p_ring1) || m.p->getBool(p_cross)), two = k == Noise1 && m.p->getBool(p_ring2);      // a modulated part needs its partner
                for (int q = 0; q < kSounds; ++q) if (q != k && !(one && q == 1) && !(two && (q == Syn4 || q == Noise2))) m.put(TribalDrumz::muteOf(q), 1);
                m.put(p_ddep, 0); m.put(p_dtype, 0); m.clear(); m.press(p_play); m.beats(16); double top = 0; size_t at = 0;
                for (size_t a = 0; a + 4410 < m.L.size(); a += 1102) { const double x = std::sqrt((std::pow(rms(m.L, a, a + 4410), 2) + std::pow(rms(m.R, a, a + 4410), 2)) / 2); if (x > top) { top = x; at = a; } }
                Buf both(m.L); for (size_t j = 0; j < both.size(); ++j) both[j] += m.R[j];
                std::printf("\t%.2f\t%.0f", db(top), centroid(both, at, 4096));
            }
            std::printf("\n");
        }
        return 0;
    }
    if (mode == "--wav")
    {
        for (int i = std::atoi(argv[3]); i < kFactoryCount; i += std::atoi(argv[4]))
        {
            Rig r; r.prog(i); r.clear(); r.press(p_play); r.beats(16); r.press(p_stop); r.run(1.5);
            char n[96]; std::snprintf(n, sizeof n, "/%02d %s.wav", i + 1, kFactory[i].name); wav(argv[2] + std::string(n), r.L, r.R);
        }
        return 0;
    }
    if (mode == "--parts") { std::printf("%d\n", kChecks); return 0; }
    if (mode == "--part") only = first;

    if (part(1))        // the ten sounds
    {
        double worst = 0;
        for (int q = 0; q < 4; ++q) for (float x : {25.0f, 40.0f, 55.0f, 70.0f, 85.0f}) { Rig r; r.bare(); r.plain(q, x, 100); r.runN(200); r.clear(); r.hit(q); r.run(1.2); worst = std::max(worst, std::fabs(1200 * std::log2(peakHz(r.L, 4410) / pitchHz(x * 0.01f)))); }
        check(worst < 3, "the synths play the pitch they show: worst %.2f cents", worst);
        worst = 0; for (int ofs : {-24, -7, 0, 5, 12}) { Rig r; r.bare(); r.plain(0, 50, 100); r.pick(0); r.put(p_notes, 2); r.runN(200); r.clear(); r.on(60 + ofs); r.run(1.2); worst = std::max(worst, std::fabs(1200 * std::log2(peakHz(r.L, 4410) / (pitchHz(0.5f) * std::exp2(ofs / 12.0))))); }
        check(worst < 3, "and the keys play it in semitones: worst %.2f cents", worst);
        double quiet = 0, loud = -99;
        for (int q = 0; q < kSounds; ++q) for (int w = 0; w < (q < 4 ? 2 : 4); ++w) { Rig r; r.bare(); r.plain(q, q < 6 ? 55 : 50, 40); r.put(p_s1_wave + q * kPart, (float)w); r.runN(200); r.clear(); r.hit(q); r.run(0.6); const double x = db(peak(r.L)); quiet = std::min(quiet, x); loud = std::max(loud, x); if (!finite(r.L)) check(false, "part %.0f is finite", q); }
        check(quiet > -22 && loud < 0, "every sound and wave is there: peaks %.1f to %.1f dB", quiet, loud);
        // each kind of modulation, by what it does to a 300 Hz tone
        auto mod = [](int type, float depth, float speed) { Rig r; r.bare(); r.plain(0, 42, 100); r.put(p_s1_type, (float)type); r.put(p_s1_depth, depth); r.put(p_s1_speed, speed); r.runN(200); r.clear(); r.hit(0); r.run(1.2); return r; };
        { Rig up = mod(5, 30, 60), down = mod(5, -30, 60); const double a = peakHz(Buf(up.L.begin(), up.L.begin() + 1200), 0), b = peakHz(Buf(down.L.begin(), down.L.begin() + 1200), 0), e = peakHz(up.L, 20000); check(a > 1.4 * e && b < 0.8 * e && std::fabs(e / pitchHz(0.42f) - 1) < 0.02, "Envelope up starts at %.0f Hz, down at %.0f Hz, both end on the pitch", a, b); }
        { auto spread = [](const Buf& b) { auto m = spectrum(b, 4410); double p = 0; for (double x : m) p = std::max(p, x); int n = 0; for (double x : m) n += x > p * 0.01; return n; };
          int least = 99999; for (int t = 0; t < 5; ++t) least = std::min(least, spread(mod(t, 30, 70).L)); const int none = spread(mod(0, 0, 70).L); check(least > 3 * none, "the five others spread the tone: at least %.0f lines, %.0f without", least, none); }
        double thin = 99; { auto low = [](float b) { Rig r; r.bare(); r.plain(0, 15, 60); r.put(p_s1_boost, b); r.runN(200); r.clear(); r.hit(0); r.run(0.5); return db(rms(r.L)); }; const double a = low(0), b = low(50), c = low(100); thin = std::min(b - a, c - b); check(thin > 1 && c - a > 5, "Low Boost lifts a low tone by %.1f and %.1f dB", b - a, c - a); }
        double jump = 0; for (float x : {15.0f, 30.0f}) { Rig c; c.bare(); c.plain(0, x, 80); c.runN(200); c.clear(); for (int i = 0; i < 9; ++i) { c.hit(0); c.run(0.0713); } const double slope = 2 * M_PI * pitchHz(x * 0.01f) / 44100 * peak(c.L); double j = 0; for (size_t i = 1; i < c.L.size(); ++i) j = std::max(j, (double)std::fabs(c.L[i] - c.L[i - 1])); jump = std::max(jump, j - slope); }
        check(jump < 0.03, "no click when a sound is hit again: %.4f over the tone's own slope", jump);
        { Rig a; a.bare(); a.plain(0, 50, 50); a.put(p_s1_pan, -100); a.runN(200); a.clear(); a.hit(0); a.run(0.3); check(rms(a.R) < 0.02 * rms(a.L), "Pan left leaves the right side empty (%.4f)", rms(a.R)); }
        { double dc = 0; for (int q = 0; q < kSounds; ++q) { Rig r; r.bare(); r.plain(q, 55, 50); r.put(p_s1_boost + q * kPart, 60); r.runN(200); r.clear(); for (int i = 0; i < 4; ++i) { r.hit(q); r.run(0.25); } double s = 0; for (float v : r.L) s += v; dc = std::max(dc, std::fabs(s / r.L.size())); } check(dc < 0.01, "no standing voltage: %.4f", dc); }
    }
    if (part(2))        // what the parts do to each other, and the delay
    {
        auto tail = [](int a, int b, bool cut) { Rig r; r.bare(); r.plain(a, 50, 90); r.plain(b, 50, 5); r.put(p_s1_level + b * kPart, 0); r.runN(200); r.clear(); r.hit(a); r.run(0.05); if (cut) r.hit(b); r.run(0.4); return db(rms(r.L, 8820)); };
        check(tail(Open, Closed, true) < tail(Open, Closed, false) - 40, "the closed hat stops the open one (%.0f dB, %.0f without)", tail(Open, Closed, true), tail(Open, Closed, false));
        check(tail(Crash, Clap, true) < tail(Crash, Clap, false) - 40, "the clap stops the crash (%.0f dB, %.0f without)", tail(Crash, Clap, true), tail(Crash, Clap, false));
        { Rig r; r.bare(); r.plain(Closed, 50, 5); r.plain(Open, 50, 60); r.steps(Closed, {0}); r.steps(Open, {0}); r.clear(); r.put(p_play, 1); r.beats(0.9); check(db(rms(r.L, 6000)) > -50, "both hats on one step: the open one sounds (%.0f dB)", db(rms(r.L, 6000))); }
        { Rig r; r.bare(); r.plain(0, 60, 100); r.plain(1, 50, 100); r.put(p_ring1, 1); r.runN(200); r.clear(); r.hit(0); r.hit(1); r.run(1.2); r.p->kit_.d[1].choke(44100); const double f = peakHz(r.L, 4410), a = pitchHz(0.6f), b = pitchHz(0.5f);
          Rig q; q.bare(); q.plain(0, 60, 100); q.plain(1, 50, 100); q.put(p_s2_level, 0); q.put(p_ring1, 1); q.runN(200); q.clear(); q.hit(0); q.hit(1); q.run(1.2); const double g = peakHz(q.L, 4410); check(std::fabs(g - (a - b)) < 3 || std::fabs(g - (a + b)) < 3, "Ring 1 gives the sum and difference of synths 1 and 2: %.0f Hz (%.0f)", g, a - b); (void)f; }
        { auto wide = [](int which, int one, int other) { Rig r; r.bare(); r.plain(one, 60, 100); r.plain(other, 35, 100); if (which) r.put(which, 1); r.runN(200); r.clear(); r.hit(one); r.hit(other); r.run(1.2); auto m = spectrum(r.L, 4410); double p = 0; for (double x : m) p = std::max(p, x); int n = 0; for (double x : m) n += x > p * 0.03; return n; };
          check(wide(p_cross, 0, 1) > wide(0, 0, 1) + 4, "Cross modulation bends the tone: %.0f lines, %.0f without", wide(p_cross, 0, 1), wide(0, 0, 1)); auto bright = [](bool ring) { Rig r; r.bare(); r.plain(3, 82, 100); r.put(p_s4_level, 0); r.plain(4, 20, 60); r.put(p_n1_wave, 1); if (ring) r.put(p_ring2, 1); r.runN(200); r.clear(); r.hit(3); r.hit(4); r.run(0.5); return centroid(r.L, 2000); };
          const double a = bright(true), b = bright(false); check(a > 3 * b, "Ring 2 lifts the low noise round synth 4's pitch: %.0f Hz, %.0f without", a, b); }
        for (int t : {3, 5, 8, 11}) { Rig r; r.bare(); r.put(p_dtype, 2); r.put(p_dtime, t * 100 / 15.0f); r.put(p_ddep, 60); r.run(1); r.clear(); r.hit(0); r.run(1.2); auto a = onsets(r.L, r.sr), b = onsets(r.R, r.sr); double e = 9; for (auto* s : {&a, &b}) for (double x : *s) if (x > 0.01) e = std::min(e, std::fabs(x - a[0] - kTimeLen[t] * 0.125)); check(e < 0.0006, "a delay of %.2f steps comes %.2f ms off", kTimeLen[t], e * 1000); }
        { Rig r; r.bare(); r.put(p_dtype, 0); r.put(p_dtime, 60); r.put(p_ddep, 100); r.run(0.5); r.clear(); for (int i = 0; i < 20; ++i) { r.hit(i % 4, 127); r.run(0.05); } const double was = peak(r.L); r.clear(); r.run(20); r.clear(); r.run(1); check(was < 1 && peak(r.L) < 0.05, "the delay wide open dies away in time: %.4f after 20 s", peak(r.L)); }
        { Rig a, b; for (Rig* r : {&a, &b}) { r->bare(); r->plain(0, 88, 60); } b.put(p_raw, 1); for (Rig* r : {&a, &b}) { r->put(p_s1_type, 0); r->put(p_s1_depth, 50); r->put(p_s1_speed, 90); r->runN(200); r->clear(); r->hit(0); r->run(0.5); } check(std::fabs(db(rms(a.L) / rms(b.L))) < 3 && std::fabs(centroid(a.L, 2000) - centroid(b.L, 2000)) > 50, "Raw is another colour (%.0f Hz, Clean %.0f)", centroid(b.L, 2000), centroid(a.L, 2000)); }
    }
    if (part(3))        // the clock: sample-tight steps whatever the block size, alone and with the MPC
    {
        std::vector<double> want; for (int i = 0; i < 16; ++i) want.push_back(i * 0.125);
        double worst = 0, sync = 0;
        for (int b : {32, 64, 128, 441, 512, 0}) for (bool host : {false, true})
        {
            Rig r; r.bare(); r.steps(0, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}); if (b) r.block = b; else { static unsigned s = 7; r.sizes = [] { s = s * 1103515245 + 12345; return 32 + (int)(s >> 16) % 480; }; }
            r.clear();
            if (host) { r.playing = true; } else r.put(p_play, 1);
            r.runN(16 * 5512 + 2000);
            auto t = onsets(r.L, r.sr); const double first0 = t.empty() ? 0 : t[0]; if (t.size() > 16) t.resize(16);
            for (double& x : t) x -= first0;
            const double e = apart(t, want); (host ? sync : worst) = std::max(host ? sync : worst, e);
            if (first0 > 0.002) check(false, "the first step sounds at once: %.2f ms", first0 * 1000);
        }
        check(worst < 0.03, "steps by itself at 120 BPM, six block sizes: worst %.3f ms", worst);
        check(sync < 0.03, "steps with the MPC's transport: worst %.3f ms", sync);
        Rig r; r.bare(); r.steps(0, {0, 4, 8, 12}); r.clear(); r.ppq = 17.5; r.playing = true; r.beats(2);
        auto t = onsets(r.L, r.sr); check(apart(t, {0.25, 0.75}) < 1.2, "started at 17.5 beats it plays beats 18 and 19: %.2f ms off", apart(t, {0.25, 0.75}));
        r.ppq = 4.25; r.clear(); r.beats(2); t = onsets(r.L, r.sr); check(apart(t, {0.375, 0.875}) < 1.2, "a loop back to 4.25 beats: %.2f ms off", apart(t, {0.375, 0.875}));
        Rig v; v.bare(); v.steps(0, {0, 4, 8, 12}); v.playing = true; v.beats(4); v.bpm = 90; v.clear(); v.beats(4 - 0.01); t = onsets(v.L, v.sr);
        check(t.size() == 4 && std::fabs(t[1] - t[0] - 60 / 90.0) < 0.001, "follows a new tempo: %.4f s a beat", t.size() > 1 ? t[1] - t[0] : 0);
        v.playing = false; v.run(0.1); v.clear(); v.run(1); check(peak(v.L) < 0.002 && !v.p->getBool(p_play), "stops with the MPC, and the PLAY key goes out (%.4f)", peak(v.L));
        Rig h; h.bare(); h.steps(0, {0, 4, 8, 12}); h.put(p_start, 1); h.playing = true; h.clear(); h.beats(2); const double silent = peak(h.L); h.put(p_play, 1); h.beats(0.3); h.clear(); h.ppq = 2.3; h.beats(1);
        check(silent < 0.001 && onsets(h.L, h.sr).size() == 1, "Start by hand: silent until PLAY (%.4f), then on the MPC's beat", silent);
        Rig o; o.bare(); o.steps(0, {0, 4, 8, 12}); o.put(p_tempo, 150); o.put(p_play, 1); o.clear(); o.run(1.55); t = onsets(o.L, o.sr); check(t.size() == 4 && std::fabs(t[1] - t[0] - 0.4) < 0.0005, "its own tempo of 150 BPM: %.4f s a beat", t.size() > 1 ? t[1] - t[0] : 0);
        Rig z; z.bare(); z.steps(0, {0, 4, 8, 12}); z.put(p_play, 1); z.beats(1.5); z.put(p_play, 0); z.run(0.3); z.clear(); z.put(p_play, 1); z.beats(1); t = onsets(z.L, z.sr);
        check(t.size() == 1 && std::fabs(t[0] - 0.25) < 0.004, "PLAY again goes on where it paused: next beat after %.3f s", t.empty() ? -1 : t[0]);
        Rig k; k.bare(); k.put(p_metro, 2); k.put(p_play, 1); k.clear(); k.beats(4); check(onsets(k.L, k.sr).size() == 4, "the metronome clicks four beats (%.0f)", (double)onsets(k.L, k.sr).size());
    }
    if (part(4))        // swing, scales, lengths, rolls, chance, accents, mutes
    {
        Rig s; s.bare(); s.steps(0, {0, 1, 2, 3}); s.put(p_swing, 66); s.clear(); s.put(p_play, 1); s.beats(1); auto t = onsets(s.L, s.sr);
        check(t.size() == 4 && std::fabs(t[1] - t[0] - 0.165) < 0.0005 && std::fabs(t[2] - t[0] - 0.25) < 0.0005, "swing 66%%: the second 16th after %.1f ms, the third after %.1f", t.size() > 1 ? (t[1] - t[0]) * 1000 : 0, t.size() > 2 ? (t[2] - t[0]) * 1000 : 0);
        Rig u; u.bare(); u.steps(0, {0, 1, 2, 11, 12, 15, 16}); for (int q = 0; q < kParts; ++q) u.put(TribalDrumz::lenOf(q), 32); u.put(p_scale, 2); u.clear(); u.put(p_play, 1); u.beats(5); t = onsets(u.L, u.sr);
        check(t.size() == 5 && std::fabs(t[1] - t[0] - 1 / 6.0) < 0.0005 && std::fabs(t[4] - t[0] - 2) < 0.0005, "triplets: twelve steps a bar, keys 13 to 16 rest (%.0f hits, bar 2 after %.3f s)", (double)t.size(), t.size() > 4 ? t[4] - t[0] : 0);
        Rig w; w.bare(); w.put(p_scale, 1); w.steps(0, {0, 1}); w.clear(); w.put(p_play, 1); w.beats(1); t = onsets(w.L, w.sr); check(t.size() == 2 && std::fabs(t[1] - t[0] - 0.0625) < 0.0005, "1/32 steps: %.2f ms", t.size() > 1 ? 1000 * (t[1] - t[0]) : 0);
        Rig l; l.bare(); l.steps(0, {0}); l.put(p_s1_len, 12); l.clear(); l.put(p_play, 1); l.beats(16); t = onsets(l.L, l.sr);
        check(t.size() == 6 && std::fabs(t[5] - t[0] - 7.5) < 0.001, "a part of 12 steps against 16 keeps its own round: %.0f hits in 4 bars, the last at %.2f s", (double)t.size(), t.empty() ? 0 : t.back() - t[0]);
        Step q; q.on = true; q.roll = 3;
        Rig x; x.bare(); x.p->pat().put(0, 0, q); x.clear(); x.put(p_play, 1); x.beats(1); t = onsets(x.L, x.sr, 0, 120);
        check(t.size() == 4 && std::fabs(t[3] - t[0] - 0.09375) < 0.0005, "a roll of four: %.0f hits, the last after %.1f ms", (double)t.size(), t.size() > 3 ? 1000 * (t[3] - t[0]) : 0);
        Rig y; y.bare(); y.pick(0); y.put(p_play, 1); y.put(p_roll, 1); y.clear(); y.beats(1); t = onsets(y.L, y.sr, 0, 120); check(t.size() >= 7 && t.size() <= 9, "the ROLL key rolls the chosen part: %.0f hits a beat", (double)t.size());
        y.put(p_roll, 0); y.run(0.3); y.clear(); y.beats(1); check(peak(y.L) < 0.003, "and stops with it (%.4f)", peak(y.L)); y.put(p_play, 0); y.run(0.2); y.on(51); y.clear(); y.run(1); t = onsets(y.L, y.sr); check(t.size() > 12, "pad 16 held rolls while stopped too: %.0f hits a second", (double)t.size()); y.off(51); y.run(0.2); y.clear(); y.run(0.5); check(peak(y.L) < 0.003, "until you let go (%.4f)", peak(y.L));
        Rig c; c.bare(); q.roll = 0; q.chance = 5; for (int i = 0; i < 16; ++i) c.p->pat().put(0, i, q); c.clear(); c.put(p_play, 1); c.beats(64); const double share = onsets(c.L, c.sr).size() / 256.0; check(share > 0.4 && share < 0.6, "a chance of 50%% plays %.0f%% of the time", share * 100);
        Rig m; m.bare(); m.steps(0, {0}); m.steps(1, {4}); m.put(p_s1_mute, 1); m.clear(); m.put(p_play, 1); m.beats(2); t = onsets(m.L, m.sr); check(t.size() == 1 && t[0] > 0.45, "Mute silences one part only: first hit at %.3f s", t.empty() ? 0 : t[0]);
        m.put(p_s1_mute, 0); m.pick(0); m.put(p_solo, 1); m.beats(2.5); m.clear(); m.beats(4); t = onsets(m.L, m.sr); check(t.size() == 1, "Solo leaves the chosen part alone (%.0f hits)", (double)t.size());
        Rig a; a.bare(); a.steps(0, {0, 4}); { Step z; z.on = true; z.level = 127; a.p->pat().put(kAccent, 4, z); } a.put(p_acc, 60); a.clear(); a.put(p_play, 1); a.beats(1.9); const double p1 = peak(Buf(a.L.begin(), a.L.begin() + 15000)), p2 = peak(Buf(a.L.begin() + 20000, a.L.end())); check(db(p2 / p1) > 3 && db(p2 / p1) < 6, "an accented step is %.1f dB louder", db(p2 / p1));
        Rig d; d.bare(); d.steps(0, {0}); d.steps(1, {4}, 12); d.put(p_s2_decay, 40); d.clear(); d.put(p_play, 1); d.beats(2); const double f = peakHz(Buf(d.L.begin() + 22200, d.L.end()), 0); check(std::fabs(f / pitchHz(0.6f) / 2 - 1) < 0.02, "a step an octave up: %.0f Hz (%.0f)", f, 2 * pitchHz(0.6f));
    }
    if (part(5))        // patterns and programs
    {
        Rig r; r.bare(); r.steps(0, {0, 4}); r.put(p_pattern, 42); r.runN(256); r.plain(0); r.put(p_ddep, 0); r.steps(0, {8, 12}); r.put(p_pattern, 41); r.runN(256);
        r.clear(); r.put(p_play, 1); r.beats(1); r.put(p_pattern, 42); r.beats(1); const int during = r.p->cur_; r.beats(2.01); const int after = r.p->cur_;
        check(during == 40 && after == 41 && r.at(0, 8).on && !r.at(0, 0).on, "a new pattern waits for the end of the one that plays (%.0f, then %.0f)", during + 1, after + 1);
        r.beats(3.9); auto t = onsets(r.L, r.sr); check(t.size() == 4 && std::fabs(t[2] - t[0] - 3) < 0.001, "and comes in on the beat: third hit after %.4f s", t.size() > 2 ? t[2] - t[0] : 0);
        Rig e; e.prog(3); const float was = e.p->get(p_s1_pitch); check(e.p->cur_ == 3 && std::fabs(was - 14) < 0.01 && e.at(0, 0).on, "a program brings its pattern (cur %.0f)", e.p->cur_ + 1);
        e.put(p_s1_pitch, 77); e.pick(0); e.press(p_st1); const bool on = e.at(0, 0).on; e.put(p_volume, 33); e.prog(7); e.prog(3);
        check(!on && !e.at(0, 0).on && std::fabs(e.p->get(p_s1_pitch) - 77) < 0.01 && std::fabs(e.p->get(p_volume) - 33) < 0.01, "an edited pattern keeps its edits when a program comes back: pitch %.0f, volume %.0f", e.p->get(p_s1_pitch), e.p->get(p_volume));
        check(std::fabs(e.p->get(p_e_pitch) - 77) < 0.01, "and the panel's knob shows them (%.0f)", e.p->get(p_e_pitch));
        e.press(p_shift); e.press(p_st1 + 15); check(e.at(0, 0).on && std::fabs(e.p->get(p_s1_pitch) - was) < 0.01, "Reload Pattern takes them back: pitch %.1f", e.p->get(p_s1_pitch));
        Rig run; run.prog(0); run.put(p_play, 1); run.beats(1); run.prog(9); check(run.p->getBool(p_play) && run.p->run_ && run.p->cur_ == 0, "a program picked while it plays does not stop it (%.0f)", run.p->cur_ + 1); run.beats(15.1); check(run.p->cur_ == 9, "and follows at the end: pattern %.0f", run.p->cur_ + 1);
    }
    if (part(6))        // the saved project
    {
        Rig a; a.prog(5); a.pick(3); for (int i : {1, 3, 6}) a.press(p_st1 + i); a.put(p_oh_decay, 91); a.put(p_lane, kStepLanes + Pitch); a.runN(1024); a.put(p_f1 + 2, 0.7f); a.runN(1024); a.put(p_sf1 + 1, 7 / 64.0f); a.runN(1024); a.put(p_volume, 61); a.put(p_g8_1 + 4, a.p->getBool(p_g8_1 + 4) ? 0.0f : 1.0f); a.runN(1024);
        a.put(p_pattern, 20); a.runN(512); a.pick(kAccent); a.press(p_st1 + 5); a.put(p_pattern, 6); a.run(2.5);
        const auto d = a.save(); Rig b; b.load(d); b.run(2.5);
        check(b.p->bank_.now[5].same(a.p->bank_.now[5]) && b.p->bank_.now[19].same(a.p->bank_.now[19]) && !b.p->bank_.now[5].same(Rig().p->bank_.now[5]) && b.p->bank_.now[19].get(kAccent, 5).on != Rig().p->bank_.now[19].get(kAccent, 5).on && b.p->bank_.song[1].pattern.load() == 7, "edited patterns, motion and the song come back (%.0f bytes)", (double)d.size());
        a.clear(); b.clear(); for (Rig* r : {&a, &b}) { r->p->rng_ = Rng(); r->p->fresh_ = true; r->put(p_play, 1); r->beats(16); }
        double diff = 0; for (size_t i = 0; i + 22050 < a.L.size(); i += 22050) diff = std::max(diff, std::fabs(db(rms(a.L, i, i + 22050)) - db(rms(b.L, i, i + 22050)))); check(diff < 2.5, "and sound the same: beat by beat within %.2f dB", diff);
        Rig e; const size_t fresh = e.save().size(); check(fresh < 12000, "a fresh project is %.0f bytes", (double)fresh);
        for (int i = 0; i < 64; ++i) { Pattern& q = e.p->bank_.now[i]; for (int s = 0; s < 64; ++s) { for (int p = 0; p < kParts; ++p) q.put(p, s, Step(e.p->rng_.next())); for (int k = 0; k < kMoves; ++k) q.setMotion(k, s, 1 + (int)(e.p->rng_.next() % 128)); } e.p->bank_.written[i].copy(q); }
        const auto full = e.save(); Rig f; f.load(full); bool ok = true; for (int i = 0; i < 64; ++i) ok = ok && f.p->bank_.now[i].same(e.p->bank_.now[i]) && f.p->bank_.written[i].same(e.p->bank_.now[i]); check(ok, "64 full patterns, twice, come back too (%.0f kB)", full.size() / 1024.0);
        for (size_t cut : {(size_t)20, d.size() / 2, d.size() - 3}) { Rig g; g.load(std::vector<uint8_t>(d.begin(), d.begin() + (long)cut)); g.put(p_play, 1); g.run(0.3); if (!finite(g.L)) check(false, "a cut project is harmless (%.0f bytes)", (double)cut); }
        auto bad = d; for (size_t i = bad.size() - std::min<size_t>(600, bad.size() / 2); i < bad.size(); ++i) bad[i] = (uint8_t)e.p->rng_.next(); Rig g; g.load(bad); g.put(p_play, 1); g.run(2); check(finite(g.L) && peak(g.L) <= 1.0, "a damaged project is harmless: peak %.2f", peak(g.L));
        Rig run; run.put(p_play, 1); run.run(1); const auto live = run.save(); Rig back; back.load(live); back.clear(); back.run(2.5); check(peak(back.L) < 0.001 && !back.p->getBool(p_play), "a project saved while it played opens stopped (%.4f)", peak(back.L));
    }
    if (part(7))        // recording
    {
        Rig r; r.bare(); r.put(p_knobs, 0); r.press(p_rec); r.hit(0, 127); r.runN(500); r.press(p_tap); r.hit(0, 100); r.runN(500); check(r.at(0, 0).on && !r.at(0, 1).on && r.at(0, 2).on && !r.at(0, 3).on, "step recording: hit, Rest, hit (cursor %.0f)", r.p->cursor_ + 1);
        r.press(p_keyb); r.press(p_st1 + 10); check(r.at(0, 3).on && r.at(0, 3).pitch == 7, "a key of the row records its pitch: %+.0f st", r.at(0, 3).pitch);
        Rig l; l.bare(); l.put(p_play, 1); l.put(p_rec, 1); l.beats(1.03); l.hit(1); l.beats(0.68); l.hit(2); l.beats(0.3);
        check(l.at(1, 4).on && l.at(2, 7).on, "realtime recording lands on the nearest step: 5 and 8");
        Rig e; e.bare(); e.put(p_play, 1); e.put(p_rec, 1); e.beats(0.97); e.clear(); e.hit(0); e.beats(0.32); check(onsets(e.L, e.sr).size() == 1 && e.at(0, 4).on, "a hit played just early is not heard twice (%.0f)", (double)onsets(e.L, e.sr).size());
        e.on(46); e.beats(0.7); e.hit(1); e.off(46); e.beats(0.3); bool acc = false; for (int i = 0; i < 16; ++i) acc |= e.at(kAccent, i).on && e.at(1, i).on; check(acc, "a hit with pad 11 held records an accent too");
        Rig m; m.bare(); m.steps(0, {0, 2, 4, 6, 8, 10, 12, 14}); m.pick(0); m.put(p_play, 1); m.put(p_rec, 1); m.beats(0.5); for (int i = 0; i < 20; ++i) { m.put(p_e_pitch, 20 + 3.0f * i); m.beats(0.1); } m.beats(5); m.put(p_rec, 0); m.beats(0.5);
        int lanes = 0; for (int i = 0; i < 16; ++i) lanes += m.p->pat().motion(Pitch, i) > 0; check(lanes == 16 && m.p->getInt(p_s1_mot) == 1, "a knob turned while recording fills its motion lane: %.0f steps, Motion Seq %.0f", lanes, m.p->getInt(p_s1_mot));
        m.clear(); m.put(p_stop, 1); m.runN(200); m.put(p_play, 1); m.beats(4); double lo = 1e9, hi = 0; for (int i = 0; i < 8; ++i) { const double f = centroid(m.L, (size_t)(200 + i * 11025), 2048); lo = std::min(lo, f); hi = std::max(hi, f); } check(hi > 1.6 * lo, "and plays back: from %.0f to %.0f Hz", lo, hi);
        m.put(p_rec, 1); m.beats(0.2); m.put(p_dtime, 30); m.beats(4.5); lanes = 0; for (int i = 0; i < 16; ++i) lanes += m.p->pat().motion(kDelayMoves + 1, i) > 0; check(lanes == 16 && m.p->getInt(p_dtype) == 1, "the delay's knobs too: %.0f steps, Delay Type %.0f", lanes, m.p->getInt(p_dtype));
        Rig t; t.bare(); t.put(p_s1_mot, 2); t.steps(0, {0, 8}); t.p->pat().setMotion(Pitch, 0, 40); t.p->pat().setMotion(Pitch, 3, 128); t.put(p_play, 1); t.beats(1); Knobs kn[kSounds]; Mix mx; t.p->tone(kn, mx); const float a = kn[0].v[Pitch]; t.beats(1.2); t.p->tone(kn, mx); check(std::fabs(a - 39 / 127.0f) < 0.01f && std::fabs(kn[0].v[Pitch] - 0.6f) < 0.01f, "Trig Hold takes the value where a hit is and holds it: %.2f, then the knob's %.2f", a, kn[0].v[Pitch]);
    }
    if (part(8))        // the panel
    {
        Rig r; r.bare(); r.pick(0); r.press(p_st1 + 2); r.run(0.03); check(r.at(0, 2).on && r.lamp(2) == 1 && r.p->getBool(p_g1_1 + 2), "a step key switches its step on, lights, and shows in the grid (%.0f)", r.lamp(2)); r.press(p_st1 + 2); r.run(0.03); check(!r.at(0, 2).on && r.lamp(2) == 0, "and off (%.0f)", r.lamp(2));
        r.press(p_g3_1 + 5); r.run(0.03); check(r.at(2, 5).on && r.p->part_ == 2 && r.lamp(5) == 1, "a grid cell does the same and picks its part (%.0f)", r.p->part_ + 1); r.press(p_g3_1 + 5);
        r.clear(); r.press(p_pk1 + 1); r.run(0.1); check(peak(r.L) > 0.05 && r.p->part_ == 1 && r.p->getInt(p_part) == 1 && r.partLamp(1) >= 1, "a part key plays and picks (%.2f)", peak(r.L)); r.run(0.2); check(r.partLamp(1) == 1 && r.partLamp(0) == 0, "its lamp stays on (%.0f)", r.partLamp(1));
        r.put(p_e_decay, 44); r.runN(200); check(std::fabs(r.p->get(p_s2_decay) - 44) < 0.01, "the panel's knob turns the chosen part (%.0f)", r.p->get(p_s2_decay)); r.put(p_s2_pan, -30); r.runN(200); check(std::fabs(r.p->get(p_e_pan) + 30) < 0.01, "and follows it (%.0f)", r.p->get(p_e_pan));
        r.press(p_next); check(r.p->part_ == 2 && std::fabs(r.p->get(p_e_decay) - 6) < 0.01, "the arrow goes to part %.0f with its own sound", r.p->part_ + 1); r.press(p_prev); r.press(p_prev); r.press(p_prev); check(r.p->part_ == kAccent, "and round to Accent (%.0f)", r.p->part_ + 1); r.run(0.05); r.put(p_e_level, 33); r.runN(200); check(std::fabs(r.p->get(p_acc) - 33) < 0.01, "where Level is the accent (%.0f)", r.p->get(p_acc)); r.put(p_e_pitch, 50); r.run(0.05); check(r.p->get(p_e_pitch) == 0 || r.text(p_info) == "Accent has only a Level", "and the others say so"); r.pick(0);
        r.press(p_right); r.press(p_st1); check(r.p->getInt(p_view) == 2 && r.at(0, 16).on, "Select shows bar %.0f", r.p->getInt(p_view)); r.press(p_left);
        r.press(p_shift); r.press(p_st1 + 1); check(r.p->getInt(p_s1_len) == 32 && r.p->getInt(p_cp_len) == 32 && r.p->getInt(p_acclen) == 32 && !r.p->getBool(p_shift), "Shift + 2: every part %.0f steps, Shift goes out", r.p->getInt(p_s1_len));
        r.press(p_shift); r.press(p_st1 + 6); check(r.p->getInt(p_scale) == 2, "Shift + 7: triplets (%.0f)", r.p->getInt(p_scale)); r.put(p_scale, 0); r.runN(200);
        r.press(p_shift); r.press(p_st1 + 7); r.put(p_dial, 0.4f); r.runN(200); check(r.p->getInt(p_swing) == 60, "Shift + 8: the dial turns swing (%.0f)", r.p->getInt(p_swing));
        r.p->pat().put(0, 16, Step()); r.steps(0, {0, 5}); r.press(p_shift); r.press(p_st1 + 8); r.put(p_dial, 18 / 32.0f); r.runN(200); check(r.at(0, 2).on && r.at(0, 7).on && !r.at(0, 0).on, "Shift + 9: the dial moves the part");
        r.press(p_shift); r.press(p_st1 + 9); r.pick(1); r.steps(1, {16}); r.press(p_shift); r.press(p_st1 + 12); check(r.at(1, 2).on && r.at(1, 7).on && !r.at(1, 16).on && std::fabs(r.p->get(p_s2_decay) - 6) < 0.01, "copy part 1, paste into part 2, sound and all");
        r.press(p_shift); r.press(p_st1 + 14); check(!r.at(1, 2).on && r.at(1, 16).on, "Undo"); r.press(p_shift); r.press(p_st1 + 11); check(!r.at(1, 16).on, "Clear Part"); r.pick(0);
        const float hat = r.p->get(p_ch_pitch); r.press(p_shift); r.press(p_st1 + 9); r.pick(Closed); r.press(p_shift); r.press(p_st1 + 12); check(r.at(Closed, 2).on && r.p->get(p_ch_pitch) == hat, "a hat takes a synth's steps, not its sound"); r.pick(0);
        r.press(p_shift); r.press(p_st1 + 13); int n = 0; for (int i = 0; i < 32; ++i) n += r.at(0, i).on; check(n > 5, "Random part: %.0f hits", n);
        r.put(p_mode, 0); r.put(p_row, 4); r.runN(200); r.press(p_st1 + 5); r.put(p_dial, (7 + 24) / 48.0f); r.runN(200); check(r.at(0, 5).on && r.at(0, 5).pitch == 7, "Pitch row: a key picks the step, the dial sets %+.0f", r.at(0, 5).pitch);
        r.put(p_row, 3); r.runN(200); r.put(p_dial, 1.0f); r.runN(200); check(r.at(0, 5).level == 127, "Level row: the dial sets %.0f", r.at(0, 5).level);
        r.press(p_down); r.press(p_down); r.press(p_down); check(r.p->getInt(p_row) == 1, "Row keys go round: %.0f", r.p->getInt(p_row));
        r.press(p_write); r.put(p_dial, 50 / 63.0f); r.runN(200); r.press(p_write); check(r.p->cur_ == 50 && r.p->bank_.now[50].get(0, 5).pitch == 7 && r.p->getInt(p_pattern) == 51, "WRITE to another place goes there: pattern %.0f", r.p->cur_ + 1);
        r.put(p_protect, 1); r.runN(200); r.press(p_shift); r.press(p_st1 + 11); r.run(0.03); check(r.at(0, 5).on && r.text(p_info) == "Protected", "Protect stops Clear Part"); r.put(p_protect, 0); r.runN(200);
        r.press(p_patset); r.press(p_st1 + 4); check(r.p->cur_ == 52, "Pattern Set: key 5 in bank d is pattern %.0f", r.p->cur_ + 1); r.press(p_left); r.press(p_st1); check(r.p->cur_ == 32, "Select changes the bank: %.0f", r.p->cur_ + 1); r.press(p_patset); r.press(p_view);
        r.put(p_view, 1); r.plain(0, 50, 60); r.press(p_keyb); r.clear(); r.press(p_st1 + 15); r.runN(2000); r.run(0.5); const double f = peakHz(r.L, 0); check(std::fabs(f / pitchHz(0.5f) / 2 - 1) < 0.02, "Keyboard: key 16 is an octave over key 4 (%.0f Hz)", f); r.press(p_keyb);
        r.press(p_mutek); r.press(p_pk1 + 3); r.run(0.05); check(r.p->getBool(p_s4_mute) && r.partLamp(3) == 0 && r.partLamp(2) == 1, "Mute: the part keys mute (%.0f)", r.p->getBool(p_s4_mute)); r.press(p_pk1 + 3); r.press(p_mutek); r.press(p_pk1 + 12); check(r.p->getBool(p_ring1), "the Ring 1 key"); r.press(p_pk1 + 12);
        r.press(p_kw); check(r.p->getInt(p_s1_wave) == 1, "Wave goes to the next one (%.0f)", r.p->getInt(p_s1_wave)); r.press(p_km); r.press(p_km); check(r.p->getInt(p_s1_mot) == 2, "Motion Seq to Trig Hold (%.0f)", r.p->getInt(p_s1_mot)); r.press(p_kd); check(r.p->getInt(p_dtype) == 0, "Delay Type goes round (%.0f)", r.p->getInt(p_dtype));
        r.put(p_lane, 1); r.run(0.05); r.put(p_f1, 0.75f); r.run(0.05); check(r.at(0, 0).pitch == 12 && r.text(p_f1) == "+12", "a pitch fader: %+.0f", r.at(0, 0).pitch);
        r.put(p_e_pitch, 25); r.run(0.05); check(r.text(p_info).find("Pitch  99 Hz") != std::string::npos, "the read-out names what you turn"); std::printf("      \"%s\", then \"", r.text(p_info).c_str()); r.run(2.5); std::printf("%s\"\n", r.text(p_info).c_str());
        check(r.p->getInt(p_d2) != 0 && r.p->getInt(p_d3) != 0, "the digits fall back to the pattern");
        size_t longest = 0; std::string which; for (int i = 0; i < Count; ++i) for (float x = 0; x <= 1.0f; x += 0.01f) { const float v = r.p->param(i).toPlain(x); std::string s; if (!r.p->formatValue(i, v, s)) s = r.p->param(i).display(v); if (s.size() > longest) { longest = s.size(); which = s; } } check(longest <= 32, "value texts fit the host's 32 letters: longest %.0f", (double)longest); std::printf("      \"%s\"\n", which.c_str());
    }
    if (part(9))        // notes from outside
    {
        auto plays = [](int notes, int note, int ch, int only_) { Rig r; r.bare(); r.put(p_notes, (float)notes); r.put(p_chan, (float)only_); r.runN(200); r.on(note, 100, ch); r.runN(700); for (int q = 0; q < kSounds; ++q) if (r.p->clock_ - r.p->flash_[q] < 0.5 && r.p->flash_[q] > 0) return q; return -1; };
        bool ok = true; for (int q = 0; q < kSounds; ++q) ok = ok && plays(0, 36 + q, 3, 0) == q && plays(1, kClassic[q], 0, 0) == q; check(ok, "pads from note 36, and the usual drum notes");
        check(plays(0, 36, 3, 2) == -1 && plays(0, 36, 1, 2) == 0 && plays(2, 72, 0, 0) == 0 && plays(0, 72, 0, 0) == 0 && plays(0, 20, 0, 0) == -1, "channels, Chromatic, and the keys above the pads");
        Rig t; t.bare(); t.put(p_notes, 3); t.on(43); t.runN(500); check(t.p->cur_ == 7, "Pattern notes: pattern %.0f", t.p->cur_ + 1); t.put(p_notes, 4); t.on(38); t.runN(500); check(t.p->getBool(p_s3_mute), "Mute notes");
        Rig v; v.bare(); v.hit(0, 127); v.run(0.2); const double a = peak(v.L); v.clear(); v.hit(0, 40); v.run(0.2); check(db(a / peak(v.L)) > 5, "velocity: 127 is %.1f dB over 40", db(a / peak(v.L))); v.put(p_velo, 0); v.clear(); v.hit(0, 40); v.run(0.2); const double b = peak(v.L); v.clear(); v.hit(0, 127); v.run(0.2); check(std::fabs(db(b / peak(v.L))) < 0.3, "Velo 0: every hit the same (%.2f dB)", db(b / peak(v.L)));
        Rig f; f.bare(); f.put(p_knobs, 0); f.hit(5); f.run(0.05); check(f.p->part_ == 5 && f.p->getInt(p_part) == 5 && std::fabs(f.p->get(p_e_level) - f.p->get(p_n2_level)) < 0.01, "the knobs follow the pad you hit (%.0f)", f.p->part_ + 1); f.put(p_knobs, 1); f.runN(200); f.hit(0); f.run(0.05); check(f.p->part_ == 5, "or stay (%.0f)", f.p->part_ + 1);
    }
    if (part(10))       // the song
    {
        Rig r; r.bare(); r.steps(0, {0}); r.put(p_pattern, 42); r.runN(300); r.steps(0, {0, 8}); r.plain(0);
        for (int i = 0; i < 3; ++i) { r.p->bank_.song[i].pattern = (uint8_t)(i == 1 ? 42 : 41); r.p->bank_.song[i].repeats = (uint8_t)(i == 1 ? 1 : 2); r.p->bank_.song[i].ofs = (int8_t)(i * 5); } r.p->bank_.song[3].pattern = 0;
        r.put(p_song, 1); r.runN(200); std::vector<int> seen; r.put(p_play, 1); r.beats(0.1); for (int i = 0; i < 7; ++i) { r.beats(2); seen.push_back(r.p->cur_); r.beats(2); }
        check(seen == std::vector<int>({40, 40, 41, 40, 40, 40, 40}), "a song: 41 41 42 41 41 and round again"); check(r.p->slot_ == 1, "and on to the second place again (%.0f)", r.p->slot_ + 1);
        Rig h; h.load(r.save()); h.run(2.2); h.ppq = 9; h.playing = true; h.runN(600); check(h.p->cur_ == 41 && h.p->slot_ == 1 && h.p->songOfs_ == 5, "the MPC started in bar 3: place %.0f, pattern %.0f", h.p->slot_ + 1, h.p->cur_ + 1); h.ppq = 21; h.runN(600); check(h.p->slot_ == 0 && h.p->rep_ == 0, "bar 6 is the song's start again (place %.0f, round %.0f)", h.p->slot_ + 1, h.p->rep_ + 1);
    }
    if (part(11))       // every pattern
    {
        double lo = 99, hi = -99, top = 0, bal = 0, dc = 0; bool ok = true; int off = 0;
        for (int i = 0; i < kFactoryCount; ++i)
        {
            Rig r; r.prog(i); r.clear(); r.put(p_play, 1); r.beats(16); const double x = db(std::sqrt((std::pow(rms(r.L), 2) + std::pow(rms(r.R), 2)) / 2)); lo = std::min(lo, x); hi = std::max(hi, x); top = std::max({top, peak(r.L), peak(r.R)}); const double b = std::fabs(db(rms(r.L) / rms(r.R))); if (b > bal) { bal = b; off = i + 1; } ok = ok && finite(r.L) && finite(r.R);
            double s = 0; for (float v : r.L) s += v; dc = std::max(dc, std::fabs(s / r.L.size()));
        }
        check(ok && hi - lo < 7 && top <= 1.0, "all patterns play: %.1f to %.1f dB", lo, hi); check(bal < 3 && dc < 0.005, "left and right within %.1f dB (pattern %.0f)", bal, off); check(top < 0.99, "peak %.2f, DC %.4f", top, dc);
        for (double sr : {48000.0, 96000.0}) { Rig r; r.sr = sr; r.p->internalSetSampleRate(sr); r.p->internalResume(); r.prog(1); r.put(p_play, 1); r.beats(4); check(finite(r.L) && db(rms(r.L)) > -40, "at %.0f Hz: %.1f dB", sr, db(rms(r.L))); }
    }
    if (part(12))       // hands everywhere at once, and what the host hears of it
    {
        Rng g; Rig r; r.sizes = [&g] { return 1 + (int)(g.next() % 512); }; bool ok = true; double top = 0;
        for (int i = 0; i < 6000; ++i)
        {
            for (int k = 0; k < 3; ++k) r.p->setNormalised((int)(g.next() % kLive), g.uni());
            if (g.next() % 3 == 0) r.on((int)(g.next() % 128), 1 + (int)(g.next() % 127), (int)(g.next() % 16));
            if (g.next() % 3 == 0) r.off((int)(g.next() % 128), (int)(g.next() % 16));
            if (g.next() % 40 == 0) r.playing = !r.playing;
            if (g.next() % 60 == 0) r.ppq = g.uni() * 400 - 4;
            if (g.next() % 50 == 0) r.bpm = 20 + 280 * g.uni();
            if (g.next() % 200 == 0) r.prog((int)(g.next() % kFactoryCount));
            if (g.next() % 300 == 0) { const auto d = r.save(); r.load(d); }
            r.runN(1 + (long)(g.next() % 700)); ok = ok && finite(r.L) && finite(r.R); top = std::max(top, peak(r.L)); r.clear();
        }
        check(ok && top <= 1.01, "6000 rounds of random hands, notes, jumps and loads: peak %.2f", top);
        AEffect* e = gc::PresetReporting<TribalDrumz>::create(countingHost); HostCount& h = HostCount::it();
        e->dispatcher(e, effOpen, 0, 0, nullptr, 0); e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100); e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0); e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
        float a[128], b[128]; float* o[2] = {a, b}; auto go = [&](double s) { for (long n = (long)(s * 44100 / 128); n > 0; --n) e->processReplacing(e, nullptr, o, 128); };
        e->dispatcher(e, effSetProgram, 0, 0, nullptr, 0); go(1.9); check(h.early == 0, "silent to the host for 2 s after opening (%.0f)", (double)h.early); h.open = true; go(2); h.all = 0; go(2); check(h.all == 0, "at rest it tells the host nothing (%.0f, last parameter %.0f)", (double)h.all, h.last);
        e->setParameter(e, p_play, 1); go(1); h.all = 0; go(4); check(h.all / 4.0 < 300, "while a pattern plays: %.0f values a second", h.all / 4.0);
        std::this_thread::sleep_for(std::chrono::milliseconds(2100)); h.all = 0; e->dispatcher(e, effSetProgram, 0, 6, nullptr, 0); go(0.05); check(h.all > 200, "a program is reported at once (%.0f)", (double)h.all); e->dispatcher(e, effClose, 0, 0, nullptr, 0);
    }
    if (part(13))       // the player's own pads (the PADS page)
    {
        auto padfile = [] { std::remove("./pads.dat"); };
#if defined(_WIN32)
        _putenv_s("MPC_PLUGIN_FOLDER", ".");
#else
        setenv("MPC_PLUGIN_FOLDER", ".", 1);
#endif
        padfile();
        {
            Rig r; r.bare(); r.run(0.1);
            auto pad = [&](int s) { return r.p->getInt(p_pad0 + s); };
            auto sounds = [&](int note, int s) { r.run(0.2); const double was = r.p->flash_[s]; r.on(note); r.run(0.05); r.off(note); r.run(0.05); return r.p->flash_[s] != was; };
            auto learn = [&](int s, int note) { r.put(p_learn, (float)(s + 1)); r.run(0.05); r.on(note); r.run(0.05); r.off(note); r.run(0.05); };
            check(pad(0) == 36 && pad(1) == 37 && pad(9) == 45 && r.text(p_pad0) == "A01", "the read-outs start as built");
            learn(0, 37);
            check(r.p->getInt(p_learn) == 0 && pad(0) == 37 && pad(1) == 36 && sounds(37, 0) && sounds(36, 1), "two sounds swap, on the screen and in the sound");
            r.prog(3); r.run(0.1); check(pad(0) == 37 && sounds(37, 0), "a program keeps the pads");
            learn(9, 63); check(pad(9) == 63 && sounds(63, 9) && r.text(p_pad0 + 9) == "B12", "a pad from the keyboard's range");
            const auto state = r.save();
            r.put(p_learn, (float)(kSounds + 1)); r.run(0.1);
            check(r.p->getInt(p_learn) == 0 && pad(0) == 36 && pad(9) == 45 && sounds(36, 0), "Reset All");
            r.p->padsAsBuilt(); r.load(state); r.run(0.1); check(pad(0) == 37 && pad(9) == 63 && r.p->getInt(p_learn) == 0, "a project brings its pads back");
            std::vector<uint8_t> extra, old; r.p->saveExtraState(extra); r.p->bank_.save(*r.p, old);
            check(extra.size() == old.size() + 132, "the pads are appended behind the bank");
            r.p->padsAsBuilt(); r.p->loadExtraState(old.data(), old.size()); r.run(0.1); check(pad(0) == 36 && pad(9) == 45, "an old project's state loads, pads as built");
            r.put(p_notes, (float)NClassic); r.load(state); r.put(p_notes, (float)NClassic); r.run(0.1); check(sounds(36, 0), "the other MIDI note modes keep their notes");
            r.put(p_notes, (float)NPads); r.put(p_learn, 3); r.run(10.5); check(r.p->getInt(p_learn) == 0, "a forgotten wait ends");
            r.put(p_base, 48); r.run(0.1); check(pad(0) == 49 && sounds(49, 0), "the map follows First Pad");
            r.put(p_base, 36); r.run(0.3);
        }
        { Rig r; r.run(0.1); check(r.p->getInt(p_pad0) == 37, "a new instance starts with the player's pads"); }
        padfile();
    }
    if (part(14))       // what it costs (alone)
    {
        double worst = 0; int which = 0;
        for (int i = 0; i < kFactoryCount; ++i)
        {
            Rig r; r.prog(i); r.put(p_play, 1); r.beats(1); r.clear(); const auto a = std::chrono::steady_clock::now(); r.beats(8);
            const double c = std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count() / 4.0 * 100; if (c > worst) { worst = c; which = i; }
        }
        check(worst < 4, "costs at most %.2f%% of one core of this computer (pattern %.0f)", worst, which + 1);
    }
    return fails;
}

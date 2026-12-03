// Callsign hints: the engine's heard-station list, and weak directed frames
// to a known callsign decoding more often with hints, with no wrong frame on
// unknown stations or on noise. Synthetic Normal-speed audio, fixed seeds.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "js8core/decoder.hpp"
#include "js8core/protocol/costas.hpp"
#include "js8core/protocol/varicode.hpp"
#include "../src/engine/callsign_hints.hpp"

using namespace js8core;
namespace varicode = protocol::varicode;

namespace {

constexpr int kRate = 12000;
constexpr int kSymbolSamples = 1920;
constexpr double kNoiseSigma = 300.0;
constexpr double kPi = 3.14159265358979323846;

// Directed frame as sent: type 3, from, to, command 31 (free text), number 0.
std::string directed_frame(std::string const& from, std::string const& to) {
  std::uint64_t const value =
      (std::uint64_t{3} << 61) |
      (std::uint64_t{varicode::pack_callsign(from, nullptr)} << 33) |
      (std::uint64_t{varicode::pack_callsign(to, nullptr)} << 5) | 31u;
  return varicode::pack72bits(value, 0);
}

// The same with the "/P" flag on the from callsign (extra byte bit 7).
std::string directed_frame_portable(std::string const& from, std::string const& to) {
  std::uint64_t const value =
      (std::uint64_t{3} << 61) |
      (std::uint64_t{varicode::pack_callsign(from, nullptr)} << 33) |
      (std::uint64_t{varicode::pack_callsign(to, nullptr)} << 5) | 31u;
  return varicode::pack72bits(value, 0x80);
}

struct Signal {
  std::string frame;
  double frequency;
};

// Gaussian noise from mt19937 (Box-Muller), the same on every standard library.
class Noise {
 public:
  explicit Noise(unsigned seed) : rng_(seed) {}
  double operator()() {
    double const u1 = (rng_() + 1.0) / 4294967297.0;
    double const u2 = (rng_() + 1.0) / 4294967297.0;
    return kNoiseSigma * std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * kPi * u2);
  }

 private:
  std::mt19937 rng_;
};

// 15 seconds of audio with the signals at `snr` dB in 2500 Hz, decoded once
// without and once with hints. Returns the decoded frame texts of each run.
std::pair<std::set<std::string>, std::set<std::string>> decode_both(
    std::vector<Signal> const& signals, double snr, unsigned seed,
    std::uint32_t own, std::vector<std::uint32_t> const& heard,
    std::vector<float> const& heard_dt = {},
    std::vector<std::uint64_t> const& texts = {},
    std::vector<float> const& text_dt = {},
    std::vector<std::string> const& heartbeats = {}) {
  Noise noise(seed);
  std::vector<double> mix(15 * kRate);
  for (auto& v : mix) v = noise();
  double const amp = std::sqrt(2.0 * kNoiseSigma * kNoiseSigma * (2500.0 / 6000.0) *
                               std::pow(10.0, snr / 10.0));
  auto const& costas = protocol::costas(protocol::CostasType::Original);
  for (auto const& signal : signals) {
    int tones[79];
    legacy_encode(3, costas, signal.frame.c_str(), tones);
    double phase = 0.0;
    int const start = kRate / 2 + 2400;
    for (int symbol = 0; symbol < 79; ++symbol) {
      double const step = 2.0 * kPi * (signal.frequency + tones[symbol] * 6.25) / kRate;
      for (int i = 0; i < kSymbolSamples; ++i) {
        mix[static_cast<std::size_t>(start + symbol * kSymbolSamples + i)] += amp * std::sin(phase);
        phase += step;
      }
    }
  }

  DecodeState state;
  state.samples.assign(static_cast<std::size_t>(kJs8NtMax * kJs8RxSampleRate), 0);
  for (std::size_t i = 0; i < mix.size(); ++i) {
    state.samples[i] = static_cast<std::int16_t>(std::lround(std::fmax(-32768.0, std::fmin(32767.0, mix[i]))));
  }
  state.params.nfa = 200;
  state.params.nfb = 2500;
  state.params.nfqso = 1500;
  state.params.nsubmodes = 1 << 0;
  state.params.kposA = 0;
  state.params.kszA = 15 * kRate;

  auto run = [&] {
    std::set<std::string> texts;
    legacy_decode(state, [&](events::Variant const& event) {
      if (auto const* decoded = std::get_if<events::Decoded>(&event)) texts.insert(decoded->data);
    });
    return texts;
  };
  auto const plain = run();
  state.hint_own_call = own;
  state.hint_heard_calls = heard;
  state.hint_heard_dt = heard_dt;
  state.hint_heard_texts = texts;
  state.hint_heard_text_dt = text_dt;
  state.hint_heard_heartbeats = heartbeats;
  auto const hinted = run();
  return {plain, hinted};
}

// The engine's heard-station list and own callsign.
int test_heard_list() {
  int failures = 0;
  auto check = [&](bool ok, char const* what) {
    if (!ok) {
      ++failures;
      std::printf("FAIL: %s\n", what);
    }
  };
  auto decoded = [](std::string frame, int type, float xdt = 0.0f) {
    events::Decoded d;
    d.data = std::move(frame);
    d.type = type;
    d.xdt = xdt;
    return d;
  };
  auto packed = [](char const* call) { return varicode::pack_callsign(call, nullptr); };
  using Clock = CallsignHints::Clock;
  Clock::time_point const t0{};

  CallsignHints hints;
  DecodeState task;
  hints.set_own("N0OWN");
  hints.fill(task, t0);
  check(task.hint_own_call == packed("N0OWN"), "own callsign packed");
  check(task.hint_heard_calls.empty(), "nothing heard yet");
  hints.set_own("VE3/N0OWN");
  hints.fill(task, t0);
  check(task.hint_own_call == 0, "compound own callsign turns own hints off");
  hints.set_own("");
  hints.fill(task, t0);
  check(task.hint_own_call == 0, "empty own callsign turns own hints off");

  hints.note(decoded(directed_frame("W2XYZ", "N0OWN"), 3), t0);
  hints.note(decoded(varicode::pack_compound_frame("K1ABC", 0, 0, 0), 3), t0);
  hints.note(decoded(directed_frame("G4DEF", "N0OWN"), 7), t0);  // data flag
  hints.note(decoded(directed_frame("<....>", "N0OWN"), 3), t0);  // placeholder
  hints.fill(task, t0);
  check(task.hint_heard_calls.size() == 2, "directed and heartbeat senders kept, data and placeholder ignored");
  check(task.hint_heard_calls.size() == 2 && task.hint_heard_calls[0] == packed("K1ABC") &&
            task.hint_heard_calls[1] == packed("W2XYZ"),
        "newest first");

  hints.note(decoded(directed_frame("W2XYZ", "K1ABC"), 1), t0 + std::chrono::minutes(1));
  hints.fill(task, t0 + std::chrono::minutes(1));
  check(task.hint_heard_calls.size() == 2 && task.hint_heard_calls[0] == packed("W2XYZ"),
        "heard again moves to the front without a duplicate");

  hints.fill(task, t0 + std::chrono::minutes(Js8Engine::kHintHeardMinutes) + std::chrono::seconds(30));
  check(task.hint_heard_calls.size() == 1 && task.hint_heard_calls[0] == packed("W2XYZ"),
        "stations older than the window expire");

  for (std::size_t i = 0; i < CallsignHints::kMaxHeard + 4; ++i) {
    std::string call = "K" + std::to_string(i % 10) + "A" + std::string(1, static_cast<char>('A' + i % 26)) +
                       std::string(1, static_cast<char>('A' + i / 26));
    hints.note(decoded(directed_frame(call, "N0OWN"), 3), t0 + std::chrono::minutes(2));
  }
  hints.fill(task, t0 + std::chrono::minutes(2));
  check(task.hint_heard_calls.size() == CallsignHints::kMaxHeard, "at most kMaxHeard stations");

  // "/P" flags and times (hint time check).
  CallsignHints timed;
  timed.set_own("N0OWN/P");
  timed.note(decoded(directed_frame_portable("W2XYZ", "N0OWN"), 3, 0.30f), t0, 1000);
  timed.note(decoded(varicode::pack_compound_frame("K1ABC/P", 0, 0, 0), 3, -0.10f), t0, 0);
  timed.note(decoded(directed_frame("G4DEF", "N0OWN"), 3, 0.20f), t0, 0);
  DecodeState later;
  later.drift_ms_at_capture = 500;
  timed.fill(later, t0);
  check(later.hint_own_call == (packed("N0OWN") | kHintPortable), "own /P flag kept");
  check(later.hint_heard_calls.size() == 3 && later.hint_heard_dt.size() == 3,
        "times passed with the stations");
  if (later.hint_heard_calls.size() == 3 && later.hint_heard_dt.size() == 3) {
    check(later.hint_heard_calls[0] == packed("G4DEF"), "station without /P has no flag");
    check(later.hint_heard_calls[1] == (packed("K1ABC") | kHintPortable), "heartbeat /P flag kept");
    check(later.hint_heard_calls[2] == (packed("W2XYZ") | kHintPortable), "directed /P flag kept");
    // 0.30 s heard at a 1,000 ms correction, now 500 ms: expected at -0.20 s.
    check(std::abs(later.hint_heard_dt[2] - (-0.20f)) < 1e-4f, "time follows the clock correction");
    check(std::abs(later.hint_heard_dt[1] - 0.40f) < 1e-4f, "time heard with no correction");
  }
  timed.note(decoded(directed_frame("W2XYZ", "K1ABC"), 3, 0.10f), t0, 0);
  timed.fill(later, t0);
  check(later.hint_heard_calls.size() == 3 && later.hint_heard_calls[0] == packed("W2XYZ"),
        "same station without /P replaces the /P entry");

  // Stroked callsigns other than /P: kept as the 50-bit text received, only
  // from heartbeat/CQ (type 0) and identity (type 1) frames.
  CallsignHints stroked;
  stroked.note(decoded(varicode::pack_compound_frame("N3VDY/QRP", 0, 0, 0), 3, 0.40f), t0, 0);
  stroked.note(decoded(varicode::pack_compound_frame("VK4/KD6XU", 1, 0, 0), 3, 0.10f), t0, 0);
  stroked.note(decoded(varicode::pack_compound_frame("OZ/DK4NX", 2, 0, 0), 3, 0.10f), t0, 0);
  DecodeState texts_task;
  stroked.fill(texts_task, t0);
  check(texts_task.hint_heard_calls.empty(), "stroked callsigns are not plain heard calls");
  check(texts_task.hint_heard_texts.size() == 2 && texts_task.hint_heard_text_dt.size() == 2,
        "stroked callsigns from type 0 and 1 kept, type 2 (to-call) not");
  if (texts_task.hint_heard_texts.size() == 2) {
    check(texts_task.hint_heard_texts[0] == varicode::pack_alphanumeric50("VK4/KD6XU") &&
              texts_task.hint_heard_texts[1] == varicode::pack_alphanumeric50("N3VDY/QRP"),
          "stroked callsign kept exactly as received, newest first");
    check(std::abs(texts_task.hint_heard_text_dt[1] - 0.40f) < 1e-4f, "stroked callsign time kept");
  }

  // Heartbeat matching: heartbeat frames kept whole for kHeartbeatHours,
  // newest first; CQ frames (bit 15 of the number) and directed frames not.
  CallsignHints beats;
  std::string const hb1 = varicode::pack_compound_frame("K1ABC", 0, 100, 0);
  std::string const hb2 = varicode::pack_compound_frame("W2XYZ", 0, 200, 0);
  std::string const cq = varicode::pack_compound_frame("G4DEF", 0, 300 | (1u << 15), 0);
  beats.note(decoded(hb1, 3), t0);
  beats.note(decoded(cq, 3), t0);
  beats.note(decoded(directed_frame("VE3QRS", "N0OWN"), 3), t0);
  beats.note(decoded(hb2, 3), t0 + std::chrono::hours(1));
  beats.note(decoded(hb1, 3), t0 + std::chrono::hours(2));
  DecodeState beat_task;
  beats.fill(beat_task, t0 + std::chrono::hours(2));
  check(beat_task.hint_heard_heartbeats.size() == 2 && beat_task.hint_heard_heartbeats[0] == hb1 &&
            beat_task.hint_heard_heartbeats[1] == hb2,
        "heartbeats kept whole, newest first, heard again moves to the front; CQ and directed not");
  beats.fill(beat_task, t0 + std::chrono::hours(1 + CallsignHints::kHeartbeatHours) +
                            std::chrono::minutes(1));
  check(beat_task.hint_heard_heartbeats.size() == 1 && beat_task.hint_heard_heartbeats[0] == hb1,
        "heartbeats older than kHeartbeatHours expire");
  CallsignHints many;
  for (int i = 0; i < 200; ++i) {
    std::string call = std::string("K") + static_cast<char>('0' + i % 10) +
                       static_cast<char>('A' + i / 10) + static_cast<char>('A' + i % 26);
    many.note(decoded(varicode::pack_compound_frame(call, 0, static_cast<std::uint16_t>(i), 0), 3), t0);
  }
  DecodeState many_task;
  many.fill(many_task, t0);
  check(many_task.hint_heard_heartbeats.size() == CallsignHints::kMaxHeartbeats,
        "at most kMaxHeartbeats heartbeats");
  return failures;
}

}  // namespace

int main() {
  int const list_failures = test_heard_list();

  std::uint32_t const own = varicode::pack_callsign("N0OWN", nullptr);
  std::vector<std::uint32_t> heard;
  for (char const* call : {"K1ABC", "W2XYZ", "VE3QRS", "G4DEF", "JA1GHI", "DL2JKL"}) {
    heard.push_back(varicode::pack_callsign(call, nullptr));
  }

  int plain_hits = 0;
  int hinted_hits = 0;
  int wrong = 0;
  int lost = 0;
  int trials = 0;
  for (double snr : {-20.0, -21.0}) {
    for (unsigned seed = 1; seed <= 8; ++seed) {
      // A heard station calling me, and an unknown station calling another.
      std::vector<Signal> const signals = {
          {directed_frame("W2XYZ", "N0OWN"), 900.0},
          {directed_frame("KA9ZZZ", "WB8QQQ"), 1700.0},
      };
      auto const [plain, hinted] = decode_both(signals, snr, seed, own, heard);
      ++trials;
      plain_hits += static_cast<int>(plain.count(signals[0].frame));
      hinted_hits += static_cast<int>(hinted.count(signals[0].frame));
      for (auto const& text : hinted) {
        if (text != signals[0].frame && text != signals[1].frame) ++wrong;
      }
      for (auto const& text : plain) {
        if (!hinted.count(text)) ++lost;
      }
    }
  }

  // Hint time check: with W2XYZ expected 2 s away from where it sends
  // (+0.2 s), no hint result from W2XYZ is kept; plain decodes stay.
  int far_hits = 0;
  int far_plain_hits = 0;
  int near_hits = 0;
  std::vector<float> far_dt(heard.size(), 0.2f);
  std::vector<float> near_dt(heard.size(), 0.2f);
  far_dt[1] = 2.2f;
  for (double snr : {-20.0, -21.0}) {
    for (unsigned seed = 1; seed <= 8; ++seed) {
      std::vector<Signal> const signals = {{directed_frame("W2XYZ", "N0OWN"), 900.0}};
      auto const [plain_far, hinted_far] = decode_both(signals, snr, seed, own, heard, far_dt);
      far_plain_hits += static_cast<int>(plain_far.count(signals[0].frame));
      far_hits += static_cast<int>(hinted_far.count(signals[0].frame));
      auto const [plain_near, hinted_near] = decode_both(signals, snr, seed, own, heard, near_dt);
      near_hits += static_cast<int>(hinted_near.count(signals[0].frame));
    }
  }

  // Heard stroked callsign: a weak heartbeat from N3VDY/QRP decodes more
  // often with its text hint, an unknown stroked station's heartbeat gives no
  // wrong frame, and with N3VDY/QRP expected 2 s off no hint result is kept.
  std::vector<std::uint64_t> const texts = {varicode::pack_alphanumeric50("N3VDY/QRP")};
  int text_plain = 0;
  int text_hinted = 0;
  int text_far = 0;
  int text_wrong = 0;
  for (double snr : {-20.0, -21.0}) {
    for (unsigned seed = 1; seed <= 8; ++seed) {
      std::vector<Signal> const signals = {
          {varicode::pack_compound_frame("N3VDY/QRP", 0, 0, 0), 900.0},
          {varicode::pack_compound_frame("VE3/K1ZZZ", 0, 0, 0), 1700.0},
      };
      auto const [plain, hinted] = decode_both(signals, snr, seed, own, heard, {}, texts, {0.2f});
      text_plain += static_cast<int>(plain.count(signals[0].frame));
      text_hinted += static_cast<int>(hinted.count(signals[0].frame));
      for (auto const& text : hinted) {
        if (text != signals[0].frame && text != signals[1].frame) ++text_wrong;
      }
      auto const [plain_far, hinted_far] = decode_both(signals, snr, seed, own, heard, {}, texts, {2.2f});
      text_far += static_cast<int>(hinted_far.count(signals[0].frame));
    }
  }

  // Heartbeat matching: a weak heartbeat heard before decodes more often with
  // the heartbeat list, an unknown station's heartbeat gives no wrong frame.
  std::string const heard_beat = varicode::pack_compound_frame("N7EAL", 0, 1234, 0);
  std::vector<std::string> const beat_list = {
      heard_beat, varicode::pack_compound_frame("K1ABC", 0, 100, 0),
      varicode::pack_compound_frame("W2XYZ", 0, 200, 0)};
  int beat_plain = 0;
  int beat_listed = 0;
  int beat_wrong = 0;
  for (double snr : {-23.0, -24.0}) {
    for (unsigned seed = 1; seed <= 8; ++seed) {
      std::vector<Signal> const signals = {
          {heard_beat, 700.0},
          {varicode::pack_compound_frame("KA9ZZZ", 0, 555, 0), 1700.0},
      };
      auto const [plain, hinted] = decode_both(signals, snr, seed, 0, {}, {}, {}, {}, beat_list);
      beat_plain += static_cast<int>(plain.count(signals[0].frame));
      beat_listed += static_cast<int>(hinted.count(signals[0].frame));
      for (auto const& text : hinted) {
        if (text != signals[0].frame && text != signals[1].frame) ++beat_wrong;
      }
    }
  }

  int noise_decodes = 0;
  for (unsigned seed = 100; seed < 106; ++seed) {
    auto const [plain, hinted] = decode_both({}, 0.0, seed, own, heard, {}, texts, {0.2f}, beat_list);
    noise_decodes += static_cast<int>(hinted.size());
  }

  std::printf("frames to own call decoded: %d without hints, %d with hints, of %d\n",
              plain_hits, hinted_hits, trials);
  std::printf("wrong frames with hints: %d; frames lost with hints: %d; noise decodes: %d\n",
              wrong, lost, noise_decodes);
  std::printf("time check: sender expected 2 s off %d (plain %d), expected on time %d, of %d\n",
              far_hits, far_plain_hits, near_hits, trials);
  std::printf("stroked call heartbeat: %d without hints, %d with its text hint, %d expected 2 s off, "
              "wrong %d, of %d\n", text_plain, text_hinted, text_far, text_wrong, trials);
  std::printf("heard heartbeat: %d without the heartbeat list, %d with it, wrong %d, of %d\n",
              beat_plain, beat_listed, beat_wrong, trials);
  bool const ok = list_failures == 0 && hinted_hits > plain_hits && wrong == 0 && lost == 0 &&
                  noise_decodes == 0 && far_hits == far_plain_hits && near_hits > far_hits &&
                  text_hinted > text_plain && text_far == text_plain && text_wrong == 0 &&
                  beat_listed > beat_plain && beat_wrong == 0;
  std::printf("%s\n", ok ? "PASS" : "FAIL");
  return ok ? 0 : 1;
}

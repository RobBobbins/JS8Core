# Lab test results (js8core-plus)

js8core-plus's decoder (commit `3b929d4`, Normal mode) measured against the
js8core (cba17f3) decoder and the decoder of
JS8Call-improved v3.0.3, the current desktop release (published 2026-07-13),
run as a test program on the same audio. All on real-style JS8 traffic.
Measured 2026-11-21; js8core-plus re-run 2026-11-22 after the whole-frame read fix
and the bolder spread reading, 2026-11-23 after the subtraction window
and the last-try position rule, 2026-11-24 and 2026-11-25 after the second
start time, the leftover pass and the unreadable-frame check, and 2026-11-26
after the local-noise retry.

The tables below test JS8Call-improved v3.0.3 exactly as released.

**Test audio.** 700 messages, 100 of each kind: heartbeat, CQ, contact reply
(SNR, ACK, GRID? and similar), directed short text, relay, ragchew and weather
report, from 40 stations in 7 world regions, including portable and
operating-abroad callsigns. JS8's own message builder turns each message into
the frames a station sends; a message of several frames goes out in
consecutive cycles. The same list, in the same order, is sent at all four
speeds and at 8 signal levels (-6 to -27 dB in 3 dB steps), with no fading,
with 1 Hz fading and on a crowded band, each plain, with frequency drift (up
to 0.25 Hz/s), with station clocks off (up to 1 s) and with both: 48 test
sets, 718,880 frames, 268,800 messages. None of this audio was used to choose
any decoder setting.

**Whole messages received: every frame of the message decoded** (± is the 95% range)

| Speed | Messages sent | js8core (cba17f3) | JS8Call-improved v3.0.3 | js8core-plus (3b929d4) | js8core-plus vs js8core (cba17f3) | js8core-plus vs JS8Call-improved v3.0.3 |
|---|---:|---:|---:|---:|---:|---:|
| Normal | 67,200 | 51.3% ±0.4 (34,450) | 52.4% ±0.4 (35,240) | 59.2% ±0.4 (39,805) | +15.5% | +13.0% |
| Fast | 67,200 | 37.4% ±0.4 (25,163) | 38.0% ±0.4 (25,561) | 51.3% ±0.4 (34,479) | +37.0% | +34.9% |
| Turbo | 67,200 | 21.4% ±0.3 (14,403) | 25.1% ±0.3 (16,872) | 37.2% ±0.4 (24,977) | +73.4% | +48.0% |
| Slow | 67,200 | 51.7% ±0.4 (34,728) | 51.9% ±0.4 (34,863) | 61.8% ±0.4 (41,503) | +19.5% | +19.0% |
| **All speeds** | **268,800** | **40.5% ±0.2 (108,744)** | **41.9% ±0.2 (112,536)** | **52.4% ±0.2 (140,764)** | **+29.4%** | **+25.1%** |

Frames: 44.5% (320,213 of 718,880) js8core (cba17f3), 45.8% (328,902) JS8Call-improved v3.0.3, 55.5%
(399,167) js8core-plus: +24.7% against js8core (cba17f3), +21.4% against JS8Call-improved v3.0.3.

These rates cover all 8 levels. At the strong levels all three decoders
receive nearly everything and at the weakest all receive nothing; the
difference is in the weak signals near each speed's limit:

**Frames decoded at the level where each speed decodes about half**

| Speed | Level | Frames sent | js8core (cba17f3) | JS8Call-improved v3.0.3 | js8core-plus (3b929d4) | js8core-plus vs js8core (cba17f3) | js8core-plus vs JS8Call-improved v3.0.3 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Normal | -18 dB | 22,408 | 51.0% ±0.7 | 52.6% ±0.7 | 81.9% ±0.5 | +60.5% | +55.5% |
| Fast | -15 dB | 22,492 | 51.9% ±0.7 | 54.6% ±0.7 | 92.0% ±0.4 | +77.2% | +68.4% |
| Turbo | -12 dB | 22,716 | 42.7% ±0.6 | 52.8% ±0.6 | 88.5% ±0.4 | +107.2% | +67.5% |
| Slow | -21 dB | 22,244 | 42.0% ±0.6 | 41.5% ±0.6 | 60.4% ±0.6 | +43.9% | +45.5% |

**Wrong frames: decoded frames that were never sent**

| Decoder | Wrong / decoded | Wrong rate | 95% range |
|---|---:|---:|---:|
| js8core (cba17f3) | 0 / 320,213 | 0% | 0% to 0.0012% |
| JS8Call-improved v3.0.3 | 0 / 328,902 | 0% | 0% to 0.0011% |
| js8core-plus (3b929d4) | 10 / 399,177 | 0.0025% | 0.0012% to 0.0046% |

**Costs**

JS8Call-improved v3.0.3 uses very little of the processor to decode.
js8core-plus uses more, most of it for callsign hints.

Measured 2026-12-01 with js8core-plus `f28d30c`, the build the live test has
run since 2026-11-30 21:18 UTC, on one core of an AMD Ryzen 9 5900X, with
callsign hints on (own callsign plus 16 heard stations, the largest list).
**CPU use** is the share of one core used during each transmit period.
**Decode time** is how long one period takes to decode.

| Band                 | Speed         | JS8Call-improved v3.0.3 CPU use | js8core-plus CPU use | JS8Call-improved v3.0.3 decode time | js8core-plus decode time |
|----------------------|---------------|--------------:|-------------:|------------------:|-----------------:|
| Crowded, 60 stations | Normal (15 s) | 2.0%          | 40.0%        | 0.30 s            | 6.01 s           |
| Crowded, 37 stations | Fast (10 s)   | 2.6%          | 33.9%        | 0.26 s            | 3.39 s           |
| Crowded, 19 stations | Turbo (6 s)   | 2.4%          | 27.4%        | 0.14 s            | 1.64 s           |
| Crowded, 60 stations | Slow (30 s)   | 2.7%          | 18.5%        | 0.81 s            | 5.54 s           |
| 4 stations           | Normal (15 s) | 0.36%         | 2.3%         | 0.05 s            | 0.35 s           |
| Noise only           | Normal (15 s) | 0.13%         | 1.5%         | 0.02 s            | 0.22 s           |

The busiest case, a crowded Normal band, uses 40% of one core. With
callsign hints off it uses 6.0% (0.91 s per period).

Not measured yet: Deep Decoding with callsigns, Raspberry Pi and older
PCs.

Results by audio kind and by message kind, and how the audio was made:
[decoder-research-2026-11-18.md](decoder-research-2026-11-18.md),
section 12.

Results page: [decoder-vs-original.html](decoder-vs-original.html)
(GitHub shows it as source; download it and open it in a browser). Method,
sources and every test behind these numbers:
[decoder-research-2026-11-18.md](decoder-research-2026-11-18.md).

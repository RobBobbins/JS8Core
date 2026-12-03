# Decoder research, 2026-11-18

Where the js8core-new decoder stands against the best published decoder, and what to work on next. Research only on 2026-11-18. On 2026-11-19 the fading test was built and run; its results are in section 5. Every finding names its source; sources are listed at the end as [S1] to [S126].

## 1. Summary

- Our decoder, without callsign hints, decodes half of the weak test signals at about **-20.2 dB**. [S3]
- The best published decoder for the same signal structure (WSJT-X, FT8) reaches **-20.8 dB**, so we are about **0.6 dB** behind. [S1, Table 6]
- The paper uses three methods we do not: reading signals 2 tones at a time, a deeper last-try decode, and a tuned scaling setting. [S1, section 6] [S6]
- The paper shows real HF fading costs about 2 dB and changes which methods help most. [S1, Tables 5 and 6]
- **Measured 2026-11-19 on standard fading (mid-latitude disturbed):** ours decodes half at **-17.7 dB**, the PC decoder at **-16.8 dB**, the paper's FT8 at **-18.6 dB**. On fading we are 0.9 dB ahead of the PC decoder and 0.9 dB behind FT8. [S9]
- On fading, one wrong message got through, from the last-try decode. Details in section 5. [S9]
- **Deeper last try, done 2026-11-19:** small gain (+0.1 dB fade-free, +0.06 dB fading), no new wrong messages, no slower. The acceptance limits, not the search depth, now hold back most of what it finds; loosening them raises wrong messages too much. [S10]
- **Reading 2 tones at a time and a Deep option, done 2026-11-19:** Normal decodes a little more and has fewer wrong messages; Deep decodes the most (+0.1 dB on fading), at 1.5 times the wrong-message chance and up to 1.5 times the time on a crowded band. Section 4. [S13]
- **Scaling setting, measured and changed 2026-11-19, Deep only:** raising the scale from 2.83 to 6.0 gains a few decodes (Normal mode: fading +5 of 800, fade-free +2 of 600, crowded +7 of 1,800; Deep: fading +4, crowded +3), loses none, and adds no wrong messages. The cost: about 1.4 to 1.5 times the time on a crowded band, because the standard decode's early-stop rule fires half as often. So Deep uses 6.0 and Normal keeps 2.83 at today's speed. Section 4. [S19]
- **Wrong messages, measured 2026-11-19; Forney's test added to Deep:** each last-try result that reaches the CRC check without being the sent message is a 1 in 4,096 chance of a wrong message, and the wrong messages seen match that rate (the earlier "9 sync tones" pattern was chance). Both Normal and Deep now require the best last-try answer to beat the runner-up by 0.2% of the evidence: about 41% fewer chances for 1.6% fewer messages in each mode. Section 4. [S30]
- **Fast and Turbo speeds, measured 2026-11-19:** against the original JS8Core decoder, ours gains about 0.5 dB fade-free and 1.3 dB on fading at both speeds, and more than doubles the messages on a crowded band. Deep adds little at these speeds. The last try lets through wrong messages at the same 1 in 4,096 per attempt as at Normal speed. Normal took 2.03 times the original's time on the crowded Fast set; a faster last-try scoring (identical results) brought that to 1.55 times, and the Normal-speed crowded set from 2.64 to 1.95 times. Section 5. [S31] [S32]
- **Last try fed the standard decode's output (Zhang et al. 2023), built 2026-11-19:** 3 short decode rounds order the last-try search; the order-4 search is skipped then. Normal +67 messages (+2.3%), Deep +63, Fast and Turbo +24 to +40; same speed; wrong-message chances +7% Normal, +5% Deep at today's runner-up gap. **The runner-up gap was then raised to 0.0025 (Rob's decision):** against the decoder before both changes, every speed and mode now decodes more (+15 to +59 messages) with 9% to 22% fewer wrong-message chances. Section 4. [S33] [S34] [S36]
- **Normal's 10-sync-tone rule for the 3-tone last try, re-measured 2026-11-19: kept.** No source backs it, but 9 sync tones adds 7% to 10% more wrong-message chances for 0.15% to 0.4% more messages, a worse trade than Deep's. Section 4. [S37] [S38] [S39]
- **The other ITU fading conditions, measured 2026-11-19 (Normal speed):** ours beats the original by 22% to 52% on every condition up to 1.5 Hz spread, more on faster fading. **At 10 Hz and 30 Hz spread nothing decodes, original or ours, even at 0 dB, while the FT8 paper gives WSJT-X a threshold of -8.6 dB at 10 Hz.** Cause not known. Section 5. [S1] [S40]
- **Fast fading (10 Hz spread) now decodes, built 2026-11-19:** a spread-aware tone reading and a last try on it, used only when the sync tones show spread. Fresh 10 Hz sets 101 → 253 messages, 0 wrong; ordinary sets unchanged, +0.7% wrong-message chances, +0.9% time. 30 Hz still 0. Section 5. [S42] [S47]
- **Iterative demapping, built 2026-11-20 (every speed, Normal and Deep):** pass 7 now decodes the spread reading with the tone reading redone after each decoder round, for every candidate; pass 6's 2-tone decode is retired. Ordinary Normal-speed sets 2,966 → 3,128 messages (+5.5%), Deep 3,108 → 3,241 (Normal now beats yesterday's Deep), Fast +5.9%, Turbo +4.5%, 10 Hz fading +17% (Normal) and +32% (Fast); fewer wrong-message chances on every set except the Normal-speed 10 Hz sets (702 → 705); crowded time unchanged at Normal speed, +1.5% to +1.9% at Fast and Turbo. Section 5. [S4] [S43] [S44] [S49]
- **Last try ordered with iterative demapping, built 2026-11-20, Deep only, not Turbo:** 10 Hz sets 587 → 596 in Deep for +5.6% chances there; ordinary sets unchanged. Opening the spread last try to every candidate was tested and rejected (noise chances doubled, one wrong message). Section 5. [S50]
- **Wide spread reading, built 2026-11-20 (Normal and Slow speed):** fast-fading signals are cut out again 4 tones wider each side and each tone is scored from bins up to 2 tones away. 10 Hz sets +34% (587 → 787), fresh 10 Hz sets +38% (260 → 358), with fewer wrong-message chances; ordinary sets unchanged; +0.6% time. At -8 dB, 10 Hz high-latitude moderate now decodes 50%, close to FT8's -8.6 dB. 30 Hz still 0. Section 5. [S1] [S42] [S51]
- **Slow speed, measured 2026-11-19:** the three fading changes above lose nothing at Slow: +78 messages in Normal (2,216 → 2,294), +66 in Deep, on six new Slow sets; fewer wrong-message chances in both modes; 0 wrong messages; time within ±3%. 10 Hz at Slow decodes nothing in either build. **Cause found:** the wide reading looks only 2 tones (6.25 Hz at Slow) each side; 4 tones (12.5 Hz, the same as Normal speed) decodes 51 of 800 on fresh Slow 10 Hz sets, 0 wrong, no extra time. **Built 2026-11-20, Slow only, Normal and Deep.** Then tested: smoothing the fit plus keeping weak-sync candidates the spread reading confirms nearly doubles Slow 10 Hz (fresh sets 49 → 74 of 800) and adds 11% to 22% at Normal-speed 10 Hz; not built (gate choice open). A retry design (smoothed fit only for candidates that fail) gains more with no losses, but doubles wrong-message chances and breaks Normal's time limit, so it fits only behind Deep. **Built 2026-11-20: gate 0.5 in Normal mode, retry every failure in Deep, both with the rescue, Normal and Slow speeds.** Deep: +5.9% ordinary messages, 1.9 times the chances, +59% crowded time. Section 5. [S54] [S55] [S60] [S61]
- **Against the original JS8Core decoder, measured 2026-11-20 on 44 sets at every speed:** ours decodes +66% at Normal speed (ordinary sets), +43% on slow fading, +64% Fast, +57% Turbo, +41% Slow, and 1,280 messages on 10 Hz fading where the original decodes none. Deep adds 1% to 16% more. Wrong messages: original 0, ours 5, Deep 11 (all from the last try). Crowded time: ours 1.43 to 1.91 times the original, Deep 2.15 to 5.14 times. Section 5; every set in `docs\decoder-vs-original.html`. [S62]
- **Deep's retry skips repeats, built 2026-11-20:** a third of Deep's retries landed on exactly the first attempt's fit and could only fail again (0 of about 2,470 decoded). Skipping them: same messages and wrong messages on every Normal- and Slow-speed set, 12% to 26% fewer counted wrong-message chances (the repeats were counted but could not produce a wrong message), crowded Deep time −14% at Normal speed (1.279 → 1.103 s) and −11% at Slow. No published source; WSJT-X Q65 does not skip repeats. Section 5. [S63]
- **Give-up rule at set rounds, tested 2026-11-20, not built:** on our 87-check code the failed-check count does not separate calls that will succeed from calls that won't; every setting loses 2 to 20 of 3,432 Deep messages, for at most 9% less crowded time. Section 5. [S21] [S64]
- **Damping, built 2026-11-20 at γ 0.1 (every speed, both modes):** blending each round's messages with the last round's (γ 0.1 or 0.2) adds messages at every speed in both modes (10 Hz fading +9%, elsewhere +0.4% to +1%; confirmed on fresh sets), same wrong messages, mostly fewer chances, no extra time; Deep −5% time. Section 5. [S23] [S65] Research after the test: no published γ fits our code (best values elsewhere 0.35 to 0.83, and one short-code study found no gain); all agree the value must be measured and too much damping loses decodes, matching our γ 0.5 loss. WSJT-X does not damp. [S66] to [S70] Built version checked: same messages, wrong messages and chances as the tested copy on every group, both modes; crowded time Normal mode unchanged at Fast and Turbo, Deep −5% and −4%. [S71]
- **Literature search, 2026-11-20 (section 10):** 11 leads found, best first: re-reading the same audio with small changes (+15.3% on recorded on-air FT8), hints for heartbeat and CQ frames (part of WSJT-X's "up to 4 dB"), a finer frequency fit from the sync tones' phases, and a phase check against wrong decodes. Nine areas searched with nothing usable. [S73] to [S80]
- **The time fit, tested 2026-11-20 (section 10):** candidate start times are early by 1.5 coarse steps (our candidate window peaks half a symbol in; WSJT-X's does not). A start-time fix plus WSJT-X's second time search: +13.5% messages at Normal speed (Deep +16.4%), +66% Fast, +62% Turbo, +21% to +23% Slow, +12% on 10 Hz fading; chances down on the signal sets except Slow and 10 Hz Deep; crowded time Normal mode 2.04 times the original. Re-reading the audio with small changes: +4.5% in Deep on top, for twice the chances: not worth building. Not built. [S73] [S81] [S82] [S83]
- **Heartbeat and CQ hints, tested 2026-11-20 (section 10):** one hint per heard station for its heartbeat and CQ frames: those frames +26% to +54% at every speed (all messages +20% on the Normal-speed test set), 0 wrong messages, every noise CRC pass rejected by the evidence limit; crowded time +10% to +38%. Found on the way: callsign hints with 16 heard stations make a crowded-band decode 1.5 to 4.6 times slower than with no hints, and no earlier time measurement included hints. Not built. [S84]
- **Time-fit fixes built 2026-11-21 (`4f21eb5`, section 10):** same results as the tested copies on every group. Against the original on the 44 sets: all speeds 39.8% → 51.6% of signals decoded in Normal mode (Deep 41.2% → 53.7%), Fast 68.0%, Turbo 62.1%; wrong messages 5 → 1 (Deep 11 → 5). The Slow Deep wrong messages were checked on fresh sets: chance level. Crowded time at Normal speed 2.04 times the original, over the 2-times limit. [S85]
- **Harsher audio, tested 2026-11-21 (section 10):** test audio with steady drift (up to 0.25 Hz/s) and station clock offsets (up to ±1 s). The gains over the original hold at every speed and mostly grow (Fast 2.08 → 2.30 times, Turbo 2.02 → 2.47). Drift costs every decoder over half its Slow-speed messages (a 25 s frame drifts up to two tone spacings): drift following is worth researching for Slow. [S86]
- **Live on-air test, from 2026-11-21 (section 11):** a public KiwiSDR receiver's band audio goes at the same moment to the original JS8Core `cba17f3`, JS8Call-improved v3.0.3 and ours, all four speeds, page https://floople.ca/js8core-testing/. Found on the way: released v3.0.3 misses stations that overlap a stronger one, from a bug in its own signal subtraction, which the JS8Call-improved team has fixed in unreleased code (commit `691bdb4`); the live test runs v3.0.3 with that fix. Frames from periods with a gap in the station's audio count for no decoder. Final score for ours `4f21eb5` (all stations since the 02:05 UTC reset on 2026-11-22, from Rob's screenshot before the switch): 1,541 / 1,497 / 1,726 frames (original JS8Core / v3.0.3 (bug fixed) / ours); ours +12.0% against the original JS8Core (185 frames only ours decoded, 0 only the original), +15.3% against v3.0.3 (bug fixed) (237 against 8). [S90] [S91] [S92]
- **Real-traffic test audio, 2026-11-21 (section 12):** 700 real-style JS8 messages from 40 stations, every speed, 8 levels, with fading, crowding, drift and clock offsets: 48 sets, 718,880 frames, 268,800 messages, none used to choose a decoder setting. Whole messages received: original JS8Core 40.5%, JS8Call-improved v3.0.3 41.9%, ours `4f21eb5` 49.7% (+22.8% against the original JS8Core, +18.7% against v3.0.3). Wrong frames: ours 14 of 382,508 decoded, the other two 0. [S88] [S90]
- **The end of every frame was never read, fixed 2026-11-22 (`4e9ecd2`, section 13):** two frames ours missed live and v3.0.3 got led to the cause: the decoder read each period only to 12.64 s (Normal speed), but a frame starts 0.5 s plus its time offset in, so its last sync tones read as silence. It now reads to 2,812 samples, as WSJT-X and v3.0.3 do, at Normal, Fast and Turbo (Slow unchanged: +0.7% messages for 15% to 20% more wrong-message chances). Real-traffic sets, whole messages: all speeds 49.7% → **50.9%** (+25.7% against the original JS8Core, +21.5% against v3.0.3), Normal 57.8%, Fast 49.4%, Turbo 32.4% → 35.4%; wrong frames 13 of 390,550; wrong-message chances 4% to 43% fewer at Normal, Fast and Turbo. The live test runs `4e9ecd2` since 18:56 UTC 2026-11-22, counts reset. One of the two missed frames still misses live: the engine decodes Normal speed once, 13.64 s into the period, and that frame ends at 13.88 s; desktop v3.0.3's last decode of a Normal period comes about 14 s in or later. A later decode in the engine is not built or tested yet. [S102] [S103] [S104] [S105]
- **Heartbeat replies, tested 2026-11-22, not built (section 13):** heartbeat replies are 54% of on-air Normal-speed frames, and the answered station is known for 88% of them. Two test-copy steps at Normal speed. A hint "anyone to the answered station, HEARTBEAT SNR" (keeps the CRC check): replies from stations not on the heard list 1,174 → 2,002 of 5,000 (+71%), listed replies +8% to +27%, 0 wrong messages, +5% to +7% time. Matching weak signals against the complete list of likely replies (no CRC check): listed replies 226 → 364 of 800 (+61%) with 64 heard stations, 0 false matches on 2,400 noise files and 1,440 real-traffic files, 1 false match on 50,000 replies from not-listed stations (0 at a tighter limit that still gains +54%). With the replying station's last frequency and time known: 288 → 514 of 1,000 (+78%). Needs engine work (answered station, more than 16 heard stations, a frequency per station). [S106]
- **Reading scale per bit position, measured 2026-11-22 (section 13):** the three bits of a tone want the same scale (within 0.1); a scale per position gains nothing. The measurement did show the spread reading 1.4 times too timid on fade-free audio. A bolder plain spread reading, test copy, not built: factor 2.5 decodes +2.6% on the nine Normal-speed sets, +3.5% on fresh sets, +2.7% on real traffic, +1.3% to +1.4% at Fast, Turbo and Slow, +2.0% in Deep; wrong messages 4 → 3 over 53,286 signals, wrong-message chances 11,394 → 11,212; crowded-band time +11% (factor 1.7: +1.8% messages for +7% time; 1.4: +1.4% for +2%). **Built 2026-11-22 as `803477b`: 1.4 in Normal mode, 2.5 in Deep** (Rob's decision); the built decoder matches the test copies on all 32 sets in both modes; Normal mode 26,049 → 26,402 of 53,286 (+1.4%), Deep 27,492 → 27,902 (+1.5%), crowded-band time +3% and +8%. Real-traffic test, all 48 sets: whole messages 136,723 → 137,164 of 268,800 (+0.3%), wrong frames 13 → 12. [S107] [S109]
- **CRC bits inside the last try, tested 2026-11-22, not worth building (section 13):** at today's limits it decodes +2.4% (2 bits) to +7.9% (all 12) more, with wrong messages 2 → 4 → 226; with the acceptance limit tightened back to today's wrong-message risk the message count is the same as today (+0.5% to −0.5%). [S108]
- **Wider search, 2026-11-22 (section 14), reading only:** another FT8 project's 85 measured changes put its gains in the candidate search and the subtraction, not in decoding harder (2,438 of 2,475 failed candidates were noise). Its subtraction window alone was worth 9 of 100 messages. Ours smooths the subtraction over 1,400 samples at every speed (0.36 to 2.33 symbols) with no frame-end correction; WSJT-X uses 4,000 samples (2.08 symbols) with the correction, WSPR 1.4 symbols with it. Ours keeps one start time per frequency and at most 300 candidates. Other leads: a per-bit starting belief measured from real traffic (ft8mon), a no-sync candidate at a known frequency and time (+1 dB on FT4), content checks on doubtful decodes only, WSPR's drift search, a noise level per stretch of the frame (4 dB with many short interferers in Torrieri 2008; ours scales readings once per frame). Lead 1 tested and built as `f1e6ca9`: a 3-symbol subtraction window gains +2.3% (Normal), +1.3% (Fast), +0.8% (Slow) on real-style busy-band audio, nothing on an ordinary band (4 stations per file), and +19.3% (Normal), +7.8% (Fast), +4.2% (Slow) on an extreme band (37 to 60 stations on top of each other). All 48 real-traffic sets with `f1e6ca9`: +0.9% whole messages (137,164 → 138,380 of 268,800), wrong frames 12 → 21, 8 of the 9 new ones at Slow speed [S130]. The 9 new ones are leftovers of subtraction that the last try read as frames [S131]. Built 2026-11-23 as `6012b1e`: a last-try result is refused where a frame with different text was already decoded within 3 Hz and 0.05 s; wrong frames 21 → 12 on the 48 sets and, on 24 fresh sets, 14 → 8 (Deep 53 → 35), with no right frame lost or gained in any run. Deep gives 3.8 times Normal mode's wrong frames on the fresh sets. [S132] [S133] On the live test the 3-symbol window costs 12 of 370 frames that have a neighbour within 20 Hz and adds 205 only ours gets (1,400 samples: 0 of 151 and 43); 2 symbols, tested, loses 0.1% to 0.5% at Normal and Fast, so 3 symbols stays. [S134] Lead 4 counted: real frames have only about 2 to 4 predictable bits of 72, not worth a test. Lead 2 counted: the 300-candidate limit is never reached (largest 290, Slow speed, 60 strong stations; live audio 205). Of 68 live frames the current builds missed: 13 lost to the live server's own feed corrections, 10 to the engine decoding Normal at 13.64 s, 25 to the 3-symbol window next to a stronger station (its known price), 6 other decoder misses, 14 not found. The next 65 (2026-11-24 and 2026-11-25, `6012b1e` and `149b046`): 8 feed corrections, 13 the engine's decode point, 18 the window, 14 other misses (Deep gets 3), 12 not found; `149b046` decodes 3 of the 61 `6012b1e` missed. The next 37 (to 00:25 UTC 2026-11-27, 35 `149b046`, 2 `3b929d4`): 2 feed corrections, 4 the engine's decode point, 16 the window, 1 Deep only, 10 other misses, 4 not found (3 decode on replay); on all 203 saved clips `3b929d4` decodes 6 of the missed frames `149b046` does not, and none fewer. Feed corrections under 0.3 s now wait for 29.65 to 29.81 s into the 30 s cycle, where 0.7% of live frames are on the air; tested offline, not yet live. [S111] to [S126] [S130] [S136] [S137] [S138] [S145] [S158]
- **Lab against live, 2026-11-23 (section 15):** the live gains are smaller than the lab's (+12.9% against the original, +16.3% against v3.0.3 with the overlap fix, against +23.0% and +19.8%) because the live band is 85% Normal speed and 62% strong signals, where all three decoders get nearly everything; at Normal speed alone, lab +12.3% and live +13.4% against the original. Why the original beats v3.0.3 live [S139]: crowded frames (stronger frame under 20 Hz away: original 42.3%, v3.0.3 36.8%, ours 96.0% of 454) and strong Fast frames on a frequency used the period before (v3.0.3 74.8% of 226, original and ours 100%); timing, the audio buffer and the soft combiner ruled out, cause of the Fast misses not found. Still open: that cause, and why live Fast and Turbo gain much less than in the lab.
- **Lead 6 counted 2026-11-24 (section 14):** a likely-text score does not tell wrong chat frames from real ones (random fails it 1.7%, real 1.7%). A frame no unpacker reads is never real in these counts (0 of 18,500 live, 0 of 23,004 test-set right frames) and is 33.5% of random frames and 17 of the 38 wrong frames of `6bc3bb0` (Normal 13 → 9, Deep 25 → 12 if refused). Tested 2026-11-25 in a test copy: Normal 13 → 9 and Deep 25 → 12 wrong frames, 0 right frames lost, Deep +1 right frame. Built into `src\decoder\legacy_decoder.cpp` 2026-11-25 (`frame_readable`), not committed. [S142, S143, S144]
- **Lead 8 counted 2026-11-24, closed (section 14):** on the live log (20,723 frames, 2026-11-21 to 2026-11-25), 9 of the 142 frames ours missed and another decoder got are overlapped by a frame of another speed; a noise level per stretch of the frame could gain at most those 9. [S141] **Reopened 2026-11-26 (section 17):** frames no decoder gets are a separate pool, and a local noise level does reach some of them.
- **Frames no decoder gets, 2026-11-26 (section 17), built into `src`, not committed:** in 1,045 live Normal periods, 92 candidates with 17+ of 21 sync matches fail in every decoder; mostly weak data (10.0 dB over the noise against 13.8 dB for decoded frames at the same sync), not fading, not collisions, not FT8. A second try with each reading divided by the noise of its own symbol and the two next to it, only for candidates with 14+ of 21 sync matches that failed every pass, with its own rescue allowance: live +30 frames (23 that no decoder got, mostly heartbeat replies), 0 lost; 48 sets right frames +313 (+0.08%), whole messages +140 (+0.10%), wrong 9 → 10, 2 right frames lost; crowded-set time −2% to +13%; Deep: right +224, whole messages +126, wrong 12 → 12, 8 right frames lost (late decodes after a subtraction that changed). [S153] [S154]
- **Lead 3 tested and built 2026-11-24, committed `6bc3bb0` (section 14):** a second start time per frequency plus a pass on the leftover audio at 0.8 times the sync minimum, with no last try inside that pass: whole messages 138,380 → 140,624 of 268,800 (+1.62%; Fast +2.63%, Turbo +4.33%), wrong frames 12 → 13, 13 right frames lost; older crowded sets +4.5% right frames for +2.3% wrong-message chances; decode time +13% to +129%. Deep mode, built: whole messages 140,400 → 142,887 (+1.77%), wrong frames 22 → 25, 48-set time +105%. On fading, today's best-scoring start time was 0.3 to 5 s off for all 467 frames the second start time recovered at Fast speed; the second one was within 0.03 s. The leftover pass's last try made all 24 of its wrong frames. [S140]
- **Decode time and processor use measured 2026-11-25, `149b046` (section 5):** processor seconds per file against the original JS8Core, hints off: crowded Normal speed 2.94 times (0.597 against 0.203 s), Fast 1.67, Turbo 1.68, Slow 1.50, 4-station Normal 2.91, noise only 4.83; Deep 7.75 times at crowded Normal speed. With callsign hints on (own call plus 16 heard, as the app runs) crowded Normal speed is 18.5 times the original, 25% of one core per 15 s period. v3.0.3 is 0.98 to 1.40 times the original. Instruction counts give the same ratios. [S146]
- **The readable-frame check of `149b046` loses frames when right frames can be unreadable (2026-11-25, section 16):** a refused frame is not subtracted, so the frames under it are lost. On old random-text test sets with the check at every pass, Slow crowded right frames fell 841 → 724 against JS8Core `feaec6f`; checking last-try answers only lost none. Real traffic has no unreadable right frames, so real-style and live results don't show it. The second upstream pull request checks last-try answers only. [S149]
- **Answered-station hint learned inside the period, tested and built 2026-11-27 as `d049bdf` (section 18; belief propagation only in Normal mode, with the last try in Deep; live on the VPS since 18:46:32 UTC 2026-11-27, no count reset):** every decoded heartbeat reply names the station being answered; the signals that failed are then tried once more as "a reply to that station", sender and SNR still decoded from the audio, CRC check kept. On 1,441 live Normal periods (6.0 hours): with belief propagation only, 3,664 → 3,774 frames (+3.0%), 0 lost, 0 wrong-frame chances, no measurable time; with the last try as well, +207 (+5.6%), 776 chances (0.19 expected wrong frames). All 207 gained frames are heartbeat replies; 205 are confirmed by the live log (the same frame decoded live, or a sender known from it) and the other 2 are one station twice on one frequency. Made-up stations on the same audio: 2 wrong frames accepted with the last try (0.8 expected), none with belief propagation only. Lab, weak replies to a station named by one strong reply: 229 → 287 → 334 of 800, 0 wrong; the same picture at Fast, Turbo and Slow. In Deep: +2.7% and +4.9%. The 48 real-traffic sets hold no heartbeat reply, so they cannot test it. [S162]
- **Fourth look, 2026-11-28 (section 19), reading and counting:** live, 16:02 UTC 27 Nov to 04:35 UTC 28 Nov, ours decoded 2,801 of 2,839 counted frames. Of the 38 it missed: 15 are nonsense text only JS8Call v2.2.0 decoded (likely its wrong frames), 12 are real chat from 5 stations at -15 to -25 dB that only JS8Core main decoded, 7 sit next to a stronger frame, 2 come from a station clock 2.5 s late, 2 other. Lab, 48 sets: ours 399,167 right frames, JS8Core main 366,769; main alone gets 1,194, half on Slow sets with drift, where drift costs ours 24.2% (Normal 1.9%). New reading: WSJT-X 3.0's whole-message matching ("a8"), Q65's drift search. [S164] [S165] [S166] Replayed through JS8Core main with its additions switched one at a time: adaptive whitening (a noise level per tone, less weight on burst-hit symbols) decodes 10 of the 12 alone, coherent likelihoods 8, the two together 11, all three with deep sync 12; ours decodes 0 of them in the same replay. [S167]
- **Research on four ideas for ours, 2026-11-28 (section 19), reading plus one count:** a noise level per tone as a retry is the best supported (papers agree a plain energy reading misleads the decoder when one tone carries interference, and is slightly worse than plain reading in clean noise, so retry only); whole-message matching has the largest published gain (WSJT-X a8, about 3 dB deeper on expected replies, nothing on noise; JTDX's hint decodes +6% on air for one or two stale decodes an hour), but the CRC no longer protects it; phase-matched reading gains but breaks on drift and fading without a phase check; drift search is parked: on the live log the worst steady drift is about 5 Hz per minute, about 1 Hz across a Normal frame. [S168] [S169] [S170]
- **Noise level per tone, built and tested 2026-11-28 (section 19), not on the VPS:** a candidate with 9+ of 21 sync matches that fails every pass is tried once more after the passes, on the audio they leave, with each tone scored against its own noise level and burst-hit symbols weighted down; belief propagation only, CRC kept, only when one tone's noise is 2.5 times another's or a burst hits, at most 4 tries per period and speed. All 1,040 saved live periods (1,144 clips, 21 to 28 Nov): Normal mode +17 frames, 0 lost (15 also decoded live by another decoder, 6 of them chat only JS8Core main got; 2 unconfirmed); Deep +12, 0 lost. Every retry result that reached the CRC check passed it (60 in Normal, 57 in Deep); on 1,296 noise-only files none reached it. 48 lab sets: 399,167 → 399,175 right frames, 0 lost, the same 10 wrong frames. Processor time within run-to-run variation (about 1%). [S171]
- **Whole-message matching of heartbeat replies, built and tested 2026-11-28 (section 19), not on the VPS:** once a period has a decoded heartbeat reply, every reply a recently heard station could send to the answered station (all SNR values) is encoded as a whole frame, and the failed candidates with 7+ sync matches are scored against that list; accepted on section 13's rule (best score 0.16 or less, runner-up 1.5 times further), CRC kept. All 1,040 saved live periods with the heard lists the live engine would pass: Normal mode 3,357 → 3,416 (+59, +1.8%), 0 lost; Deep 3,450 → 3,497 (+47, +1.4%), 0 lost. 18 of the 59 were decoded live; single-frequency stations among the other 41 land on their usual frequency. Made-up heard stations: 0 frames. Processor time +5.2% Normal, +3.0% Deep. [S172]
- **Phase-matched reading across the frame, built and tested 2026-11-28 (section 19), not kept:** the carrier phase fitted from the 21 sync tones (turn per symbol and per tone), with a phase check per sync block, as a retry after the passes: +1 frame, 0 lost on 1,040 live periods. On the same attempts, scoring with the phase decodes 12% fewer frames than scoring on power. Reason, measured on 4,441 decoded live frames: the carrier phase wanders a median 0.67 rad off a straight line within a strong Normal frame (noise alone 0.04), 0.53 rad after a drift fit; Turbo's 6 s frames 0.28. Ours' 2- and 3-symbol blocks already use the phase where it holds. Diff kept in `scorecard\live\phase_round.patch`. [S173]
- **Live misses sorted again, and frames no decoder got, 2026-11-29 (section 19):** of 96 frames ours missed live in 20 hours, 29 are likely wrong frames of v2.2.0; of the other 67, 18 are lost on the live side, the fork build `baf982b` gets 10, only the 1,400-sample subtraction window gets 21, only Deep 9, none of ours 9. In 916 Normal and 1,690 Fast periods of 639 newer clips: 27 frames with 17+ sync matches and 69 with 14-16 that no decoder got, weak frames (data 8.8 dB over the noise against 22.4 dB for decoded ones); Deep gets 8 of the 96, the short window none. [S174]
- **Neighbour re-subtraction with the 1,400-sample window, built 2026-11-29 (section 19), not committed:** after the passes, each frame at -10 dB or stronger is subtracted again with the 1,400-sample window, and candidates next to it are searched for again and decoded (up to 50 per period). On 1,223 live periods: Normal 4,031 → 4,120 (+89, +2.2%), Deep 4,123 → 4,210 (+87, +2.1%), 0 lost; processor time +6.4% Normal, +3.2% Deep (+13.2% / +6.6% when every frame was redone); 17 of [S174]'s 21 window misses. Lab 48 sets unchanged (399,175 right, 10 wrong); fake heard list 0; fixtures pass, 19 tests pass. [S175]
- **Deep split into its 7 parts, measured 2026-11-29 (section 19):** Normal plus one part on 1,223 live periods: full hint round +58 frames, +0.2% time, but the wrong-frame chances that keep it Deep only; reading scale 6.0 +24, +32.2% time; smoothed second attempt +19, +39.8%; pass 9 +7, +1.1%, with more wrong-frame chances; the other three 0 to 5. All of Deep +95 for +93.4%. No single part gets most of the 17 frames only Deep got for little cost. [S176]
- **Wrong hint frame in JS8Call Plus 1.0.1, fixed 2026-11-29 (section 20):** a callsign heard can no longer be guessed as a different callsign, and a hint result from a heard station must land within 1 s of that station's last time (drift-corrected; 0.5 s at first, changed to 1 s by Rob). On 1,223 live periods at 1 s: Normal 4,120 → 4,122, Deep 4,210 → 4,211; 0 real frames lost, 1 wrong frame removed, 2 to 3 gained; processor time +0.6% (measured at 0.5 s). All 4 known wrong hint frames (the user's `VA3OSO/P` and 3 from the live test) are stopped. Heard stroked callsigns (such as `N3VDY/QRP`) are now guessed too, exactly as heard: no change on the live clips (20 of 1,223 periods have one), 0 wrong frames, +0.3% processor time on real lists, +40% to +44% when 16 stroked stations are heard. [S177]
- **Live misses 29-30 Nov sorted (section 21):** 206 frames js8core-plus `d049bdf` (live) missed of 10,591; 53 likely wrong frames of v2.2.0; of the other 153 js8core-plus `62168de` gets 51, 50 are lost on the live side, Deep 11, the 1,400-sample window 5 (was 21), no js8core-plus build 36, of them 16 confirmed real frames only v2.2.0 got (two at +4 and +5 dB). [S179]
- **Wrong-time neighbour no longer clears a real frame (section 21, built 2026-11-30, not committed):** the candidate search cleared every bin within 4 Hz (Normal) or 8 Hz (Fast) of a stronger candidate, even one scoring at a wrong start time; 2 of 9 strong live misses were lost to it. Now cleared only within one symbol of start time. 1,420 live periods: Normal +26/-2 frames, Deep +25/-1; 48 lab sets +898/-140 frames (+0.19%), +384 whole messages; wrong frames unchanged everywhere; processor time +4.0% Normal, +6.2% Deep. [S180, S181]
- **Live misses that a 1 ms start shift decides (section 22, built 2026-11-30, not committed):** the 36 "not found on the live side" misses come and go with where the period starts, repeating every 5 ms, because a decoded frame is subtracted at its time rounded to 5 ms. Test copy subtracting at the nearest sample: 1,420 live periods Normal +72 frames (+1.49%), Deep +80 (+1.62%); 48 lab sets no change; wrong frames unchanged or fewer; processor time +2.3% Normal, +0.9% Deep. [S182]
- **The 29-30 Nov live misses decoded again with js8core-plus `f28d30c`, and what it still misses traced (section 23, 2026-11-30), reading and counting, nothing built:** of the 154 real frames js8core-plus `d049bdf` missed live, `f28d30c` decodes 115 offline (12 of the 36 no js8core-plus build got before); 39 are left, 12 of them Deep gets. In the live view (tail cut where the engine decodes, live start shift) it gets 9 of the 14 live-side frames; the 5 left are one station 2.54 s late. All 39 are found by the candidate search: 38 have a decode attempt at the right time and frequency and fail in decoding. 18 of the 38 have a dead start or end: a stretch of 5 to 44 symbols where the frame is not in the audio, while the rest reads nearly all right. JS8Call cuts the first symbols when a transmission starts late, and the frame's second half carries the whole message. With the decoder told which symbols are dead, Normal decodes 10 of the 38 and Deep 22 (Deep today 12); none of the 38 unconfirmed frames only JS8Call v2.2.0 got decodes that way. A decoder that finds the dead part itself is not built or tested. [S184] [S185]
- **Dead-start test (section 24, 2026-11-30), test copy only, nothing built:** a yes/no rule for "this symbol is dead" does not work on weak frames. Tested instead: a candidate that fails every try is tried once more with each data symbol's reading weighted by the signal strength around it (a dead stretch counts for almost nothing). Without callsign hints in that retry, all 1,420 saved live periods: Normal 4,915 → 4,928 frames (+13, +0.26%), Deep 5,028 → 5,035 (+7), 0 lost, 0 wrong frames on the made-up heard list and on noise; 48 lab sets 399,933 → 400,369 right frames (+0.11%, 443 gained, 7 lost), whole messages +197, wrong frames 10 → 12; processor time +3.2% in Normal, +1.7% in Deep. With hints in the retry: Normal +25, Deep +15, but 2 of the 25 gained frames name a callsign seen nowhere else and the made-up heard list gives 1 wrong frame. [S186]
- **Dead-start retry with hints only from 30 live data symbols, and three more ideas (section 26, 2026-12-01), test copies only, nothing built:** gain and processor time per idea, all 1,420 saved live periods. Retry with hints at 30+ live symbols: Normal +0.39% for +6.5%, Deep +0.20% for +4.7%, no wrong frame found (the no-hint retry: Normal +0.26% for +2.8%). Deep keeping the higher sync count of its two fits: Deep +0.06% for +1.2%, 1 frame naming a made-up station on the made-up heard list. Saturated belief propagation: +0% in both modes, for +3.2% in Normal. Combining a failed frame with a failed repeat from the 2 periods before: +0%, it never fired; only 0.42% of Normal frames are repeated at the same frequency within 2 periods. [S188] [S189]
- **Dead-start retry without hints built (section 26, 2026-12-02), not committed:** the same frames as the tested copy in all 1,420 saved live periods; Normal +0.26% for +2.7% processor, Deep +0.14% for +1.4%; 19 of 19 unit tests and the fixtures pass; no wrong frame on the made-up heard list or on noise. [S190]
- **Five leads counted (section 27, 2026-12-02), one test copy, nothing built:** (1) the engine decodes Normal once at 13.64 s, JS8Call-improved v3.0.3 every 1 to 1.5 s to the period end; decoding at the period end instead adds +0.14% for 0% processor, results 1.36 s later; a second decode adds +0.41% for about a full decode more. (2) A frames-heard-before list: 69 of 352 Normal frames missed live in 214 hours were heard in the 24 hours before, 34 of them not heartbeat replies. (3) 44 of the 352 sat where js8core-plus decoded the same station the period before or after. (4) Skipping the callsign-hint tries in the local-noise retry: Normal -0.12% for -3.3% processor live, -31% on a crowded band with 16 heard stations, Deep -44% crowded; Deep with hints on takes a whole core on a crowded band. (5) Since `f28d30c`, Fast +21.1% and Turbo +60.2% live against the original JS8Core; the earlier gap was the share of weak frames. [S191] to [S195] Lead 4 not built (Rob).
- **Heartbeats heard before, matched as whole frames (section 28, 2026-12-02):** heartbeat frames js8core-plus decoded in the 24 hours before a period added to the whole-message list: Normal +0.20% for +1.1% processor, Deep +0.16% for +0.2%, 0 lost; 1-hour list +0.14%; 0 frames on a made-up list and on 1,600 noise files. Built 2026-12-02 in the decoder, engine and JS8Call Plus (`928b364`): the engine keeps heard heartbeat frames for 24 hours, at most 150; same frames as the test copy on all 1,420 periods. [S196] [S197]
- **Heartbeat frames missed live, sorted (section 30, 2026-12-03), near-frame rule removed:** heartbeat replies are 53.6% of Normal frames live, heartbeats 8.4%; of 14 heartbeat frames another decoder got and `f28d30c` missed live, `928b364` gets 5 as live (2 live-side, 3 by heartbeat matching), 6 with the whole period, 10 in Deep; 4 never. One is refused by the near-frame rule: replies to the same heartbeat on the same frequency. Rule REMOVED 2026-12-03, committed `e32cb68`: recorded band audio Normal +0.12%, Deep +0.12%, 0 lost (processor +0.6% and +0.2% in one side-by-side run, not checked against run-to-run variation). [S199]
- **Heartbeat-list senders in the list round (section 31, 2026-12-03), tested, not built:** the list round also tries heartbeat replies from stations in the 24-hour heartbeat list. Recorded band audio, 4,366 periods: Normal +0.66% for +2.4% processor, Deep +0.46% for +0.9%, 0 lost; all 7 gained frames sit at their sender's own frequency and time. [S200]
- **The SNR is never guessed; 32 heard stations (section 32, 2026-12-03), built in `src`, not committed:** heartbeat replies leave the list round; a reply hint round fixes both callsigns and HEARTBEAT SNR and decodes the SNR from the audio, CRC checked. Recorded band audio, 4,377 periods: Normal +0.09% for +0.6% processor, Deep 0.00% for −0.2% (1 real frame lost, 1 gained); no fake signal report found in the frames that changed. Heard stations 16 → 32: Normal +0.66% for +4.5%, Deep +0.37% for +5.3%, 0 lost. [S201]
- **Heartbeat memory 1 hour (section 33, 2026-12-03), built in `src`, not committed:** a remembered heartbeat carries its grid; the live log has one station that changed grid, 6.5 hours apart. On the 5.2-hour recording, 1 hour against 24 hours: Normal 0.00%, Deep 0.00%, processor no change. [S202]

## 2. Where we stand

Decodes without callsign hints (decoder `new`), 32 signals per level per set. Counted from saved results with their `truth.tsv` files. [S3]

| Level (dB) | synth | dsynth | dsynth2 | dsynth3 | Total | Rate |
|---|---|---|---|---|---|---|
| -19 | 30 | 27 | 30 | 30 | 117 / 128 | 91% |
| -20 | 16 | 16 | 20 | 22 | 74 / 128 | 58% |
| -21 | 7 | 7 | 5 | 7 | 26 / 128 | 20% |
| -22 | 0 | 0 | 0 | 1 | 1 / 128 | 1% |

Half the signals decode between -20 and -21. A straight line between those two points crosses 50% at about -20.2 dB.

Test audio signal strength uses the usual 2500 Hz reference bandwidth (`scorecard\synth_gen.cpp`, lines 94 to 96), the same definition the paper uses. [S1, page 11] [S3]

## 3. The published benchmark

The paper gives decoding thresholds as the signal strength in 2500 Hz at which half the signals decode. [S1, page 11]

FT8, from [S1] Table 5 (page 11) and Table 6 (page 14):

| WSJT-X decoder setup | Fade-free (AWGN) | Mid-latitude disturbed fading |
|---|---|---|
| Reading 1 tone at a time, standard decode | -19.6 | -16.5 |
| Reading 1, 2 and 3 tones at a time, standard decode | -20.3 | -17.0 |
| Reading 1, 2 and 3 tones at a time, standard plus deep last-try decode | -20.8 | -18.6 |
| Same, with the most guessing (end of a contact) | -22.7 | -22.1 |

FT8 and JS8 Normal speed share the structure that matters here: 79 tones of 0.16 s, 8 tone frequencies, 3 sync patterns of 7 tones, 174-bit error-correction codeword. [S1, sections 3 and 4] [S6]

## 4. Three methods the paper uses that we do not

1. **Reading 2 tones at a time.** Built 2026-11-19; see "Reading 2 tones at a time, and the Deep option" below.
   - The paper reads blocks of 1, 2 and 3 tones (FT8: "N = 1, 2, and 3") and tries the decode on each. [S1, page 11]
   - Ours read 1 and 3 until 2026-11-19 (`kBlockSymbols = 3` in `src\decoder\legacy_decoder.cpp` at commit b85d0af). [S6]
   - The paper's gain for adding 2 and 3 together over 1 alone is 0.7 dB fade-free. It does not give the gain of 2 on its own. [S1, Table 5]

2. **A deeper last-try decode.**
   - The paper's last try ("ordered statistics decoding") uses shortcuts from Wu and Hadjicostis [S5] to keep it fast. [S1, page 11]
   - Ours searches at depth 2: `kOsdOrder = 2`, line 53. [S6]
   - The paper does not state its depth.
- The Wu and Hadjicostis paper is now read in full, from a copy Rob placed in the project; it is now in `docs/`. [S5] Findings below.
- A 2024 paper on the same family of methods for short codes (128 bits, rate 1/2) reports its best versions "within 0.3dB of the ML performance", meaning the best possible decoding. It gives no figures for our code size (174 bits) or for depth 2 against depth 3, so the gain for us is still unknown. [S8]

### Wu and Hadjicostis: the deeper last try (read in full) [S5]

- **How the last try works:** it trusts the most reliable bits, re-builds the codeword from them, then tries flipping up to w of those bits ("order-w") and keeps the closest codeword. [S5, pages 2 to 3]
- **Ours is the plain version:** order 2, one set of trusted bits, every candidate fully checked (`src\decoder\ldpc.cpp`, lines 251 to 346). That is 1 + 87 + 3,741 = 3,829 candidates per try. A plain order 3 would add 105,995 more, and a plain order 4 would add 2,225,895 more. [S6]
- **Method 1, two filters ("preprocessing"):** cheap bit checks throw out hopeless candidates before the full check. [S5, section III]
  - Rule 1 drops a candidate of up to w + 1 flips if it disagrees with more than θ of the trusted bits plus the t most reliable remaining bits.
  - Rule 2 drops a candidate of w + 2 flips if it disagrees with more than 1 of the τ most reliable remaining bits.
  - Claim: order-w with the filters performs like plain order-(w + 2), with fewer full checks than plain order-w (Theorem 2, page 7). This is proved for strong signals; the paper's simulations show the gain at practical signal levels too.
  - Settings formula: t = R/2, θ = 2(w + 3), τ = 3 log2(K/w), where K = message bits and R = check bits (Theorem 2, page 7). For our code (K = 87, R = 87) at w = 2: t = 43, θ = 10, τ ≈ 16 (worked out here, not in the paper).
  - The paper says the method suits codes where at least half the bits are message bits (page 7). Ours is exactly half: 87 of 174.
- **Method 2, a second set of trusted bits ("two-basis"):** swap the κ least reliable trusted bits for the κ most reliable remaining bits, then search again. [S5, section IV]
  - In its simulations, two-basis order 3 beat plain order 5, and two-basis order 4 matched the best possible decoding. [S5, Figure 3, page 10]
- **Depth needed:** plain order-w approaches the best possible decoding when w ≈ (code's minimum distance) ÷ 4. [S5, page 5] I have not measured our code's minimum distance.
- **Not known before testing:** the gain on our signals, and the false-decode risk. Both measured below.

### Wu and Hadjicostis method 1, built and measured (2026-11-19) [S10]

**What was built.**
- `ordered_statistics_decode` in `src\decoder\ldpc.cpp` has a new `filtered` switch. With it on, after the plain order-2 search it also tries 3 and 4 flips:
  - 3 flips (105,995 candidates) go through rule 1 with t = 43, θ = 10. A candidate is fully checked only if it disagrees with at most 7 of the 43 most reliable non-pivot bits.
  - 4 flips go through rule 2 with τ = 16. Pairs of flips are matched through a 65,536-entry table on the 16 most reliable non-pivot bits, so only 4-flip candidates that disagree with at most 1 of those bits are built at all.
- Passes 7 and 8 (the last try) use it. The callsign-hint path is unchanged.

**Check on test codewords** (`scorecard\.osdcheck.cpp`, 300 noisy copies of valid codewords per level):

| Signal strength (mean LLR) | Plain order 2 found the sent codeword | Filtered order 2 + 3 + 4 | Time per call, plain | Time per call, filtered |
|---|---|---|---|---|
| 1.4 | 299 | 300 | 1.26 ms | 3.09 ms |
| 1.2 | 248 | 284 | 1.25 ms | 2.74 ms |
| 1.0 | 91 | 124 | 1.29 ms | 2.54 ms |
| 0.9 | 26 | 37 | 1.30 ms | 2.28 ms |

- The filtered search never ended with a worse discrepancy than the plain one (0 of 1,200).

**Decoder on test audio** (seed 11 sets from section 5, deciding levels only; old = commit b85d0af, saved results):

| Set and level | Old | New | Wrong, new |
|---|---|---|---|
| Fading -17 | 134 | 137 | 0 |
| Fading -18 | 84 | 87 | 0 |
| Fading -19 | 47 | 50 | 1 (the same one as before) |
| Fading -20 | 16 | 18 | 0 |
| Fade-free -19 | 187 | 189 | 0 |
| Fade-free -20 | 120 | 129 | 0 |
| Fade-free -21 | 30 | 34 | 0 |
| Noise only, 400 files (`scorecard\noise4`) | — | — | 0 |

- Half-decode point: fade-free -20.22 to -20.31 dB (+0.09); fading -17.68 to -17.74 dB (+0.06). Gains of 11 of 800 on fading and 15 of 600 fade-free at these levels.
- Time per 15 s file unchanged: 0.112 s old, 0.110 s new on fading; 0.116 s old, 0.113 s new fade-free. The last try is a small part of total decode time.
- All 19 project tests pass.

**Why the gain is small: the acceptance limits, measured.**
- On fading levels -17 to -20, the deeper search found 30 true messages the old decoder missed (CRC passed). Of those, 6 were rejected by the discrepancy limit (0.065 to 0.08) and 8 by the sync minimum (6 to 8 tones, needs 9).
- On the 400 noise files, last-try results that reach the CRC check, by band:

  | | Ratio ≤ 0.065 | 0.065 to 0.08 | Above 0.08 |
  |---|---|---|---|
  | Sync ≥ 9 (current) | 69 | 63 | 30 |
  | Sync 6 to 8 | 685 | 650 | 174 |

- The CRC is 12 bits, so a random wrong result passes about 1 time in 4,096. With today's limits that is 69 ÷ 4,096 ≈ 0.017 expected wrong messages per 400 files: about 1 per 24,000 cycles of pure noise (about 99 hours).
- Widening the ratio limit to 0.08 would double that (132 attempts) for 6 more of 800 fading messages. Allowing sync 6 to 8 would make it about 11 times as high. **Decision: limits unchanged.**

### Reading 2 tones at a time, and the Deep option (built and measured 2026-11-19) [S1] [S11] [S12] [S13]

**What the paper says, reread from a saved copy (article pages 11 and 12)** [S1]:
- Soft decisions are made for each block length and "submitted to the decoder, starting with the set for N = 1". Each block length is tried with the standard decode alone or with the last try as well.
- Reading several tones together "improves sensitivity ... when the received signal maintains phase coherence over multiple symbols". Single-tone reading holds up best on fast fading, and longer blocks help in slow fading. On the fastest fading channel the paper tested, it gave no significant gain, because the signal changes within one block.
- The bit metric is the same as ours: the best correlation magnitude with the bit set minus the best with it clear, times an empirical constant K.
- The paper's last try uses the Wu and Hadjicostis preprocessing rules [S5], the same method as our deeper search above.
- Not stated: whether blocks are fixed or sliding. Ours are fixed.
- The method's source [S12] is behind the IEEE paywall and was not read. Its abstract says it covers fade-free signals only.
- From the ITU model's formula (my calculation, not a measurement): at 1 Hz frequency spread, the fading gain is 0.88 correlated across a 2-tone block (0.16 s between the first and last tone centres) and 0.60 across a 3-tone block (0.32 s). So 2-tone blocks should hold up better on fading than 3-tone blocks.

**The Deep option** [S11]:
- WSJT-X offers Fast, Normal and Deep decoding. Its guide says Deep usually gives the best sensitivity, at the cost of slower processing and a slightly higher chance of false decodes.
- JS8Core now has `Js8Engine::set_deep_decoding(bool)` (`include\js8core\engine.hpp`), off by default. It sets `DecodeParams::deep` (`include\js8core\decoder_state.hpp`). The test tool takes `--deep`.
- Rule: a decoder step that measurably raises the chance of a wrong message runs only with Deep. Easy JS8 needs its own switch to turn it on; that code is not ours to open.

**What was built** (`src\decoder\legacy_decoder.cpp`):
- Pass 6: standard decode on 2-tone readings. Runs always.
- Pass 9: last try on 2-tone readings. Deep only.
- The 3-tone last try (pass 10) needs sync 10 or more without Deep (`kBlockOsdMinSyncMatches`); with Deep, 9 as before. Reason below.

**Noise only, 400 files (`scorecard\noise4`): results reaching the CRC check, by pass**

| Pass | Results reaching the CRC check | CRC passed |
|---|---|---|
| 1 to 7, standard decode (1-, 2- and 3-tone) | 0 | 0 |
| 8, last try, 1-tone | 36 | 0 |
| 9, last try, 2-tone (Deep only) | 32 | 0 |
| 10, last try, 3-tone | 30 | 0 |

- Normal: 66 results reach the CRC check, about 0.016 expected wrong messages per 400 files. Deep: 98, about 0.024 (1.5 times). No wrong message in either run.
- Correction, 2026-11-19 [S19]: the pass 10 row above (30) was counted at 9 sync tones. With the final Normal rule (10 sync tones) pass 10 brings 8 results to the CRC check, so Normal is 36 + 8 = **44** (about 0.011 expected wrong messages per 400 files). Pass 8 recounted at exactly 36.

**Which pass found the messages, whole fading set with Deep (400 files):** pass 6: 4; pass 7: 3; pass 8: 207; pass 9: 24; pass 10: 7.
- On fading, the 2-tone last try found about 3 times as many as the 3-tone last try, as the paper and the correlation figures above predict.
- The 2-tone standard pass found only 4, and the 1-tone last try (pass 8) finds those anyway. So 2-tone reading pays off on fading only in the last try, which is the Deep part.

**The two wrong messages seen so far share one pattern.**
- Fading `ffade\S-19_21.wav` (1469 Hz) and crowded `crowd60\S-19_7.wav` (772.4 Hz, a real signal at 773.9 Hz): both from the 3-tone last try, at exactly 9 sync tones, on top of a real weak signal.
- Across the fading, fade-free and crowded sets, the 3-tone last try at exactly 9 gave 2 right and 2 wrong messages. The 1-tone last try at 9 gave 21 right and 0 wrong.
- Hence sync 10 for the 3-tone last try without Deep. It is four events only, so the evidence is thin; the cost is small either way.

**Results** (deciding levels; "before" is commit 02d757d for fading and fade-free, and b85d0af for the crowded set, where 02d757d was not run):

| Set | Before | Normal | Deep |
|---|---|---|---|
| Fading, -17 to -20 dB, 800 messages | 292, 1 wrong | 291, 0 wrong | 305, 1 wrong |
| Fade-free, -19 to -21 dB, 600 messages | 352 | 354 | 358 |
| Crowded: 60 overlapping signals per file, -19 to -21 dB, 1,800 messages (`scorecard\crowd60`) | 283, 1 wrong | 321, 0 wrong | 344, 1 wrong |
| Noise only, 400 files | 0 wrong | 0 wrong | 0 wrong |

- Half-decode point: fading Normal -17.74 dB (unchanged), Deep -17.84 dB; fade-free Normal -20.32 dB, Deep -20.33 dB.
- Time per file: fading 0.110 s before, 0.114 s Normal, 0.130 s Deep. Crowded 0.52 s before (b85d0af), 0.61 s Normal, 0.76 s Deep; slowest crowded file 0.80 s before, 0.91 s Normal, 1.11 s Deep. All inside the limit of twice as slow.
- All 19 project tests pass.


3. **A tuned scaling setting.**
   - The paper scales its readings by a constant K, "adjusted empirically". [S1, page 11]
   - Ours scaled to a fixed spread of 2.83 and had never been tuned. [S6] Since 2026-11-19 Deep uses 6.0 (section 4).
   - ft8_lib uses a different fixed value, also found by experiment. [S2]

### The scaling setting, researched and measured (2026-11-19) [S1] [S2] [S4] [S14] [S15] [S16] [S17] [S18] [S19]

**What the scale does in our decoder**
- `normalize` in `src\decoder\legacy_decoder.cpp` divides each set of 174 readings by its own spread and multiplies by 2.83. It is used for the 1-tone amplitude readings (passes 1, 3, 4, 5), the log readings (pass 2) and the 2- and 3-tone readings (passes 6, 7). Pass 5 multiplies by a further 1.5, so it runs at 4.25.
- Our standard decode is full sum-product (`tanh`/`atanh`, `src\decoder\ldpc.cpp` lines 206 to 233), so the scale changes its results. A min-sum decoder would ignore it.
- The last try (passes 8 to 10) does not depend on the scale: its limit is discrepancy relative to total evidence. Measured: identical noise results at every scale (below).
- The readings are amplitudes (`std::abs`, line 702), despite the variable name `tone_power`.

**Where the 2.83 and other values come from**
- WSJT-X `lib/ft8/ft8b.f90`: same readings as ours (best amplitude with the bit set minus best with it clear), divided by their spread, then `scalefac=2.83`. No comment explains the value. [S15]
- The FT8 paper: K "is adjusted empirically to optimize performance over a range of SNRs and channel conditions". [S1, page 11]
- ft8_lib scales to variance 24 (spread 4.90), with the comment "experimentally found coefficient". Its readings are in decibels (`10*log10` of power, stored in 0.5 dB steps), the same kind as our pass 2 log readings once divided by their spread. [S2: `ft8/decode.c` `ftx_normalize_logl`, `ft8/decode.h` `WF_ELEM_MAG`, `common/monitor.c`]
- A Python re-implementation of WSJT-X calls 2.83 a "fudge factor" with the comment "Square root of 8 ???". That is a guess, not a source.

**What the research says about the right scale**
- The correct reading for this kind of signal is log I0(2a√Es·|y|/N0): the multiplier grows with signal-to-noise, so a fixed scale is a compromise. [S14, MILCOM 2005 equation 3; 2007 equation 1]
- Valenti and Cheng assume the signal and noise levels are known and leave estimating them to later work. [S4, page 1746]
- Their later work estimates both per block. With known levels as the benchmark it lost 0.3 dB with 4 symbols per block and 0.03 dB with 32, on fade-free signals. [S14, 2007 page 3146]
- On turbo codes, too big is safer than too small: "overestimating B is better than underestimating it", quoting a result that signal-to-noise can be overestimated by up to 3 dB with little harm. [S14, 2007 page 3145] Summers and Wilson (1998) are reported to say the same; only the abstract and citing papers were reachable. [S17]
- On LDPC sum-product decoding (our kind), one modem project warns that over-confident readings converge "to the wrong codeword"; that is a stated claim, not a measurement. The same project measured a per-frame scale estimate about 1 dB worse than a fixed scale in fading, because the estimate read low. [S16]
- The main LDPC paper on this (Saeedi and Banihashemi, 2007) could not be reached. [S18]

**Test** [S19]: one build with the scale settable at run time (a copy, never the repo file), checked to decode file-for-file the same as the committed decoder at 2.83. Every value ran on the same files, Normal mode. Values from the sources: 2.83 (WSJT-X), 4.25 (our pass 5), 4.9 (ft8_lib); then 2.0, 6.0, 8.0, 10.0 and 12.0 to find the direction and the peak.

| Scale | Fading, -17 to -20 dB, 800 | Fade-free, -19 to -21 dB, 600 | Crowded, 60 signals per file, -19 to -21 dB, 1,800 |
|---|---|---|---|
| 2.0 | 289 | 352 | not run |
| **2.83 (now)** | **291** | **354** | **321** |
| 4.25 | 293 | 356 | 327 |
| 4.9 | 293 | 356 | 328 |
| 6.0 | 296 | 356 | 328 |
| 8.0 | 296 | 356 | not run |
| 10.0 | 295 | 356 | not run |
| 12.0 | 295 | not run | not run |

- No wrong messages at any value on any set.
- Same files, signal by signal, against 2.83: 6.0 gained 5 / 2 / 7 and lost 0 / 0 / 0; 4.25 gained 2 / 2 / 6 and lost 0 / 0 / 0.
- Pass 2 (log readings) kept at 2.83 with the rest at 6.0: identical totals (296 fading, 356 fade-free). One shared value is enough.
- Which pass decoded, fading: at 2.83 the standard decode (pass 1) found 88 and the last try (pass 8) 144; at 6.0, 141 and 121. Fade-free: pass 8 falls from 63 to 57. The bigger scale moves decodes from the last try to the standard decode.
- Noise only, 400 files, results reaching the CRC check: passes 1 to 7 brought **0** at 2.83, 4.9, 6.0 and 8.0; passes 8 and 10 brought 36 and 8 at every scale. No wrong messages. The warning about over-confident readings did not show up as noise reaching the CRC check.

**Time, crowded set, one file at a time:**

| Scale | Mean per file | Slowest file |
|---|---|---|
| 2.83 (now) | 0.65 s | 0.98 s |
| 4.25 | 0.84 s | 1.34 s |
| 4.9 | 0.93 s | 1.29 s |
| 6.0 | 0.97 s | 1.41 s |

- Why it is slower, counted over the 30 crowded files: the standard decode made about the same number of attempts (16,350 at 2.83, 16,402 at 6.0), but its early-stop rule (`ldpc.cpp` line 180: no progress for 5 rounds, at least 10 rounds, more than 15 failed checks) stopped hopeless attempts 13,282 times at 2.83 and only 6,380 times at 6.0. Attempts running all 60 rounds rose from 2,872 to 9,796, so total rounds rose from 423,143 to 879,335 (2.1 times).
- The early-stop rule was set with the 2.83 scale in place. Bigger readings keep failing attempts looking busy for longer.
- Fading and fade-free files showed no slowdown over the 1.0 s estimate at any value.

The best value is 6.0 (best on all three sets). The side effect is 1.5 times the time on a crowded band. Retuning the early-stop rule for the new scale might remove the slowdown; not tested.

**Changed in the code 2026-11-19: Deep uses 6.0, Normal keeps 2.83.** Extra decoding time belongs in Deep, not Normal. `src\decoder\legacy_decoder.cpp` picks the scale from the Deep setting. All the measurements above were Normal mode, so Deep was tested before the change (same files, Deep on, 2.83 against 6.0) [S19]:

| Deep on | Fading, 800 | Fade-free, 600 | Crowded, 1,800 | Noise, 400 files | Crowded, mean time per file |
|---|---|---|---|---|---|
| 2.83 | 305, 1 wrong | 358 | 344, 1 wrong | 0 wrong | 0.77 s |
| **6.0** | **309, 1 wrong** | **358** | **347, 1 wrong** | **0 wrong** | **1.10 s** |

- 6.0 against 2.83, signal by signal: gained 4 / 0 / 3, lost 0 / 0 / 0.
- The two wrong messages are the same at both scales: `ffade\S-19_21.wav` and `crowd60\S-19_7.wav`, both from the 3-tone last try (section 4, "The two wrong messages seen so far share one pattern"). The scale did not cause them.
- Built decoder checked after the change, on all four sets: Normal decodes exactly as before (291 / 354 / 321, 0 wrong, crowded 0.64 s per file); Deep decodes exactly as the 6.0 test above. 19 of 19 project tests pass. Copy kept as `scorecard\bin\dec-scale6`.

### The give-up rule and the try limit, researched and measured (2026-11-19) [S15] [S2] [S20] [S21] [S22] [S23] [S24]

**Where our rule comes from**
- Our standard decode gives up when the number of failed checks has not dropped for 5 rounds, at round 10 or later, with more than 15 checks failing (`src\decoder\ldpc.cpp` line 180). It is in the first JS8Core commit (587e222) and is the same rule as WSJT-X `bpdecode174_91.f90` and `decode174_91.f90` (2.6.1 and current master). No source explains the numbers 5, 10 and 15. [S15]
- Try limits: ours 60 (pass 5: 150, no give-up rule). WSJT-X FT8: `maxiterations=30`. [S15] ft8_lib: 25 (`kLDPC_iterations`), and no give-up rule at all, only "stop when all checks pass". [S2] WSJT-X in 2017 used "40 iterations for bp", aiming to keep decoding "well under 1 s". [S20]

**What published work says about giving up early**
- On attempts that will fail, the failed-check count "fluctuates in a range"; on attempts that will succeed it falls steadily, starting by round 4 to 6 on the code tested (a 2048-bit code, not ours). [S21]
- Our rule restarts its 5-round count on any drop, even a drop of one, so a bouncing count keeps restarting it. This fits the measurement above: at scale 6.0 it fired 6,380 times instead of 13,282.
- Published rules: compare the failed-check count against fixed limits at three set rounds (2.4 times fewer rounds, 0.04 dB loss, limits found by trial) [S21]; Shin et al. 2007, passed-check count with three limits said not to depend on signal strength; Cui et al. 2007, failed-check sum with two limits that do; Kienle and Wehn 2005, stop when total bit confidence stops growing for 2 rounds (fewest rounds on weak signals, most false alarms, and dependent on scale); Glikiotis and Paliouras 2005, detect the decoder repeating itself. These four are known here only from how [S22] describes them; the originals could not be reached.
- Every rule trades false alarms (giving up on an attempt that would decode: for us, a lost message) against misses (grinding on junk: for us, time). Rules must be tuned with both counted. [S22]
- Damping (blending each round's messages with the previous round's) is used "to mitigate oscillations", and message sizes tend to grow with each round. [S23]
- Stopping rules that detect early success (mutual information, cross-entropy) target turbo codes and finishing early, not giving up; not applicable here. [S24]

**Try limit measured** (scale 6.0, Normal mode, same files; time per file one at a time on the crowded set) [S19]:

| Try limit | Fading, lost of 296 | Fade-free, lost of 356 | Crowded, lost of 328 | Crowded, mean time per file |
|---|---|---|---|---|
| 60 (now) | 0 | 0 | 0 | 0.93 s |
| 50 | 0 | 0 | 2 | 0.88 s |
| 40 | 1 | 0 | 3 | 0.83 s |
| 30 | 2 | 0 | 4 | 0.78 s |
| Scale 2.83, limit 60 (today's decoder) | — | — | — | 0.62 s |

- No wrong messages at any limit. Noise-only not rerun: no standard-decode attempt reached the CRC check on noise with 60 tries, and a lower limit runs the same rounds and stops sooner, so it cannot add one.
- Successful standard-decode attempts needing more than 30 tries at scale 6.0 (all three sets): 13 of 171 fading, 9 of 285 fade-free, 19 of 226 crowded. Some need over 100; those are pass 5, which has its own limit of 150.
- **Result: lowering the try limit is not the fix.** Every cut loses real messages on the crowded set, and even at 30 it is still 1.26 times today's time. The limit stays at 60.
- Next idea, by the research above: a give-up rule that bouncing cannot dodge (checking at set rounds [S21]), then damping [S23]. Neither tested yet.

The paper's method of removing a decoded signal before the next pass is the same approach as ours: estimate the channel with a low-pass filter, then subtract. Both use up to 3 passes. [S1, page 12] [S6, lines 1087 to 1127 and 1168]

### Wrong messages from the last try: research (2026-11-19) [S25] [S26] [S27] [S28] [S29]

**The question.** With Deep, the fading and crowded sets each give 1 wrong message, both from the 3-tone last try at 9 sync tones, on top of a real weak signal (above). Four events cannot give a rate. What do others use to keep last-try results honest, and how can the rate be measured?

**What WSJT-X does after its last try (FT8)** [S25]:
- At most 36 hard errors (`nharderrors.gt.36` rejected).
- The all-zero codeword rejected (ours does the same).
- A message-format check: the 3-bit message type and subtype must be valid, and the message must unpack (`unpack77`); some odd forms are rejected too.
- A "likely false decode" rule: rejected if sync is 10 or less of 21 **and** the measured signal-to-noise is below -25 dB.
- Minimum sync before decoding at all: more than 6 of 21 at Deep, more than 8 at Normal.
- Its CRC is 14 bits; ours is 12, so a random result passes ours 4 times as often (1 in 4,096 against 1 in 16,384).
- It reports a quality figure, 1 - (hard errors + discrepancy) / 60, to the user (`ft8_decode.f90`).

**What published work says**
- Forney's rule (1968): accept the best answer only if it is clearly more likely than every other answer together; otherwise give no answer. In practice the runner-up stands in for "every other answer". [S26] [S27] [S28]
- Sauter et al. (2025), short codes: a likelihood threshold beats a CRC for catching wrong answers **when the signal model is accurate**. When the receiver's picture of the channel is off (their test: imperfect phase knowledge), the CRC is more robust and threshold tests "suffer a significant performance loss". [S26] Our signals fade and the signal-to-noise is unknown, so this argues for checks that do not rest on likelihood alone.
- Yuan, Médard, Galligan and Duffy (SO-GRAND, 2024): the chance a found answer is wrong grows with how many candidates were tried before it, about (2^k - 1)/(2^n - 1) per candidate for a random code. [S27] For us: every last-try result that reaches the CRC check is one more chance (1 in 4,096) of a wrong message.

**How JS8 messages can be checked.** JS8Core has functions that unpack each frame type (`src\protocol\varicode_frames.cpp`: heartbeat, compound, directed, data, fast data). Some reject malformed text. How many random payloads pass them is not known; it has to be measured. [S29]

**Measuring the rate without waiting for rare events.** As on the noise set (above), count the last-try results that reach the CRC check on the signal sets, split by pass and sync tones. Those that are not the sent message pass the CRC about 1 time in 4,096, so the count gives the expected wrong-message rate long before many wrong messages are seen.

### Wrong messages from the last try: measured, and Forney's test added to Deep (2026-11-19) [S30]

**Test sets.** The three signal sets above, plus fresh ones with new seeds so no limit is judged on the files it was picked from: `scorecard\ffade2` (fading, seed 12, 100 files per level, -17 to -20 dB), `fflat2` (fade-free, seed 12, 100 per level, -19 to -21 dB), `crowd2` (60 signals per file, seed 32, 20 files per level, -19 to -21 dB).

**Where the chances of a wrong message come from** (first three sets, Deep): last-try results reaching the CRC check without being the sent message: fading 1,208, fade-free 388, crowded 1,323, noise 98.
- Most are at 11 or more sync tones, on top of real weak signals. Few are at 9.
- Expected wrong messages: 2,919 ÷ 4,096 ≈ 0.71; seen: 2. Normal on the same files: 1,803 ≈ 0.44; seen: 0. Fresh sets: Deep 5,836 ≈ 1.4, seen 2; Normal 3,564 ≈ 0.9, seen 1.
- So the wrong messages match chance at 1 in 4,096 per attempt. **The "9 sync tones" pattern was chance:** a fresh-set wrong message came at 14 sync tones, in both Normal and Deep.
- Per message found, the 1-tone last try (pass 8) brings about 4 failed results to the CRC check; the 2-tone and 3-tone last tries (passes 9, 10) about 18 and 21.

**Checks measured, and what each would do** (right last-try messages lost / wrong-message chances removed):

| Check | First sets, Deep | Fresh sets, Deep | Verdict |
|---|---|---|---|
| Hard errors at most 36 (WSJT-X) | 4 of 341 / 6% | not run | Too little effect |
| Sync ≤ 9 and SNR below -30 dB (WSJT-X rule, our SNR scale) | 1 of 341 / 9% | 3 of 663 / 10% | Too little effect |
| Sync ≤ 10 and SNR below -30 dB | 3 of 341 / 14% | 12 of 663 / 15% | Too little effect, costs grow |
| Frame-format check with JS8Core's unpackers | — | — | Rejects 13% of random frames; both wrong messages passed it |
| **Best answer must beat the runner-up by 0.2% of the evidence** (Forney) | 18 of 341 / 43% | 45 of 663 / 41% | **Taken for Deep** |

- WSJT-X's -25 dB does not carry over: our decoder reports about 8 dB lower for the same signal (`scorecard\synth_gen.cpp`), and right and failed results overlap on signal strength.
- The runner-up gap is the measure Forney's rule calls for [S26] [S27]. It separates right from failed results far better than sync, signal strength, hard errors or the discrepancy alone. Of the 4 wrong messages seen, 3 had gaps under 0.002 (0.0007, 0.0008, 0.0014); the fourth 0.004.

**Full decoder with the gap test, all six sets** (passes after the last try can still find a rejected message, so this is the real cost):

| | Messages | Wrong seen | Wrong-message chances | Expected wrong |
|---|---|---|---|---|
| Normal (unchanged) | 2,953 | 1 | 5,367 | 1.31 |
| Deep before | 3,111 | 4 | 8,755 | 2.14 |
| Deep, gap 0.001 | 3,089 | 2 | 6,740 | 1.65 |
| **Deep, gap 0.002 (now)** | **3,061** | **1** | **5,067** | **1.24** |
| Deep, gap 0.003 | 3,038 | 1 | 3,747 | 0.91 |
| **Normal, gap 0.002 (now)** | **2,907** | **0** | **3,159** | **0.77** |

- **Decision: Deep uses gap 0.002** (now `kOsdMinRunnerUpGap`, `src\decoder\legacy_decoder.cpp`; runner-up from `ordered_statistics_decode`, `src\decoder\ldpc.cpp`). Deep then has fewer wrong-message chances than Normal and still decodes 108 more messages (3.7%). Cost: 50 messages (1.6%) against Deep before.
- Built decoder checked: Normal decodes file for file as before on all seven sets; Deep gives exactly the figures above; noise 0 wrong; busy band 1.12 s per file (1.15 s before). 19 of 19 project tests pass. Copy kept as `scorecard\bin\dec-forney`.
- **Normal uses the same test since 2026-11-19 (Rob's decision):** 41% fewer chances (5,367 → 3,159) for 46 of 2,953 messages (1.6%); the 1 Normal wrong message seen (`ffade2\S-20_4.wav`) is gone. Built decoder checked: Normal gives exactly the measured figures (282 / 567 / 354 / 699 / 315 / 690), noise 0 wrong, busy band 0.62 s per file (0.64 s before); Deep decodes file for file as before. 19 of 19 project tests pass. Copy kept as `scorecard\bin\dec-forney2`. The constant is now `kOsdMinRunnerUpGap`.
- What a busy band means in time: on the crowded sets (60 weak signals per 15 s cycle), Deep before had about 46 chances per cycle, 1 wrong message per about 90 cycles (22 minutes); now about 28 per cycle, about 1 per 145 cycles (36 minutes). Real bands mix strong and weak signals, so these are worst cases.

### Feeding the last try the standard decode's output: research (2026-11-19) [S33] [S34] [S8] [S35]

**What ours does now.** The last try (passes 8 to 10, `src\decoder\legacy_decoder.cpp`) orders its search by the received values alone, after the standard decode (belief propagation) has given up. The standard decode's own output is thrown away. [S6]

**What the papers found** (all four tested on/off signals in steady noise, not 8-tone signals or fading):
- **Fossorier 2001** [S33]: run the search after every round of the standard decode, ordered by that round's output, and score each candidate against the received values. On a 504-bit code this beat the standard decode by 0.55 dB, on a 1008-bit code by 0.25 dB, on a 155-bit code by about 1.2 dB. The 155-bit result matched a plain order-4 search after 10 rounds. Shorter codes gain more; ours is 174 bits. **Running the standard decode to the end and then searching once, as ours does, gave "negligible improvement"** (his Fig. 8).
- **Zhang, Yue, Li, Vucetic 2023** [S34]: when the standard decode fails, run it again from the start for only a few rounds, with the feedback from the checks multiplied by a setting below 1 (best 0.5 to 0.65 on their code, found by trial), then search once on that output. The number of rounds is ⌊girth/4⌋ + 1, where girth is the shortest loop in the code's check graph. Their order-2 search fed this way matched a plain order-3 search; order-3 matched a plain order-4. Feeding the search the output after 30 rounds was worse on both error rate and time.
- **Li and Yu 2025** [S8]: a trained neural network turns the standard decode's round-by-round output into the search order. Needs training; heavier.
- **Ma and Du 2015** [S35]: adds up the standard decode's values over all rounds (the method of Jiang, Zhao, Xu, Zhang 2007, which could not be found free) and feeds the total to the search.

**Our code's girth, computed 2026-11-19** from `kBitChecks` (`src\decoder\decoder_tables.hpp`, 174 bits, 87 checks): **8**. Zhang's rule gives **3 rounds**.

**Choice: Zhang's method first.** It keeps one search per pass, as now, so the chance of a wrong message per result reaching the CRC check stays 1 in 4,096. Fossorier's version searches after every round: more results reaching the CRC check (how many more is not known) and more time. Scoring stays against the received values, as in Fossorier, so the discrepancy and runner-up limits keep their meaning.

**Not known before measuring:** whether the gain carries over to 8-tone signals with fading; how much it adds to our order-2 search with the Wu and Hadjicostis order-3/4 additions; the best feedback setting for our code.

### Feeding the last try the standard decode's output: built and measured (2026-11-19) [S36]

**What was built.** `refine_reliabilities` (`src\decoder\ldpc.cpp`): 3 rounds of belief propagation on the last try's evidence, check messages multiplied by 0.6. `ordered_statistics_decode` takes the result as `order_by`: it picks the search positions and starting bits; candidates are still scored against the evidence. Passes 8 to 10 use it (`kRefineRounds`, `kRefineFeedback`, `src\decoder\legacy_decoder.cpp`). The callsign-hint retry is unchanged.

**Settings.** On the fading set (-17 to -20 dB), 2 to 4 rounds and feedback 0.5 to 1.0 all gave 285 to 288 messages against 282. The setting barely matters; 3 rounds (Zhang's rule) and 0.6 kept.

**A slowdown found and removed.** With the refine on, the order-4 search scored 18 times as many candidates on the crowded set (3.45 million → 61.7 million in Normal, 5.3 → 253 million in Deep): time per file +26% Normal, +53% Deep. Cause: the refined starting bits agree with more of the reliable positions, so the Wu and Hadjicostis filter passes far more candidates. Judging the filter against the received bits instead changed almost nothing (59.4 million). Without the order-4 search, the refine keeps almost all its gain: order 4 adds 53 messages without the refine but only about 9 with it, as Zhang reports (a refined order m - 1 search matches a plain order m). **So the order-4 search is skipped when the search is refined.**

**Results, all six Normal-speed signal sets plus 400 noise files** (chances = last-try results reaching the CRC check that are not the sent message, each 1 in 4,096):

| | Normal messages | Normal chances | Deep messages | Deep chances | Wrong seen |
|---|---|---|---|---|---|
| Before | 2,907 | 3,159 | 3,061 | 5,068 | Normal 0, Deep 1 |
| **Refine, gap 0.002 (built)** | **2,974** | **3,390** | **3,124** | **5,324** | Normal 0, Deep 1 |
| Refine, gap 0.0025 (not built) | 2,966 | 2,867 | 3,108 | 4,425 | Normal 0, Deep 1 |
| Before, gap 0.0025 (for comparison) | 2,901 | 2,716 | not run | not run | Normal 0 |

- Built version: Normal +67 messages (+2.3%) for +231 chances (+7.3%, expected wrong 0.77 → 0.83 on these sets); Deep +63 (+2.1%) for +256 (+5.1%).
- With the runner-up gap raised to 0.0025, the refine gives more messages **and** fewer chances than before in both modes. Not built: the gap is Rob's decision.
- Noise files: no decodes in any setting.
- **Time,** crowded set, one file at a time: Normal 0.51 s per file before and after; Deep 0.92 s before, 0.91 s after.
- **Fast and Turbo** (all their sets): Fast Normal 3,183 → 3,223, Deep 3,246 → 3,283; Turbo Normal 2,476 → 2,500, Deep 2,524 → 2,556. Wrong messages: the same 4 (Fast) and 1 (Turbo) as before in Normal, the same files and texts; in Deep the same counts (texts not compared). Wrong-message chances at these speeds not counted.
- **Checks:** with the refine switched off, the test build matched the previous decoder file for file (fade-free set). The built decoder matches the measured test setting file for file on all seven Normal-speed sets in Normal and Deep. 19 of 19 project tests pass.

**Runner-up gap raised to 0.0025, built 2026-11-19 (Rob's decision)** [S36]. No source gives a gap value for a code like ours; Forney's rule, Ma and Du and Zhang et al. all set their thresholds by measurement [S26] [S27] [S34] [S35]. Measured against the decoder before the refine (gap 0.002), all sets, messages / wrong-message chances:

| | Before | Now (refine, gap 0.0025) | Change |
|---|---|---|---|
| Normal speed, Normal | 2,907 / 3,159 | 2,966 / 2,867 | +59 messages, −9% chances |
| Normal speed, Deep | 3,061 / 5,068 | 3,108 / 4,425 | +47, −13% |
| Fast, Normal | 3,183 / 1,960 | 3,200 / 1,684 | +17, −14% |
| Fast, Deep | 3,246 / 3,098 | 3,267 / 2,508 | +21, −19% |
| Turbo, Normal | 2,476 / 2,072 | 2,491 / 1,676 | +15, −19% |
| Turbo, Deep | 2,524 / 3,335 | 2,544 / 2,588 | +20, −22% |

- Wrong messages seen: Normal speed 0 (Normal) and 1 (Deep), as before; Fast 4 → 3; Turbo 1 → 1. Noise files: no decodes.
- Against the refine at gap 0.002 (f173817), 0.0025 costs 8 to 23 messages per speed and mode and removes 14% to 20% of the chances.
- Checks: the built decoder matches the measured test setting file for file on all seven Normal-speed sets in Normal and Deep; 19 of 19 project tests pass. Time not re-measured (the gap only rejects answers already found).
- Caution from Sauter et al. [S26]: gap-style tests lose much of their benefit when the receiver's picture of the signal is off, as on real fading audio; on-air behaviour is not known.

### Normal's 10-sync-tone rule for the 3-tone last try: research and measurement (2026-11-19) [S25] [S37] [S38] [S39]

The rule (`kBlockOsdMinSyncMatches = 10`, `src\decoder\legacy_decoder.cpp`) came from four events at exactly 9 sync tones (2 right, 2 wrong), later shown to be chance (above).

**Research:**
- **WSJT-X** [S25]: one sync minimum, checked once before any decoding: more than 8 of 21 in Normal, more than 6 in Deep (more than 7 for the 2-symbol reading). The same minimum for its 1-, 2- and 3-symbol readings. Never stricter for the 3-symbol reading.
- **ft8mon** [S38]: no sync minimum for its last try. It runs the last try only when the standard decode satisfied at least 70 of 83 checks.
- **WSJT-X developers, 2017** [S37]: on 527 real recordings the last try gave 14 of 574 decodes, none false. Franke: the last try "can only be successful if it is given candidates". No sync numbers.
- **Published papers:** none found that sets a sync minimum for a last try.

**Measured** [S39]: Normal mode, today's decoder (refine, gap 0.0025), pass 10 at 10 sync tones (now) against 9. Messages / wrong-message chances:

| | 10 sync tones (now) | 9 sync tones | Change |
|---|---|---|---|
| Normal speed (7 sets) | 2,966 / 2,867 | 2,977 / 3,150 | +11 messages (+0.4%), +283 chances (+9.9%) |
| Fast (6 sets) | 18,489 / 12,508 | 18,517 / 13,474 | +28 (+0.15%), +966 (+7.7%) |
| Turbo (6 sets) | 9,545 / 11,043 | 9,574 / 11,807 | +29 (+0.3%), +764 (+6.9%) |

- Noise files, chances: Normal speed 22 → 31, Fast 10 → 16, Turbo 0 → 0. No decodes on noise. Wrong messages seen: unchanged (0, 4, 3).
- 9 sync tones gains about 120 to 160 messages per expected extra wrong message. Deep against Normal (same build) gains 142 messages for 1,558 chances, about 370 messages per expected wrong message. Dropping the rule is a worse trade than the one Deep already makes.
- **Decision: the rule stays.** Normal keeps 10; Deep keeps 9. The reason is now this measurement, not the four events. No code change.

## 5. The fading gap

- Until 2026-11-19 all our test audio was fade-free: tones at constant strength plus noise. [S3] The generator now has the ITU fading model; see "Measured on fading" below. [S9]
- FT8 loses 2.2 dB going from fade-free to mid-latitude disturbed fading (-20.8 to -18.6). [S1, Table 6]
- Reading 1, 2 and 3 tones together gains 0.7 dB fade-free but only 0.5 dB on that fading channel. [S1, Table 5]
- The paper builds its fading tests from the ITU standard model, ITU-R F.1487 [S7]: two fading paths with set frequency spread and delay. [S1, page 14]

### The ITU fading model (read in full) [S7]

- **Model (Annex 1, section 2, the "Watterson model"):**
  - The signal passes through a delay line with one tap per path.
  - Each tap multiplies the signal by a random complex gain: zero mean, real and imaginary parts independent with equal strength (Rayleigh fading).
  - Each gain's power spectrum is a Gaussian curve. "Frequency spread" is 2σ of that curve.
  - Noise is added after the paths are summed.
- **Test setup (Annex 3, section 1):** two independently fading paths, equal average strength, equal frequency spread, no frequency shift, separated by the "differential time delay".
- **Parameter sets (Annex 3, sections 2 to 4):**

  | Condition | Frequency spread (Hz) | Differential delay (ms) |
  |---|---|---|
  | Low latitude, quiet | 0.5 | 0.5 |
  | Low latitude, moderate | 1.5 | 2 |
  | Low latitude, disturbed | 10 | 6 |
  | Mid-latitude, quiet | 0.1 | 0.5 |
  | Mid-latitude, moderate | 0.5 | 1 |
  | Mid-latitude, disturbed | 1 | 2 |
  | Mid-latitude, disturbed near vertical incidence | 1 | 7 |
  | High latitude, quiet | 0.5 | 1 |
  | High latitude, moderate | 10 | 3 |
  | High latitude, disturbed | 30 | 7 |

- These match the values the FT8 paper lists in its Table 6. [S1, page 14]
- **Test length (Annex 3, section 6):** at least 3,000 ÷ frequency spread seconds. At 1 Hz that is 3,000 s, about 200 JS8 Normal messages of 15 s each, per signal level. At 0.1 Hz it is 30,000 s. Fading tests need far more messages than our fade-free tests.
- Nothing needed to build the model into our test audio is missing from the standard.

### Measured on fading (2026-11-19) [S9]

**The fading model in the test generator.**
- `scorecard\synth_gen.cpp` has a new option, `fade=<spread Hz>,<delay ms>`. It applies the two-path model above: each path's gain is filtered complex Gaussian noise with a Gaussian spectrum of σ = spread ÷ 2, and the paths have equal average power. `files=` and `levels=` set the set size.
- **Checked against the standard** at spreads of 0.1, 1, 10 and 30 Hz. All within a few percent of the model:
  - average power 0.499 to 0.512 (want 0.500);
  - time spent below 10% of average power 9.4% to 9.9% (want 9.5%, the Rayleigh figure);
  - correlation of the gain with itself 0.25 ÷ spread s later, 0.737 to 0.742 (want 0.735); 0.5 ÷ spread s later, 0.288 to 0.315 (want 0.291);
  - correlation between the two paths -0.005 to 0.007 (want 0).
- Without `fade=`, output is unchanged: the old 48-file set came out byte-identical.
- A faded set has the same messages, frequencies, times and noise as the fade-free set with the same seed, so the two compare directly.

**Test.** Seed 11, levels -15 to -22 dB, 50 files of 4 signals per level: 200 messages per level, the minimum the standard asks for at 1 Hz spread. One set mid-latitude disturbed (`fade=1,2`, folder `scorecard\ffade`), one fade-free (folder `scorecard\fflat`). Decoders: ours at commit b85d0af without callsign hints, and the PC decoder run as a test program.

| Level (dB) | Ours, fade-free | Ours, fading | PC, fade-free | PC, fading |
|---|---|---|---|---|
| -15 | 200 | 187 | 200 | 170 |
| -16 | 200 | 170 | 200 | 140 |
| -17 | 199 | 134 | 198 | 87 |
| -18 | 198 | 84 | 195 | 55 |
| -19 | 187 | 47 | 164 | 14 |
| -20 | 120 | 16 | 87 | 6 |
| -21 | 30 | 4 | 16 | 0 |
| -22 | 3 | 0 | 4 | 0 |
| Wrong messages | 0 | 1 | 0 | 0 |

Half decode at (straight line between the two levels around 50%):

| Decoder | Fade-free | Fading | Loss |
|---|---|---|---|
| Ours | -20.2 dB | -17.7 dB | 2.5 dB |
| PC decoder | -19.8 dB | -16.8 dB | 3.0 dB |
| FT8, best setup in the paper [S1, Table 6] | -20.8 dB | -18.6 dB | 2.2 dB |

- Fade-free, this new 1,600-message set gives the same -20.2 dB as the older sets in section 2.

**Which decoder pass found each message** (a diagnostic copy of the decoder, never the repo file):

| Pass | Fade-free | Fading |
|---|---|---|
| 1 to 5, standard decode, 1-tone readings | 1,024 | 429 |
| 6, standard decode, 3-tone readings | 34 | 4 |
| 7, last-try decode, 1-tone readings | 59 | 193 |
| 8, last-try decode, 3-tone readings | 20 | 16 right, 1 wrong |

- On fading, the last-try decode found 210 of 643 messages (33%); fade-free, 79 of 1,137 (7%). So improvements to the last try (section 4, method 2) should matter more on fading than fade-free. This is reasoning from these counts, not a measurement of a deeper last try.

**The wrong message.**
- File `ffade\S-19_21.wav`. A real faded signal was at 1469.64 Hz; the decoder reported a different message at 1469.25 Hz, at the right time.
- Found by pass 8 in the first subtraction pass, with 9 of 21 sync tones matching (the lowest allowed, `kOsdMinSyncMatches`, `src\decoder\legacy_decoder.cpp` line 54) and a discrepancy of 0.056 of the evidence (limit 0.065, line 55).
- Neither limit separates it from right answers on this set:
  - 29 of the 209 right last-try decodes had a higher discrepancy than 0.056; lowering the limit to stop this one would lose them.
  - 16 right last-try decodes had 9 sync tones; raising the minimum to 10 would lose them to stop this one.
- So it is 1 wrong in 643 faded messages, with no simple fix found.

### The other ITU fading conditions, measured (2026-11-19) [S1] [S7] [S40]

Normal speed, Normal mode unless marked. One set per condition: 50 files × 4 signals per level, levels -15 to -22 dB (1,600 signals). High-latitude quiet (0.5 Hz, 1 ms) has the same numbers as mid-latitude moderate, so it was not run twice. Messages / wrong-message chances:

| Condition (spread Hz, delay ms) | Original (cba17f3) | Ours, Normal | Ours, Deep |
|---|---|---|---|
| Mid-latitude quiet (0.1, 0.5) | 595 | 726 / 340 (+22%) | 744 / 619 |
| Low-latitude quiet (0.5, 0.5) | 481 | 666 / 468 (+38%) | 686 / 728 |
| Mid-latitude moderate = high-latitude quiet (0.5, 1) | 478 | 682 / 416 (+43%) | 697 / 681 |
| Mid-latitude disturbed near vertical (1, 7) | 445 | 638 / 435 (+43%) | 653 / 739 |
| Low-latitude moderate (1.5, 2) | 397 | 603 / 450 (+52%) | 616 / 738 |
| Low-latitude disturbed (10, 6) | 0 | 0 / 92 | 0 / 184 |
| High-latitude moderate (10, 3) | 0 | 0 / 114 | 0 / 210 |
| High-latitude disturbed (30, 7) | 0 | 0 / 19 | 0 / 41 |

- Wrong messages seen: 0 in all three columns. Noise files (`noise4`): chances 22 Normal, 42 Deep; no decodes.
- **The gains hold on every condition up to 1.5 Hz**: +22% to +52% over the original. They grow with faster fading. Deep adds 2% to 3% more messages for about 1.7 times the chances.
- **The 2-tone and 3-tone readings did not hurt** where fading is fast but decodable (1.5 Hz): ours beats the original by the most there.
- **10 Hz and 30 Hz: nothing decodes, in the original or ours.** A spot check at 0, -5 and -10 dB (10 files each): 3 Hz decodes 40 of 40 at every level, 5 Hz 28 to 39 of 40, 10 Hz (3 ms and 0 ms delay) and 30 Hz 0 of 40, even at 0 dB.
- **This is a real gap, not the mode's limit.** The FT8 paper's Table 6 gives WSJT-X's FT8 a decoding threshold of -8.6 dB on high-latitude moderate (10 Hz, 3 ms) [S1, page 14]. JS8 Normal uses the same tones and tone spacing as FT8. Where JS8Core fails (finding the signal, sync, or the decode) is not known yet.
- The generator's fading math was re-checked against the standard: spread = 2σ of a Gaussian spectrum (`scorecard\synth_gen.cpp`, lines 75 to 84) [S7].
- On the 10 Hz and 30 Hz sets the last try spends 92 to 210 wrong-message chances for no messages.
- **Where the 10 Hz signals are lost (stage check, 2026-11-19)** [S41]: 24 signals (6 files) at 0 dB, 10 Hz spread, 3 ms delay, against the same files at 3 Hz (2 ms). At 3 Hz every signal is found, 12 to 18 of 21 sync tones are read right, and the standard decode succeeds with 1 to 14 hard errors. At 10 Hz, 20 of 24 signals are found (search score 1.7 to 5.7, minimum 1.5) and the fitted frequency is within 3 Hz, but only **2 to 14 of 21 sync tones are read right**, and the standard decode never succeeds. The loss is in reading the tones, not in finding the signal.
- Why the tones are misread: at 10 Hz spread (σ = 5 Hz) a tone's power spreads onto the tones 6.25 Hz either side, each getting about 0.46 of the centre's average power (exp(−6.25² ÷ (2 × 5²))). In any one symbol the strongest of the three is then the right one only about half the time, at any signal level. That matches the measured sync counts. Stronger signals cannot help, which fits the 0 of 40 at 0 dB.
- **Why FT8 still decodes, likely:** FT8 maps bits to tones with a Gray code [S1, page 9; S15, `graymap`], so a tone misread as its neighbour flips 1 bit. JS8 maps the 3 bits straight to the tone number (`legacy_encode`, `src\decoder\legacy_decoder.cpp`), so a neighbour misread flips 1 to 3 bits (tone 3 read as 4 flips all three). Not proven: the deciding test is the same audio with Gray-mapped test signals and a matching test decoder. The mapping is part of JS8's on-air format, so a fix has to come from the receiver.
- **Receiver-side fixes, researched 2026-11-19** [S42] [S43] [S44]: (1) WSJT-X's Q65 fast-fading decoder (Palermo and Taylor) scores each tone by the power in it and the bins around it, each weighted by t ÷ (1 + t) ÷ noise, where t is how much signal the spread puts in that bin; this is the textbook detector for a fading tone of known spread. Read from a description of the code (GPL, nothing copied). (2) Bit readings summed over all 8 tones instead of the strongest tone, which matters more without Gray coding. (3) Iterative demapping, about 1 dB on 8-tone noncoherent FSK with LDPC on Rayleigh fading [S43]; sources say it gains most with non-Gray mappings, but not from a direct LDPC test. Not built.
- **Fixes 1 and 2, built as a test and measured (2026-11-19)** [S45]: an extra try at the end of pass 7, only when every earlier pass failed. Weights come from the 21 sync tones (centre bin, the bins either side, and the rest as noise). Messages out of 100 signals per level:

  | Set | 0 dB | -4 dB | -8 dB | -12 dB |
  |---|---|---|---|---|
  | High-latitude moderate (10 Hz, 3 ms), now | 0 | 1 | 0 | 0 |
  | High-latitude moderate, with the new reading | 21 | 19 | 8 | 2 |
  | Low-latitude disturbed (10 Hz, 6 ms), now | 0 | 0 | 0 | 0 |
  | Low-latitude disturbed, with the new reading | 21 | 28 | 11 | 1 |

- High-latitude disturbed (30 Hz): still 0 of 400. Wrong messages: 0 everywhere. Wrong-message chances: +32 on these sets, +5 on the seven Normal-speed sets, noise unchanged (22).
- Other sets: the -15 to -22 dB fading sets gained 20 messages (3,315 → 3,335); the seven Normal-speed sets gained 14 (2,966 → 2,980). Nothing lost. Rescaling the new readings like the others (setting 2) gained less: 68 at 10 Hz instead of 111.
- Still far from FT8's 50% at -8.6 dB. The sync count was named as the likely next loss; that was wrong (next item). Time cost not measured.
- **Correction and follow-up (2026-11-19)** [S41] [S46]: the sync count is not the main loss. In the stage check it dropped 3 of 24 signals at 10 Hz, 0 dB; 4 had no candidate within 3 Hz; 17 reached the decode passes. Each possible cause in the decode stage was then switched on alone (both 10 Hz sets, 800 signals):

  | Setting | Messages | Wrong |
  |---|---|---|
  | New reading (as above) | 111 | 0 |
  | Plus accept on CRC alone (no 39/60 disagreement limit) | 111 | 0 |
  | Plus 150 rounds, no early give-up | 121 | 0 |
  | Plus last try (ordered statistics) on the new readings | **255** | **1** |

- With the last try on the new readings, out of 100 per level: high-latitude moderate 41 / 47 / 28 / 7 at 0 / -4 / -8 / -12 dB; low-latitude disturbed 51 / 46 / 29 / 6. FT8's threshold (50%) is -8.6 dB; ours is now between -4 and -8 dB. 30 Hz still 0.
- The test's last try had none of the existing limits (sync count, discrepancy, runner-up gap), so its wrong-message chances were not counted; the 1 wrong message came from that. A built version would put the new readings through the same limits as passes 8 to 10 and be measured for chances.
- **Built 2026-11-19** [S47] (`src\decoder\legacy_decoder.cpp`, `kSpreadMinShare`, `kSpreadMinSync`): the spread reading is used only when the sync tones show spread (neighbour signal at least 0.2 of the centre's). Then pass 7 also runs the standard decode on it, and a new pass 11 runs the last try on it, needing at least 9 sync tones read right by the spread reading and passing the same discrepancy and runner-up limits as passes 8 to 10. Normal and Deep.
- Picking the two minimums (10 Hz sets `itu_hm_s`, `itu_ld_s`, 800 signals, plus `ffade`, `crowd60`, `noise4`): with no spread minimum, slow fading gained 58 messages but chances on the crowded set doubled (518 → 1,124); at 0.2, 10 Hz went 111 → 250 for 1 more noise chance; 0.4 lost 10 Hz messages (170); sync 7 added chances, sync 11 lost messages.
- **Checked on fresh 10 Hz sets** (`itu_hm_f`, `itu_ld_f`, seeds 81 and 82): 101 → 253 messages, 0 wrong.
- All seven Normal-speed sets: Normal 2,966 / 2,867 → 2,966 / 2,886 (same messages, +0.7% chances); Deep 3,108 / 4,425 → 3,108 / 4,443; wrong messages unchanged (0 Normal, 1 Deep). Noise: 22 → 23 chances. The -15 to -22 dB 10 Hz sets (`itu_ld`, `itu_hm`) gain chances for no messages (92 → 161 and 114 → 167), as no decoder reaches those levels at 10 Hz.
- Time on the crowded set (60 signals per file): 0.470 → 0.474 s per file (+0.9%). A first version that ran the pass-7 decode on every failed candidate was 7% slower (0.480 → 0.515 s), over the 2-times-original limit, and gained 14 slow-fading messages; it was not kept.
- Project tests: 19 of 19 pass. 30 Hz still decodes nothing.
- **Decision (Rob, 2026-11-19): it stays in Normal as well as Deep.** Reason: on ordinary audio it adds about 0.005 expected wrong messages per full test run (+0.7% chances, wrong messages unchanged), against 150% more messages on 10 Hz fading, where Normal otherwise decodes almost nothing.
- **Short-test caution:** the standard asks for 3,000 ÷ spread seconds per level [S7]. These sets have 50 files (750 s) per level, enough for 4 Hz and up; the 0.1 Hz to 1.5 Hz results are short tests.

### The fast-fading fix at Fast and Turbo, measured (2026-11-20) [S48]

The fix (5ad9bbc) has no speed check, so it runs at Fast and Turbo too. It had not been measured there. Before = a962669, after = 5ad9bbc.

On the existing Fast and Turbo sets (flat, fading, three crowded sets, noise), messages / wrong messages / wrong-message chances:

| Speed and mode | Before | After |
|---|---|---|
| Fast, Normal | 18,489 / 4 / 12,508 | 18,489 / 4 / 12,646 (+1.1%) |
| Fast, Deep | 18,885 / 5 / 19,954 | 18,885 / 5 / 20,091 (+0.7%) |
| Turbo, Normal | 9,545 / 3 / 11,043 | 9,545 / 3 / 11,089 (+0.4%) |
| Turbo, Deep | 9,873 / 2 / 16,894 | 9,873 / 2 / 16,938 (+0.3%) |

- Noise sets: chances unchanged (Fast 10 Normal, 23 Deep; Turbo 0).
- Time on the crowded sets (`bcrowd`, `ccrowd`, 80 files each): Fast 0.335 → 0.341 s per file (+1.8%, 1.53 times the original); Turbo 0.184 → 0.187 s (+1.6%, 1.43 times the original). Limit is 2 times. The wrong messages there (2 Fast, 1 Turbo) are the same in both builds.

New fast-fading sets, 100 signals per level, Normal mode, messages before → after (wrong: 0 everywhere):

| Set | 0 dB | -4 dB | -8 dB | -12 dB | Chances |
|---|---|---|---|---|---|
| Fast, high-latitude moderate (10 Hz, 3 ms) | 28 → 64 | 24 → 52 | 11 → 42 | 2 → 12 | 150 → 177 |
| Fast, low-latitude disturbed (10 Hz, 6 ms) | 29 → 66 | 27 → 58 | 15 → 50 | 3 → 9 | 119 → 155 |
| Fast, high-latitude disturbed (30 Hz, 7 ms) | 0 → 0 | 0 → 0 | 0 → 0 | 0 → 0 | 11 → 15 |
| Turbo, high-latitude moderate (10 Hz, 3 ms) | 97 → 97 | 93 → 93 | 70 → 70 | 11 → 11 | 130 → 143 |
| Turbo, low-latitude disturbed (10 Hz, 6 ms) | 99 → 99 | 91 → 91 | 71 → 71 | 9 → 9 | 99 → 107 |
| Turbo, high-latitude disturbed (30 Hz, 7 ms) | 0 → 12 | 0 → 13 | 0 → 1 | 0 → 0 | 43 → 84 |

- **Fast: the fix more than doubles 10 Hz messages** (139 → 353 of 800). Fast decodes 10 Hz before the fix (unlike Normal) because its tones are 10 Hz apart, not 6.25 Hz.
- **Turbo: no gain at 10 Hz** (tones 20 Hz apart; it already reads them), but **30 Hz decodes for the first time anywhere**: 26 of 400. Fast and Normal still decode nothing at 30 Hz.
- Decision: the fix stays at every speed. It costs 0.3% to 1.8% more chances and time on ordinary audio, and gains at Fast (10 Hz) and Turbo (30 Hz). No code change.
- Short-test caution as above: 25 files per level.

### Iterative demapping: research (2026-11-20) [S4] [S43] [S44]

Iterative demapping redoes the tone reading after each decoder round. Each tone is weighted by the decoder's current belief in the other bits of that tone's label.

- **The formula, the same in all three sources:** a bit's reading = log of (sum over the tones whose label has that bit = 1 of tone likelihood × belief in the tone's other bits) ÷ (the same sum over tones with the bit = 0). The bit's own belief is left out. With all beliefs equal, this is the non-iterated reading. [S4, equations 4 to 8; S44, equation 3; S43 (2017), equations 27 and 30]
- **Gain, Valenti and Cheng (turbo code, 4, 16 and 64 tones):** 0.34 to 0.43 dB with 4 tones, 0.69 to 0.86 dB with 16, 0.75 to 1.04 dB with 64. The gain is bigger on Rayleigh fading than without fading. [S4, pages 1745 to 1746, Table I]
- **Gain, Ferrett and Valenti (LDPC code, DVB-S2 rate 1/2, Rayleigh fading):** **1 dB with 8 tones**, 0.9 dB with 4. This is the closest published case to JS8 (8 tones, LDPC code). [S43 (2017), section IV and Fig. 4] Their 2018 paper uses natural mapping (tone number = the bits, as in JS8) with iteration, but has no with-and-without comparison. [S43 (2018), section II-A]
- **Schedule:** redo the reading after every decoder round. Several decoder rounds per reading gave no gain [S4, page 1741]. After 4 rounds, the iterated version beat the non-iterated one after 30 [S4, Fig. 4]. Ferrett and Valenti also used one decoder round per reading [S43 (2017), section IV].
- **The reading must stay calibrated:** Guillén i Fàbregas and Grant's simpler reading that needs no signal level loses 0.4 to 0.6 dB without fading and 1.4 to 2.0 dB on Rayleigh fading [S44, Table I]. JS8Core's spread reading is already calibrated from the sync tones (section 5), so it is the right base.
- **Not found in any source:** a test with power leaking into neighbouring tones, as at 10 Hz spread. In the papers' signals, any wrong tone is as likely as any other, so mapping cannot matter there. At 10 Hz, with JS8's mapping, mistaking a tone for its neighbour can flip 1 to 3 bits. Feedback could help more there or less; only measurement will tell.
- **What this predicts for JS8:** about 1 dB on fading, from the closest published case. FT8 is ahead of us by 1 to 4 dB at 10 Hz (50% at -8.6 dB; ours between -4 and -8 dB).
- **How it fits JS8Core:** the spread reading (`build_spread` in `src\decoder\legacy_decoder.cpp`) already scores all 8 tones per symbol and sums over them. Iterating needs the decoder (`belief_propagation` in `src\decoder\ldpc.cpp`) to rebuild those bit readings each round from the tone scores and its own messages.

### Iterative demapping: built and measured (2026-11-20) [S49]

Test copy settable by `JS8_ID` (`scorecard\.patch_id.py`): 1 = pass 7's spread decode iterated (signals showing spread only); 2 = also an iterated try on every other candidate that failed pass 7; 3 = as 2, with pass 6's 2-tone decode removed; 4 = as 2, with pass 7's plain 3-tone decode removed. One reading per decoder round, as the sources do; up to 60 rounds, same early give-up as now.

Normal speed, Normal mode. Seven ordinary sets (messages / wrong-message chances), 10 Hz development sets (`itu_hm_s`, `itu_ld_s`) and crowded time (`crowd60`; the original took 0.257 s per file):

| Setting | Seven sets | 10 Hz development sets | Crowded time per file |
|---|---|---|---|
| Off (5ad9bbc) | 2,966 / 2,886 | 247 | 0.488 s |
| 1 | 2,966 / 2,886 | 279 | not run |
| 2 | 3,132 / 2,817 | 285 | 0.517 s (+6%) |
| 2, sync 10 or more | not run | not run | 0.515 s, 346 of 349 crowded messages |
| 2, sync 12 or more | not run | not run | 0.504 s, 341 of 349 |
| 2, 30 rounds | not run | not run | 0.510 s, 346 of 349 |
| **3** | **3,128 / 2,821** | 286 | **0.501 s (+2.2%)** |
| 4 | 3,123 / 2,844 | not run | 0.500 s, 343 of 349 |

- Wrong messages: 0 in every row. Noise files: 23 chances in every row.
- **Iterating gains on ordinary audio too, not only on spread signals** (setting 2: +166 messages). The papers predicted about 1 dB on fading with 8 tones [S43]; the gain here is largest on the fading sets (`ffade` 282 → 299, `ffade2` 570 → 601).
- **Wrong-message chances fall** (2,886 → 2,821): signals the risky last try used to catch now decode in the safer standard decode. Setting 2's decode succeeded on 741 candidates across sync counts 7 to 18, for 166 new messages.
- A sync minimum or a round cap saves little time and loses messages. The time is the extra decode run, not the reading math: computing each tone weight once per symbol (8 exp() calls, not 24; same result) changed 0.523 → 0.520 s.
- **Pass 6's 2-tone decode adds almost nothing once iterating is in** (setting 3 loses 4 of 3,132 messages), and dropping it pays for most of the time.
- **Built as setting 3** (`src\decoder\ldpc.cpp`, `belief_propagation` with `tone_scores`; `src\decoder\legacy_decoder.cpp`, passes 6 and 7). The 2-tone reading is now built only when pass 9 (Deep) needs it, so Normal does less work. Built version, same sets: identical numbers to setting 3 (3,128 / 2,821; Deep 3,241 / 4,365; 10 Hz 587 / 705).

Built version against the decoder before (5ad9bbc), messages / wrong / chances:

| Sets | Before | After |
|---|---|---|
| Seven Normal-speed sets, Normal | 2,966 / 0 / 2,886 | 3,128 / 0 / 2,821 |
| Seven Normal-speed sets, Deep | 3,108 / 1 / 4,443 | 3,241 / 1 / 4,365 |
| 10 Hz sets (development and fresh), Normal | 500 / 0 / 702 | 587 / 0 / 705 |
| Fresh 10 Hz sets only (`itu_hm_f`, `itu_ld_f`) | 253 | 301 (+19%) |
| Other ITU conditions, -15 to -22 dB (8 sets) | 3,315 / 0 / 2,477 | 3,423 / 0 / 2,443 |
| Fast, six sets | 18,489 / 4 / 12,646 | 19,576 / 4 / 12,187 |
| Fast, 10 Hz and 30 Hz sets | 353 / 0 / 347 | 465 / 0 / 279 |
| Turbo, six sets | 9,545 / 3 / 11,089 | 9,979 / 3 / 10,951 |
| Turbo, 10 Hz and 30 Hz sets | 567 / 0 / 334 | 585 / 0 / 318 |

- Fast and Turbo figures are from the test copy at setting 3; at Normal speed the built version matched setting 3 exactly.
- Other ITU conditions, per condition: mid-latitude quiet 726 → 748, low-latitude quiet 666 → 682, mid-latitude moderate 682 → 700, near vertical 638 → 665, low-latitude moderate 603 → 627. 10 Hz at -15 to -22 dB still about 0 (no decoder reaches those levels there).
- Fresh 10 Hz sets at -8 dB: high-latitude moderate 28 → 42 of 100, low-latitude disturbed 30 → 36. FT8's 50% point is -8.6 dB; ours is now about -4 to -5.3 dB at 10 Hz (straight line between the measured levels: high-latitude moderate 54% at -4 dB, 42% at -8 dB; low-latitude disturbed 50% at -4 dB), so the gap is about 3.3 to 4.6 dB. 30 Hz: still 0 at Normal and Fast; Turbo 26 → 29 of 400.
- Crowded time per file: Normal speed 0.500 → 0.500 s (1.89 times the original); Fast 0.360 → 0.367 s (1.56 times); Turbo 0.197 → 0.200 s (1.48 times). Limit 2 times.
- Project tests: 19 of 19 pass.
- Not tried: feeding the last try (passes 8 to 11) the readings the iterated decode ends with. Tried the next day, as below.
- Not open to us: Ferrett and Valenti also redesign the LDPC code for iterating, worth up to 1.1 dB [S43, 2018]. JS8's code is part of its on-air format.

### The last try with iterative demapping (2026-11-20) [S33] [S34] [S50]

**Research.** No source combines the last try (ordered statistics decoding) with iterative demapping (search, 2026-11-20). The earlier sources set the rules: order the search by a few short, damped decoder rounds, not by the decoder's final output. Fossorier found searching after the full decode gave "negligible improvement" [S33, Fig. 8]; Zhang et al. found 30 rounds worse than 3 [S34]. Score candidates against the received reading, so the discrepancy and runner-up limits keep their meaning [S33]. So the test changes only the ordering: pass 11's 3 ordering rounds also redo the tone reading.

**Test settings** (`JS8_LT`, `scorecard\.patch_lt.py`): 1 = pass 11's ordering rounds redo the tone reading; 2 = 1, with pass 11 open to every candidate (not only signals showing spread; the 9-sync-tone minimum kept); 3 = 2 with the ordering as now.

Normal speed, 10 Hz sets (`itu_hm_s`, `itu_ld_s`, `itu_hm_f`, `itu_ld_f`, 1,600 signals) and noise (`noise4`), messages / wrong-message chances / noise chances / wrong:

| Setting | Normal mode | Deep mode |
|---|---|---|
| 0 (now) | 587 / 705 / 23 / 0 | 587 / 1,133 / 43 / 0 |
| 1 | 596 / 770 / 22 / 0 | 596 / 1,197 / 42 / 0 |
| 2 | 599 / 904 / 46 / 1 | not run |
| 3 | 589 / 827 / 44 / 0 | not run |

- **Opening pass 11 to every candidate (settings 2 and 3) is rejected:** chances on noise doubled (23 → 44 or 46) and a wrong message got through, for 2 to 12 more messages.
- **Setting 1** gains on both the development sets (286 → 290) and the fresh sets (301 → 306), at +9% chances in Normal and +5.6% in Deep on these sets. On the seven ordinary Normal-speed sets in Deep: messages unchanged (3,241), chances 4,365 → 4,369.
- Fast, Deep (10 Hz, 30 Hz and `bfade` sets): 1,821 → 1,823 messages, chances 1,388 → 1,408, wrong 2 → 2. Turbo, Deep (same kind of sets): 1,749 → 1,749, chances 1,596 → 1,607. At Turbo (tones 20 Hz apart) the reading is rarely wrong, so it gains nothing.
- **Built, Deep only** (it raises wrong-message chances, so by Rob's rule it goes behind Deep), and only where tones are 10 Hz apart or closer (`kSpreadDemapMinSymbolSamples`, `src\decoder\legacy_decoder.cpp`; `refine_reliabilities` with `tone_scores`, `src\decoder\ldpc.cpp`). Slow speed (closer tones) is included; measured in "Slow speed, measured" below.
- Built version, same checks: identical numbers to the test (Normal 587 / 705; Deep 10 Hz 596 / 1,197; Deep ordinary 3,241 / 4,369; Normal ordinary 3,128 / 2,821; Fast Deep 1,823 / 1,408; Turbo Deep 1,749 / 1,596). Deep crowded time 0.846 → 0.856 s per file (+1.2%). Project tests: 19 of 19 pass.
- A small gain: 9 of 1,600 10 Hz signals in Deep. The 10 Hz gap to FT8 stays about 3.3 to 4.6 dB.

### The FT8 benchmark re-read, and a wide spread reading (2026-11-20) [S1] [S42] [S51]

**The benchmark, re-read from the paper's text.** FT8's -8.6 dB on high-latitude moderate (10 Hz, 3 ms) is **without** callsign help ("no AP"). It uses block detection with the standard decode and the last try (BP+OSD), and "threshold" means 50% decode probability, signal in 2500 Hz [S1, Tables 5 and 6, pages 11 and 14]. With the standard decode alone, FT8 never reaches 50% at 10 Hz [S1, Table 5]. Block detection gives little on this channel, because coherence time is close to the block length [S1, page 12]. **The paper gives no 30 Hz result**, so there is no FT8 benchmark there.

**Why 30 Hz is different.** At 30 Hz spread (σ = 15 Hz) and 6.25 Hz tone spacing, a tone's power falls to 0.92, 0.71, 0.46 and 0.25 of the centre at 1, 2, 3 and 4 tones away (exp(−d² ÷ (2σ²)), d in Hz). The spread reading looked only 1 tone away. The Q65 fast-fading method weights every bin the spread covers [S42]. But the decoder had no audio beyond 1 tone outside tones 0 to 7: `extract_channel` cuts each signal out from 1.5 tones below to 1.5 tones above, tapered at the edges.

**Test** (`scorecard\.patch_wide.py`): cut the signal out again 4 tones wider each side, with the same time and frequency fine-tuning. Score each tone from bins up to K tones away, weighted t ÷ (1 + t) ÷ noise, with t measured on the 21 sync tones and the noise taken from bins at least K + 2 tones away. This replaces the spread reading in pass 7 (iterative decode) and pass 11.

- **The old neighbour-share measure cannot spot 30 Hz signals:** 69% of 30 Hz readings showed under 0.1, because spread power inflates its noise estimate. So the gate uses the wide cut-out's own share, with the clean noise estimate.
- **30 Hz: still 0 of 400**, with K = 2, 3 or 4 and the wide reading always on. Not explained; the next item.
- **10 Hz: large gains.** Always on, high-latitude moderate (`itu_hm_s`) 134 → 194 with K = 2 (189 with K = 4). K = 1 on the wide cut-out gives 124, below today's 134, so **the gain comes from weighting bins 2 tones away**, not from the cleaner cut-out (my first guess, wrong). Why bins that far matter at 10 Hz is not proven.
- Always on loses on ordinary signals (seven Normal-speed sets 3,128 → 3,067 with K = 2), so it needs a gate. Wide share per reading: 10 Hz sets 27% to 28% under 0.1; fading set `ffade` 79%; crowded set 91%; noise 76%.

Gate on the wide share, K = 2 (messages / wrong-message chances):

| Gate | Seven sets | 10 Hz sets (four) | Noise chances |
|---|---|---|---|
| Off (6cadbfb) | 3,128 / 2,821 | 587 / 705 | 23 |
| 0.1 | 3,121 / 2,814 | 779 / 621 | 23 |
| **0.2** | **3,128 / 2,819** | **778 / 621** | 24 |
| 0.3 | 3,128 / 2,822 | 762 / 636 | 23 |

- Wrong messages: 0 in every row.
- **At Fast speed (tones 10 Hz apart) it loses:** 10 Hz and 30 Hz sets 465 → 401, ordinary sets 19,576 → 19,575. So it is built for tones 6.25 Hz apart or closer only (Normal and Slow; Slow measured below). Turbo's FFT has no room for the wider cut-out.
- **One wrong message appeared** on the -15 to -22 dB ITU sets (`itu_ld\S-15_8.wav`), from pass 11 (10 sync tones, discrepancy 3.7% of the evidence). It is the known 1 in 4,096 chance per last-try result: those sets had about 2,440 chances (0.6 wrong messages expected), and the wide reading lowered them (2,443 → 2,438).

**Built** (`extract_wide_energy`, `kWideMinSymbolSamples`, `kWideExtraTones`, `kWideReach`, `kWideMinShare` in `src\decoder\legacy_decoder.cpp`), gate 0.2, K = 2. Against 6cadbfb, messages / wrong / chances:

| Sets | Before | After |
|---|---|---|
| Seven Normal-speed sets, Normal | 3,128 / 0 / 2,821 | 3,128 / 0 / 2,819 |
| Seven Normal-speed sets, Deep | 3,241 / 1 / 4,369 | 3,241 / 1 / 4,368 |
| 10 Hz sets (four), Normal | 587 / 0 / 705 | **787 / 0 / 621** |
| 10 Hz sets (six, with the fresh `itu_hm_g`, `itu_ld_g`), Deep | 866 / 1 / 1,769 | **1,153 / 1 / 1,509** |
| Fresh 10 Hz sets only (`itu_hm_g`, `itu_ld_g`, seeds 85, 86, made after the gate was picked), Normal | 260 | **358 (+38%)** |
| Other ITU conditions, -15 to -22 dB (8 sets) | 3,423 / 0 / 2,443 | 3,427 / 1 / 2,438 |
| Fast, 10 Hz and 30 Hz sets | 465 / 0 / 279 | 465 / 0 / 279 (unchanged, as designed) |

- Fresh sets per level, high-latitude moderate: 0 dB 49 → 57, -4 dB 40 → 53, **-8 dB 39 → 50**, -12 dB 11 → 25 of 100. **FT8's 50% point is -8.6 dB; ours is now about -8 dB on this set.** Low-latitude disturbed: 50 → 58, 39 → 53, 24 → 38, 8 → 24.
- Time, crowded set: Normal 0.510 → 0.513 s per file (+0.6%, 1.91 times the original); Deep 0.840 → 0.845 s (+0.6%).
- Project tests: 19 of 19 pass.
- **Why 30 Hz still decodes nothing (stage check, 2026-11-20)** [S41]: high-latitude disturbed (30 Hz, 7 ms), 0 dB, 100 signals, decoder 07bdf6f. **The signals are mostly not found.** For 48 of 100 the nearest candidate is more than 12 Hz away; 17 are 6 to 12 Hz away, 17 are 3 to 6 Hz away, 18 within 3 Hz. Of the 18, 12 have 6 or fewer of the 21 sync tones read right and are dropped before any decode pass (`if (sync_matches <= 6)` in `attempt_decode`). At 10 Hz the stage check found 20 of 24 signals; at 30 Hz the candidate search, which scores the sync pattern in single bins, is the first loss. A fix belongs in the candidate search, which every signal goes through.
- **Researched 2026-11-20: no published method found** for finding signals whose spread is several tones wide. The Q65 decoder's candidate search (Rust port of WSJT-X's) scores single bins, with no spread handling; its fast-fading method acts only after a signal is found [S52]. Two literature searches found nothing on combining bins for sync under heavy spread. **The sources handle heavy spread with wider tone spacing at the transmitter:** FT4 beats FT8 on fast fading for that reason [S1, page 14], and Q65 has wide-spacing submodes for severe spread [S53]. In JS8 that is Turbo (20 Hz spacing), which decodes 26 to 29 of 400 at 30 Hz (section 5). A receiver-side search fix at Normal speed would be our own design, with no source behind it.
- **The built version first differed from the test** (10 Hz: 787 against 778). Cause, found and checked: the built code adds the two neighbour bins in double precision, the test copy in single precision. With the test copy changed to double, it gives exactly 787 / 621. So rounding alone moves about 9 of 1,600 borderline 10 Hz signals; differences that small on these sets are noise.

### Slow speed, measured (2026-11-19) [S54]

Today's three changes (4a8ec2a iterative demapping, 6cadbfb last try with demapping, 07bdf6f wide reading) all run at Slow (tones 3.125 Hz apart) and had not been measured there. Before = 5ad9bbc, after = 847f8aa. New Slow sets, made with the generator's new `speed=slow` option:

| Set | Fading | Signals | Levels |
|---|---|---|---|
| `eflat` | none | 200 | -18 to -25 dB, 25 per level |
| `efade` | 1 Hz, 2 ms (mid-latitude disturbed) | 200 | -18 to -25 dB |
| `emm` | 0.5 Hz, 1 ms (mid-latitude moderate) | 200 | -18 to -25 dB |
| `ehm` | 10 Hz, 3 ms (high-latitude moderate) | 100 | 0, -4, -8, -12 dB |
| `ecrowd` | none, 60 signals per file | 1,800 (30 files) | -21 to -23 dB |
| `enoise` | noise only | 100 files | — |

Messages / wrong-message chances, before → after:

| Set | Normal | Deep |
|---|---|---|
| `eflat` | 536 / 164 → 548 / 162 | 544 / 268 → 553 / 267 |
| `efade` | 230 / 261 → 244 / 258 | 235 / 412 → 248 / 409 |
| `emm` | 311 / 229 → 329 / 216 | 319 / 398 → 333 / 386 |
| `ehm` | 0 / 39 → 0 / 31 | 0 / 63 → 0 / 63 |
| `ecrowd` | 1,139 / 388 → 1,173 / 372 | 1,154 / 578 → 1,184 / 571 |
| `enoise` (chances only) | 14 → 11 | 21 → 18 |
| **All** | **2,216 / 1,081 → 2,294 / 1,039** | **2,252 / 1,719 → 2,318 / 1,696** |

- **No losses; gains on every set that decodes:** +78 messages in Normal (+3.5%), +66 in Deep (+2.9%). Wrong messages: 0 in every set, both builds.
- Wrong-message chances fall in both modes (Normal 1,081 → 1,039, Deep 1,719 → 1,696), and on noise (14 → 11, 21 → 18).
- Time per file, before → after: crowded set Normal 1.012 → 1.037 s (+2.5%), Deep 1.356 → 1.320 s (−2.7%); fading set Normal 0.146 → 0.149 s, Deep 0.190 → 0.187 s. Slow has a 30 s cycle, so this is far inside its time.
- **10 Hz at Slow decodes nothing in either build** (`ehm`, 0 of 100 even at 0 dB). 10 Hz spread is 3.2 tone spacings at Slow (3.125 Hz apart), against 1.6 for 10 Hz at Normal speed (which now decodes) and 4.8 for 30 Hz at Normal speed (which does not). Cause found the same day, below.
- Short-test caution: 25 files per level.

**Why 10 Hz decodes nothing at Slow (stage check, 2026-11-19)** [S55]. `ehm`, 0 dB, 100 signals, decoder 847f8aa:

- **Unlike 30 Hz at Normal speed, the signals are found:** 95 of 100 have a candidate within 3 Hz (66 within 1.5 Hz).
- The time and frequency fit is worse than without fading. Frequency within 0.5 Hz: 20 of 95 (no-fading Slow set at -18 dB: 100 of 100). Time more than 0.5 s off: 20 of 95 (no fading: 0). Sync tones read right: 3 to 11 of 21, median 7.
- **The fit is not the cause, and neither is the gate.** Test copy given each signal's true frequency and time, with the 6-sync-tone drop (`if (sync_matches <= 6)` in `attempt_decode`) switched off: still 0 of 100, Normal and Deep. At the true frequency and time, the plain reading gets 5 to 9 of 21 sync tones right.
- **The cause is the wide reading's reach** (`kWideReach = 2`, `src\decoder\legacy_decoder.cpp`): it scores each tone from bins up to 2 tones away. At Slow, 2 tones is 6.25 Hz; 10 Hz spread reaches further.

Reach test, `ehm` 0 dB, 100 signals:

| Reach (tones) | As found | True frequency and time, no 6-sync-tone drop |
|---|---|---|
| 2 (now) | 0 | 0 |
| 3 | 2 | 10 |
| 4 | 10 | 31 |

All six Slow sets, messages / wrong-message chances (extra tones each side = reach + 2 for reach 4 to 6, so the noise bins stay at least reach + 2 away):

| Reach | Normal: all sets | Normal: `ehm` | Deep: all sets | Deep: `ehm` | Noise chances, Normal / Deep |
|---|---|---|---|---|---|
| 2 (now) | 2,294 / 1,039 | 0 / 31 | 2,318 / 1,696 | 0 / 63 | 11 / 18 |
| **4** | **2,322 / 1,072** | **28 / 60** | **2,348 / 1,732** | **30 / 97** | 11 / 18 |
| 5 | 2,322 / 1,071 | 28 / 63 | 2,346 / 1,732 | 28 / 94 | 13 / 19 |
| 6 | 2,325 / 1,064 | 31 / 58 | 2,349 / 1,736 | 31 / 103 | 12 / 19 |

- Wrong messages: 0 in every row. The five other sets have the same messages at every reach. Their chances move by 2 to 11 either way.
- **Reach 4 at Slow looks the same distance in Hz as reach 2 at Normal speed: 12.5 Hz each side.** Reach 5 and 6 gain no more.
- **Fresh sets, made after reach 4 was picked** (`/tmp` in the test container only, seeds 121 and 122, Slow, 25 files per level, 0 to -12 dB). Reach 2 → 4, Normal: high-latitude moderate (10 Hz, 3 ms) 0 → 29 of 400, low-latitude disturbed (10 Hz, 6 ms) 0 → 22 of 400; Deep 0 → 30 and 0 → 22. 0 wrong messages. Noise chances unchanged (11 Normal, 18 Deep). Per level, high-latitude moderate: 0 dB 11, -4 dB 11, -8 dB 6, -12 dB 1 of 100. Low-latitude disturbed: 9, 5, 7, 1.
- Time, crowded Slow set: 1.025 → 1.021 s per file.
- **What is still lost:** with the true frequency and time **and the 6-sync-tone drop switched off**, reach 4 decodes 31 of 100 at 0 dB, against 10 as found. ~~So the time and frequency fit costs about two thirds of what is left.~~ Corrected 2026-11-20: that test removed the fit and the drop together. Split apart, neither alone helps; see "Fit smoothing and weak-sync rescue" below.
- ~~Not built: reach is a fixed constant now (`kWideReach`), shared by Normal and Slow.~~ At Normal speed, reach 4 was measured worse than reach 2 (189 against 194 on `itu_hm_s`, above).
- **Built 2026-11-20, Slow only, Normal and Deep** (`kWideReach<Mode>`, `kWideExtraTones<Mode>`, `kWideLongSymbolSamples` in `src\decoder\legacy_decoder.cpp`): reach 4 and 6 extra tones for 3,840-sample tones (Slow), reach 2 and 4 extra tones otherwise (Normal, as before). Built version, checked against the test copy and the decoder before:

| Sets | Expected | Built |
|---|---|---|
| Six Slow sets, Normal | 2,322 / 1,072 (reach-4 test) | 2,322 / 0 / 1,072 |
| Six Slow sets, Deep | 2,348 / 1,732 (reach-4 test) | 2,348 / 0 / 1,732 |
| Seven Normal-speed sets, Normal | 3,128 / 2,819 (847f8aa) | 3,128 / 0 / 2,819 |
| Seven Normal-speed sets, Deep | 3,241 / 4,368 (847f8aa) | 3,241 / 1 / 4,368 (the same wrong message as before) |
| Four Normal-speed 10 Hz sets, Normal | 787 / 621 (847f8aa) | 787 / 0 / 621 |

  Messages / wrong / chances. Identical everywhere, so Normal speed is unchanged and Slow matches the test. Crowded Slow time as in the test (1.025 → 1.021 s per file). Project tests: 19 of 19 pass.

**Research on the reach, 2026-11-20** [S42] [S56]. How the Q65 fast-fading method sets how many bins it weights around each tone:

- **The width comes from spread × symbol time, not from a fixed number of tones.** WSJT-X `q65.c` takes `B90Ts` ("spread bandwidth (90% fractional energy)" times a symbol period). It divides by the QRA64 symbol time (`B90 = B90Ts/TS_QRA64`, 0.576 s), takes a table index `hidx = (int)(logf(B90)/logf(1.09f) - 0.499f)` (64 windows, each 1.09 times wider) and weights `hlen - 1` bins each side. The tables were made for 0.576 s symbols and "continue to be valid if the B90Ts parameter is properly scaled to the QRA64 symbol interval". The tap weights are a fixed Gaussian or Lorentzian shape; ours are measured on the sync tones.
- **What that predicts for JS8, my arithmetic:** taking the scaling to keep spread × symbol time the same, with a Gaussian spectrum (90% energy width = 3.29 σ = 16.4 Hz for our 10 Hz, 2σ, spread), it gives B90 × Ts = 2.63 at Normal (0.16 s symbols) and 5.26 at Slow (0.32 s). Table index 17 → 2 bins each side at Normal (the same as our reach 2), index 25 → 3 bins at Slow. So the source supports a reach that grows with symbol time. It puts Slow at 3; the measured best is 4 (2 of 100 at reach 3 against 10 at reach 4, as found). The difference may come from the weights (fixed tapered shape there, measured here). That is not checked.
- ~~Not found: how WSJT-X picks `B90Ts`.~~ Found the same day, below.

**How WSJT-X's Q65 decoder handles spread, timing and frequency, read in its code (2026-11-20)** [S57]:

- **Spread: it tries several widths in turn and keeps the first decode that passes the CRC.** `lib/qra/q65/q65.f90`: `b90=1.72**ibw`, `b90ts=b90/baud`, then a decode at each `ibw` from `ibwa` to `ibwb`. `b90ts = b90/baud` is B90 times the symbol time of the current speed, which confirms the "keep spread × symbol time the same" reading above. Range, from `lib/q65_decode.f90`: Q65-60A `ibwa=1`, `ibwb=min(15,ibwa+6)` (B90 = 1.7 to 51 Hz); Deep widens it by 2 at each end (`ibwa=max(1,ibwa-2)`, `ibwb=min(15,ibwb+2)`).
- **Fit: it retries small shifts around the sync result, each with a full decode.** `lib/qra/q65/q65_loops.f90`: frequency shifts in half-tone steps (`a(1)=-(f0+0.5*baud*ndf)`), time shifts in 1/16-symbol steps (`jpk=jpk0 + nsps2*ndt/16`), and spread steps, with ndf² + ndt² + (spread step)² at most 4 or 5 (`maxdist`). Normal depth: shifts −1 to +1 each way; Deep: −2 to +2. It stops at the first decode that passes the CRC.
- **Sync under spread: it smooths the spectrum across frequency before sync, by a fixed amount per submode.** `q65_symspec`: `nsmo=int(0.5*mode_q65*mode_q65)` passes of a 1-2-1 filter (`smo121`: 0.5 × centre + 0.25 × each neighbour). That is 0 passes for submode A, 2 for B, 8 for C, 32 for D, 128 for E: the wider the tone spacing, the more smoothing. It does not depend on the measured spread. The code's own comment: "For large Doppler spreads, should we smooth the spectra here?"
- **A structural difference from JS8:** Q65's sync symbols all use the same tone, so spread smears them in frequency but never onto another sync tone. JS8's Costas sync uses all 8 tones, so under spread a sync symbol's power lands on neighbouring tones, as measured above (5 to 9 of 21 sync tones read right even at the true frequency and time).
- The Q65 guide says it decodes signals with spread "up to ten times the tone spacing" [S58, search summary only].
- **Theory, not read in full:** the classic result for Doppler-spread channels is a receiver that filters, squares and integrates over the spread. With orthogonal FSK, the optimum receiver gains "implicit diversity" when the signal is spread [S59; abstracts and search summaries only]. This fits a reach that grows with spread × symbol time.
- **No published method found for a sync search that adapts to the spread.** Two literature searches found joint timing and frequency estimators for unfaded or slowly fading FSK, and nothing for heavy spread [S59].

What this means for the two open items, as options, none built:

1. **Reach at Slow:** sourced as a width set by spread × symbol time. WSJT-X tries several widths instead of measuring one. Our measured weights and fixed reach 4 is our own variant of the same idea.
2. **Fit loss at Slow 10 Hz** (31 of 100 with the true values, 10 as found). There are two sourced approaches:
   - WSJT-X's retry of half-tone and 1/16-symbol shifts, each with a full decode.
   - Smoothing across frequency before sync. For JS8, that would mean scoring the sync tones with the wide reading's weights, not single bins.

   Each retry is another decode, so another chance for a wrong message. That is not measured.

### Fit smoothing and weak-sync rescue, tested (2026-11-20) [S57] [S60]

Reach 4 was built for Slow (3fbf2c3, above). This tests the second sourced idea, smoothing before sync, on the fit.

**Where the remaining Slow 10 Hz loss is.** Test copy at reach 4, `ehm` 0 dB, 100 signals:

| Fit | 6-sync-tone drop | Decoded |
|---|---|---|
| As found | on (now) | 10 |
| True frequency | on | 11 |
| True frequency and time | on | 10 |
| As found | off | 10 |
| True frequency, time as found | off | 24 |
| True frequency and time | off | 31 |

- **Two losses that hide each other.** The drop (`if (sync_matches <= 6)` in `attempt_decode`) counts sync tones in single bins, which spread defeats; it drops signals whose fit is right. And the frequency fit is off on the signals that pass. Fixing one alone gains nothing. Frequency is most of the fit loss (24 of 31).

**Test copy** (`patch_fsmo.py`, `patch_fgate.py`, `patch_wsync.py`; Claude's scratchpad, not in `scorecard\`):

- **Fit smoothing** (`JS8_FSMO` = passes, `JS8_FGATE` = gate). WSJT-X's 1-2-1 filter applied across frequency to the fit's sync score. In JS8 terms, the score at each trial is a weighted sum of `alignment_score` with the whole sync pattern shifted by −n to +n tones, weights from n passes of 1-2-1.
- **Gate.** The plain fit runs first. The smoothed fit is redone only when the spread share at the fitted point, the score 1 tone either side over the score at it, is at least the gate.
- **Weak-sync rescue** (`JS8_WSYNC`). A candidate with 6 or fewer single-bin sync tones is kept if the spread reading reads at least this many of the 21 sync tones right.

Slow, all six sets plus the fresh `/tmp/ehm2`, `/tmp/eld2` (seeds 121, 122), Normal mode, messages / chances:

| Setting (passes / gate / rescue) | All | `ehm` | Fresh 10 Hz | Crowded | Noise chances |
|---|---|---|---|---|---|
| Off | 2,373 / 1,189 | 28 | 51 | 1,173 | 11 |
| Smoothing only, 1 / always / off | 2,278 (six sets) | 37 | not run | 1,138 | 8 |
| Smoothing only, 1 / 0.3 / off | 2,330 (six sets) | 37 | 54 | 1,170 | 10 |
| Rescue only, off / off / 7 | not run | 31 | not run | not run | 12 |
| 1 / 0.3 / 7 | 2,429 / 1,277 | 50 | 86 | 1,170 | 10 |
| **2 / 0.3 / 7** | **2,446 / 1,255** | **58** | **97** | 1,168 | 10 |
| 3 / 0.3 / 7 | 2,445 / 1,262 | 58 | 99 | 1,166 | 12 |
| **2 / 0.5 / 7** | **2,435 / 1,304** | 51 | 90 | 1,173 | 11 |
| 1 / 0.3 / 9 | identical to 1 / 0.3 / 7 | | | | |

- Wrong messages: 0 in every row.
- **Each part alone gains little; together they nearly double Slow 10 Hz.**
- **Brand-new sets** (seeds 131, 132, made after picking 2 / 0.3 / 7): 49 → 74 of 800 (+51%), 0 wrong. Chances on those sets 108 → 171. Noise chances 11 → 10.
- Crowded Slow time: 1.044 → 1.073 s per file (+2.8%) at 2 / 0.3 / 7.

**Normal speed** (the test copy applies at every speed):

| Setting | Seven ordinary sets | Six 10 Hz sets | Noise chances |
|---|---|---|---|
| Off | 3,128 / 2,819 | 1,145 / 961 | 24 |
| 2 / 0.3 / 7 | **3,117** / 2,770 | **1,392** / 862 | 19 |
| 2 / 0.5 / 7 | 3,128 / 2,837 | 1,274 / 967 | 22 |
| 1 / 0.3 / 7 | 3,121 / 2,786 | not run | 22 |
| Rescue only, off / off / 7 | 3,128 / 2,820 | not run | 24 |

- **Gate 0.3 loses 11 ordinary messages at Normal** (0.35%), from the smoothing, not the rescue. Gate 0.5 loses none.
- Fresh high-latitude moderate (`itu_hm_g`) per level, off → gate 0.5 → gate 0.3: 0 dB 57 → 63 → 66, -4 dB 53 → 60 → 66, **-8 dB 50 → 53 → 62**, -12 dB 25 → 25 → 24 of 100. FT8's 50% point is -8.6 dB.
- Crowded Normal time (`crowd60`): 0.479 → 0.486 s (+1.5%) at gate 0.5, 0.488 s (+1.9%) at gate 0.3.
- **Fast and Turbo** (flat, fading, crowded, 10 Hz, 30 Hz, noise), 2 / 0.5 / 7: +2 messages each, same wrong messages as before (3 and 1, the known ones), chances unchanged. No gain there.
- Not built. The choice is between gate 0.5 (no losses anywhere: Normal 10 Hz +11%, Slow +62) and gate 0.3 (Normal 10 Hz +22%, Slow +73, but 11 ordinary messages lost at Normal and 5 of 1,800 crowded at Slow), or 0.3 at Slow and 0.5 at Normal.
- **What the research says about the gate:** nothing directly. No source gates smoothing on measured spread. WSJT-X smooths by a fixed amount per submode, and when unsure it retries with a full decode, keeping the first CRC-valid result [S57]. That points to a third design, tested below.

### Retry design against the gates, tested (2026-11-20) [S57] [S61]

**Retry design** (`patch_fretry.py`, `JS8_FRETRY`): the plain fit and decode run first, as now. Only if that candidate does not decode is it run once more with the smoothed fit (2 passes), as WSJT-X's loops do. "Retry every failure" retries any failed candidate; "retry at 0.3" only those with a spread share of 0.3 or more. Weak-sync rescue 7 in every setting except Off. All Normal mode.

Slow, six sets plus four fresh 10 Hz sets (seeds 121, 122, 131, 132; 131 and 132 brand-new for the gate test), messages / chances:

| Setting | All | Brand-new 10 Hz (131, 132) | Crowded | Noise chances |
|---|---|---|---|---|
| Off | 2,422 / 1,297 | 49 | 1,173 | 11 |
| Gate 0.5 | 2,503 / 1,462 | 68 | 1,173 | 11 |
| Gate 0.3 | 2,520 / 1,426 | 74 | 1,168 | 10 |
| Retry every failure | **2,581 / 2,823** | **89** | 1,188 | **21** |
| Retry at 0.3 | 2,563 / 2,059 | 89 | 1,175 | 18 |

Normal speed, seven ordinary sets and six 10 Hz sets, messages / chances:

| Setting | Ordinary | 10 Hz | Noise chances | Crowded time, times the original |
|---|---|---|---|---|
| Off | 3,128 / 2,819 | 1,145 / 961 | 24 | 1.90 |
| Gate 0.5 | 3,128 / 2,837 | 1,274 / 967 | 22 | 1.92 |
| Gate 0.3 | 3,117 / 2,770 | 1,392 / 862 | 19 | not run (1.91 to 1.94 in the earlier run) |
| Retry every failure | **3,305 / 5,460** | 1,469 / 1,787 | **45** | **about 2.9** |
| Retry at 0.3 | 3,134 / 3,034 | 1,451 / 1,591 | 35 | **2.02** |

- Wrong messages: 0 in every row.
- **Both retries lose nothing anywhere, and they gain the most.** Retry every failure also lifts ordinary Normal-speed sets by 5.7% (3,128 → 3,305), past today's Deep (3,241 on the same sets): a second fit gives every failed candidate another chance, not only spread ones.
- **The cost is wrong-message chances, roughly double.** Retry every failure: Normal ordinary 2,819 → 5,460, noise 24 → 45. Retry at 0.3: noise 24 → 35. By Rob's rule this goes behind Deep.
- **Time:** retry every failure takes the crowded Normal set to about 2.9 times the original (0.488 → 0.731 s per file, against the original's 0.250 s). Retry at 0.3 takes it to 2.02 times. Both are over Normal's 2-times limit. At Slow: +25% (1.027 → 1.280 s) and +9% (1.118 s), far inside Slow's 30 s cycle. Gate 0.5: 1.92 times at Normal, +3% at Slow.
- **What fits the rules (2-times limit at Normal; more chances only behind Deep):**
  - Normal mode: only gate 0.5. It loses nothing and stays inside the time limit.
  - Deep: a retry design. ~~Not measured in Deep yet.~~ Measured below.

**In Deep** (same test copy, same sets), messages / chances; crowded time per file:

| Setting | Normal-speed ordinary | Normal-speed 10 Hz | Slow, all ten sets | Noise chances (Normal speed) | Crowded time, Normal speed | Crowded time, Slow |
|---|---|---|---|---|---|---|
| Off | 3,241 / 4,368 | 1,153 / 1,509 | 2,450 / 2,130 | 43 | 0.815 s | 1.351 s |
| Gate 0.5 | 3,241 / 4,397 | 1,281 / 1,497 | 2,533 / 2,328 | 43 | 0.822 s (+1%) | 1.377 s |
| **Retry every failure** | **3,432 / 8,489** | **1,477 / 2,766** | **2,613 / 4,469** | **79** | **1.296 s (+59%)** | 1.844 s (+36%) |
| Retry at 0.3 | 3,247 / 4,835 | 1,457 / 2,438 | 2,593 / 3,325 | 66 | 0.881 s (+8%) | 1.543 s (+14%) |

- Wrong messages: 0 new; the 1 in each Normal-speed row is the known one from before (the same in Off).
- Original decoder in the same run: 0.260 s per crowded Normal-speed file. So Deep is 3.1 times the original now, 5.0 times with retry every failure. Deep has no written time limit.
- **Retry every failure in Deep:** +191 ordinary messages (+5.9%), 10 Hz +28%, Slow +163, nothing lost; 1.9 times the wrong-message chances (expected wrong on these sets 1.07 → 2.07).
- **Decided by Rob 2026-11-20:** Normal mode gets gate 0.5 (with the weak-sync rescue); Deep gets retry every failure (with the rescue), as tested: the plain fit first, the smoothed fit only for a candidate that fails, with no inline smoothing. Normal and Slow speeds only; Fast and Turbo unchanged (no gain measured there).

**Built 2026-11-20** (`kFitSmoothReach`, `kFitSmoothWeights`, `kFitSmoothShare`, `kWeakSyncMinSpread`, `smooth_fit_` in `src\decoder\legacy_decoder.cpp`: the fit in `attempt_decode`, the weak-sync check before the decode passes, Deep's second attempt in the candidate loop). Built version against the test numbers, messages / wrong / chances:

| Sets | Test | Built |
|---|---|---|
| Slow, ten sets, Normal | 2,503 / 0 / 1,462 (gate 0.5) | 2,503 / 0 / 1,462 |
| Normal-speed ordinary, Normal | 3,128 / 0 / 2,837 (gate 0.5) | 3,128 / 0 / 2,837 |
| Normal-speed 10 Hz, Normal | 1,274 / 0 / 967 (gate 0.5) | 1,274 / 0 / 967 |
| Slow, ten sets, Deep | 2,613 / 0 / 4,469 (retry every failure) | 2,613 / 0 / 4,469 |
| Normal-speed ordinary, Deep | 3,432 / 1 / 8,489 (retry every failure) | 3,432 / 1 / 8,489 |
| Normal-speed 10 Hz, Deep | 1,477 / 1 / 2,766 (retry every failure) | 1,477 / 1 / 2,766 |
| Fast, Deep (fading, crowded, 10 Hz, noise) | 2,513 / 3 / 2,333 (decoder before) | 2,513 / 3 / 2,333 |
| Turbo, Deep (same kinds of sets) | 1,904 / 1 / 2,203 (decoder before) | 1,904 / 1 / 2,203 |

- Identical everywhere. The wrong messages are the known ones, the same in the decoder before.
- Crowded time per file, decoder before → built (original 0.249 s): Normal speed, Normal mode 0.471 → 0.472 s (1.90 times the original); Deep 0.794 → 1.259 s (+59%, 5.06 times). Slow, Normal mode 1.019 → 1.034 s; Deep 1.304 → 1.784 s (+37%).
- Project tests: 19 of 19 pass.
- Not measured: Deep's time on a phone (phone testing is off until Rob says).
- A side note from the check: a counting copy made with `git archive` from Git Bash did not count wrong-message chances. The copy made from the file itself did. Messages matched either way.

### Fast and Turbo speeds, measured (2026-11-19) [S31]

**Setup.**
- `scorecard\synth_gen.cpp` takes `speed=fast` (1,200 samples per tone, 10 s cycle, start 0.2 s, Modified sync pattern) or `speed=turbo` (600 samples, 6 s, 0.1 s, Modified). Values from `include\js8core\protocol\constants.hpp` and `src\decoder\decoder_tables.hpp`.
- `tools\wav_decode_test.cpp` takes modes `B` (Fast) and `C` (Turbo).
- Checked at -10 dB: 12 of 12 decode at each speed; Turbo audio read as Fast gives 0.
- Decoders: original JS8Core (commit cba17f3, only the test program given modes B and C; `scorecard\bin\dec-orig`), ours at 7231c03 in Normal (`dec-bc`) and with `--deep`.
- Sets, each at the levels where the decoders differ (found by a 32-signal sweep): fade-free `bflat` / `cflat`, fading (mid-latitude disturbed, `fade=1,2`) `bfade` / `cfade`, noise `bnoise` / `cnoise` (400 files), crowded `bcrowd` (37 signals per file) / `ccrowd` (19 signals per file). The crowded counts give the same overlap as the 60-signal Normal set: Fast signals are 80 Hz wide, Turbo 160 Hz.

**Messages decoded** (total over the levels shown; wrong messages in brackets):

| Set | Levels (dB) | Signals | Original | Ours, Normal | Ours, Deep |
|---|---|---|---|---|---|
| Fast fade-free | -15 to -18 | 1,600 | 880 | 1,055 | 1,058 |
| Fast fading | -12 to -17 | 2,400 | 945 | 1,289 (1 wrong) | 1,313 (1 wrong) |
| Fast crowded | -15 to -18 | 2,960 | 506 | 839 (3 wrong) | 875 (3 wrong) |
| Turbo fade-free | -12 to -15 | 1,600 | 747 | 948 | 958 |
| Turbo fading | -9 to -14 | 2,400 | 809 | 1,115 | 1,133 |
| Turbo crowded | -12 to -15 | 1,520 | 187 | 413 (1 wrong) | 433 (1 wrong) |
| Noise, both speeds | — | 800 files | 0 wrong | 0 wrong | 0 wrong |

**Level where half the signals decode** (straight line between the two levels either side):

| Set | Original | Ours, Normal | Ours, Deep | Gain, Normal |
|---|---|---|---|---|
| Fast fade-free | -16.9 | -17.3 | -17.3 | 0.5 dB |
| Fast fading | -13.7 | -15.0 | -15.1 | 1.3 dB |
| Turbo fade-free | -13.5 | -14.0 | -14.0 | 0.5 dB |
| Turbo fading | -10.1 | -11.4 | -11.5 | 1.3 dB |

For comparison, Normal speed (section 2): ours half at -20.2 fade-free.

**Time per file** (seconds; original / ours Normal / ours Deep): Fast fade-free 0.078 / 0.096 / 0.118; Fast fading 0.075 / 0.093 / 0.118; Turbo fade-free 0.057 / 0.070 / 0.087; Turbo fading 0.055 / 0.070 / 0.092; Fast crowded 0.205 / 0.417 / 0.667; Turbo crowded 0.116 / 0.216 / 0.338. On the crowded Fast set Normal is 2.03 times the original's time, just over the limit of twice as slow used for Normal speed; Deep is 3.3 times.

**Speed fix, 2026-11-19** [S32]:
- Where the extra time went (timed copy, crowded Fast set, per file): ours spent 0.36 s in decode attempts against the original's 0.15 s. Last try on standard readings (pass 8) 0.093 s, last try on 3-tone readings (pass 10) 0.066 s, 2- and 3-tone belief propagation (passes 6 and 7) 0.038 s, extra subtraction rounds 0.010 s.
- Inside the last try: scoring candidates for orders 0 to 2 took 0.084 of 0.137 s, because each of about 3,800 candidates was scored by testing all 174 bits.
- Change (`src\decoder\ldpc.cpp`): a candidate is held as three 64-bit words and its score visits only the bits that differ, lowest first, so the same numbers are added in the same order.
- Checked: output identical line for line (message, SNR, frequency, time, quality) on 15 sets in Normal and Deep (`scorecard\.cmp_exact.py`): `bnoise bflat bfade bcrowd cnoise cflat cfade ccrowd noise4 fflat ffade fflat2 ffade2 crowd60 crowd2`, 30 of 30 runs with 0 files differing. 19 of 19 project tests pass.
- Time per file, alternating file by file (original / before / after): crowded Fast Normal 0.217 / 0.435 / 0.336 (2.00 → 1.55 times the original); crowded Fast Deep — / 0.684 / 0.541; Normal-speed crowded (`crowd60`) Normal 0.249 / 0.658 / 0.485 (2.64 → 1.95 times the original).
- The Normal-speed crowded figure was over twice the original before this fix: the earlier "twice as slow" checks compared against commit b85d0af, not the original JS8Core decoder. It is now 1.95 times, inside the limit with little margin.

**Wrong messages.**
- All 5 came from the last try (passes 8 and 10), the same 5 in Normal and Deep. The original decoder has no last try and gave none.
- In 4 of the 5 the wrong message sits at the frequency of a real sent signal (990 Hz against 989, 725 against 725, 989 against 989, 940 against 938): the last try turned a real weak signal into a wrong message.
- Counted with `scorecard\.patch_lasttry.py` on all 8 sets: about 1.0 wrong message expected at 1 in 4,096 per last-try result reaching the CRC check, 5 seen. Checked on fresh sets: `bcrowd2` / `ccrowd2` (seeds 57 / 58, 180 files each) 0.95 expected, 2 seen; `bcrowd3` / `ccrowd3` (seeds 59 / 60, 900 files each) 4.7 expected, 6 seen. The fresh sets fit the 1 in 4,096 rate; the first sets were an unlucky draw.
- What that means on a crowded band of weak signals, Normal mode: Fast about 11 last-try results per cycle reach the CRC check without being the sent message, 1 wrong message per about 366 cycles (about 1 hour); Turbo about 10 per cycle, 1 per about 394 cycles (about 40 minutes).

### Today's decoder against the original JS8Core, every speed (2026-11-20) [S62]

Original JS8Core decoder (cba17f3, `scorecard\bin\dec-orig`) against ours at 798e6ce, Normal mode and Deep, on the same 44 test sets. Messages decoded, totals of the sets with signals (noise-only sets left out; every decoder gave 0 messages on them):

| Group | Sets | Original | Ours, Normal | Ours, Deep |
|---|---|---|---|---|
| Normal speed, ordinary | `ffade fflat ffade2 fflat2 crowd60 crowd2` | 2,592 | 4,302 (+66%) | 4,614 (+78%) |
| Normal speed, fading 0.1 to 1.5 Hz | `itu_mq itu_lq itu_mm itu_mv itu_lm` | 2,396 | 3,423 (+43%) | 3,531 (+47%) |
| Normal speed, 10 Hz fading | `itu_ld itu_hm` and the six 0 to -12 dB 10 Hz sets | 0 | 1,280 | 1,486 |
| Normal speed, 30 Hz fading | `itu_hd itu_hd_s` | 0 | 0 | 0 |
| Fast, all sets | `bflat bfade bcrowd bcrowd2 bhm_f bld_f bhd_f` | 3,983 | 6,530 (+64%) | 6,613 (+66%) |
| Turbo, all sets | `cflat cfade ccrowd ccrowd2 chm_f cld_f chd_f` | 2,778 | 4,355 (+57%) | 4,410 (+59%) |
| Slow, all sets | `eflat efade emm ehm ecrowd` | 1,667 | 2,345 (+41%) | 2,410 (+45%) |

- Wrong messages: original 0, ours 5 in Normal mode and 11 in Deep, all from the last try (the original has none). On the four noise-only sets (1,300 files) all three gave 0.
- Crowded time per file, original / ours / Deep: Normal speed (`crowd60`) 0.257 / 0.492 / 1.320 s (1.91 and 5.14 times); Fast (`bcrowd`) 0.213 / 0.332 / 0.501 s (1.56 and 2.35 times); Turbo (`ccrowd`) 0.118 / 0.173 / 0.254 s (1.47 and 2.15 times); Slow (`ecrowd`) 0.718 / 1.030 / 1.777 s (1.43 and 2.47 times). Normal mode is inside its 2-times limit at every speed.
- Every set, with files, signals, levels and wrong messages per decoder: `docs\decoder-vs-original.html`.

### Deep's retry: where the time goes, and repeats skipped (2026-11-20) [S63]

**Where Deep's crowded time goes** (timed copy of 798e6ce, `crowd60`, 30 files, seconds per file): first attempt at each candidate 0.675, retry with the smoothed fit 0.529, candidate search 0.038. The retry decoded 1.1 messages per file. Normal mode's first attempt takes 0.408; the gap is Deep's reading scale of 6.0 (section 4).

- About a third of retries land on exactly the first attempt's time and frequency: 32 of 104 per file on `crowd60`, 50 of 156 at Slow (`ecrowd`). None of them decoded (about 960 and 1,510 retries). They cost 0.202 s per file at Normal speed and 0.223 s at Slow.
- Cause: in Deep the retry changes only the fit (`fit(smooth_speed && smooth_fit_)`). The same fit gives the same readings, so the same failed result.
- No published source does this skip. WSJT-X Q65's retry loop (`lib/qra/q65/q65_loops.f90`, master) starts at the unshifted position and keeps no record of positions tried; whether that repeats its caller's decode is not visible in the files read. [S57]

**Built:** Deep's retry stops right after its fit if the fit lands on the first attempt's time and frequency. Normal mode unchanged. Against 798e6ce:

| Sets (Deep) | Messages | Wrong | Wrong-message chances | Noise chances |
|---|---|---|---|---|
| Normal-speed ordinary (7 sets) | 3,432 → 3,432 | 1 → 1 | 8,489 → 6,736 | 79 → 72 |
| ITU conditions (8 sets) | 3,540 → 3,540 | 2 → 2 | 7,910 → 6,351 | 79 → 72 |
| 10 Hz and 30 Hz, 0 to -12 dB (7 sets) | 1,477 → 1,477 | 1 → 1 | 2,807 → 2,482 | 79 → 72 |
| Slow (6 sets) | 2,410 → 2,410 | 0 → 0 | 3,423 → 2,546 | 35 → 29 |

- Line for line (message, SNR, frequency, time, quality) on 15 sets in Deep: 14 identical; `ecrowd` differs in one field of one record (`S-22_8.wav`: the same correct message, quality 0.6833 → 0.6333), because the spread last try's 32-use limit (`rescue_budget`) has uses left for later candidates.
- The fewer chances are mostly the repeats: an identical repeat of a failed last try gives the same failed CRC check, so it was never a new chance of a wrong message. The earlier "1.9 times the chances" for Deep's retry counted them; against Deep without the retry (4,368 on the ordinary sets) it is now 1.54 times.
- Normal mode, ordinary sets: 3,128 messages, 2,837 chances, identical to 798e6ce.
- Crowded time per file, 798e6ce → change: Normal speed Deep 1.279 → 1.103 s (−14%, 4.3 times the original's 0.257 s); Normal mode 0.480 → 0.477 s; Slow Deep 1.796 → 1.593 s (−11%). 19 of 19 project tests pass.
- Still open in Deep's time: retries on a different fit (0.33 s per file for 1.1 messages) and the first attempt at scale 6.0 (0.675 against 0.408 s). Next by the research: the give-up rule checked at set rounds [S21], then damping [S23].

### The give-up rule at set rounds, tested (2026-11-20) [S21] [S64]

**The paper's rule, read again from its text.** At three set rounds (theirs: 4, 5 and 6 of at most 15) the failed-check count is compared with three limits; above all three, decoding stops. Limits and rounds are "obtained empirically" per code: 120, 95 and 100 of 384 checks for their 2048-bit code. Result: 0.04 dB loss, up to 2.4 times fewer rounds. [S21, sections III and IV]

**Our decoding calls, logged** (134,512 calls, Deep, Normal and Slow speed):
- Calls that never succeed take 99% to 100% of all decoding rounds, about 47 rounds each; 2% to 3% of calls succeed.
- 393 calls (Normal speed) and 257 (Slow) succeeded after round 10. At rounds 4 to 10 some of them still had 34 to 43 failed checks of 87, inside the range where failing calls sit. The count does not separate them on our code.
- Rounds saved against successful calls stopped, one limit for all three rounds: at round 6, limit 30 saves 2% of rounds for 8 stopped successes; limit 20 saves 20% for 61.

**End to end** (Normal-speed sets, Deep, 3,432 messages without the rule): round 6 limit 30: 3,429; limit 25: 3,420; limit 20: 3,412. Round 10 limit 25: 3,430; limit 20: 3,417. Wrong-message chances unchanged (6,726 to 6,738). Crowded time at round 6 limit 20, the strongest: 1.125 → 1.021 s per file (−9%).

- **Result: not built.** Every setting loses messages; the most time it saves is 9%.

### Damping, tested (2026-11-20) [S23] [S65]

**Research.** Damping blends each round's messages with the last round's: new = γ × last + (1 − γ) × computed, for messages in both directions, starting from zero; "to mitigate oscillations and enhance convergence". γ = 0 is standard decoding. The paper learns γ per code and gives no value; no effect on round counts is stated. It cites Fossorier, Palanki and Yedidia 2003 for damping against oscillation (read later: [S66], next section). [S23, section II-A]

**Measured** (copy with γ settable, every decoding call, both modes). Messages / wrong-message chances:

| Sets | Normal mode, γ 0 | γ 0.1 | γ 0.2 | Deep, γ 0 | γ 0.1 | γ 0.2 |
|---|---|---|---|---|---|---|
| Normal-speed ordinary (7) | 3,128 / 2,837 | 3,152 / 2,842 | 3,157 / 2,826 | 3,432 / 6,736 | 3,453 / 6,709 | 3,455 / 6,690 |
| ITU conditions (8) | 3,429 / 2,454 | 3,453 / 2,440 | 3,446 / 2,451 | 3,540 / 6,351 | 3,561 / 6,329 | 3,559 / 6,331 |
| 10 Hz and 30 Hz, 0 to -12 dB (7) | 1,274 / 972 | 1,387 / 918 | 1,390 / 901 | 1,477 / 2,482 | 1,589 / 2,317 | 1,598 / 2,301 |
| Slow (6) | 2,345 / 1,125 | 2,364 / 1,126 | 2,356 / 1,123 | 2,410 / 2,546 | 2,426 / 2,553 | 2,421 / 2,536 |
| Fast (8) | 6,530 / 3,672 | 6,593 / 3,609 | 6,590 / 3,613 | 6,613 / 5,722 | 6,668 / 5,644 | 6,668 / 5,645 |
| Turbo (8) | 4,355 / 3,493 | 4,368 / 3,475 | 4,370 / 3,463 | 4,410 / 5,341 | 4,432 / 5,302 | 4,429 / 5,298 |

- γ 0.3: Normal-speed ordinary 3,138 (Normal mode), 3,434 (Deep). γ 0.5: 3,113 and 3,414, fewer than without damping.
- Wrong messages identical in every group; noise-only chances unchanged.
- **Fresh sets** (seeds 151 to 155, never used before), messages γ 0 / 0.1 / 0.2, Normal mode: fading 612 / 620 / 621, fade-free 731 / 727 / 728, 10 Hz 201 / 221 / 217, crowded 778 / 779 / 780, Fast fading 876 / 879 / 880. Deep: 648 / 657 / 657, 780 / 776 / 777, 240 / 258 / 256, 904 / 904 / 905, 885 / 887 / 888. The fade-free loss does not repeat on the other fade-free sets at γ 0.1 (`fflat` +1, `fflat2` +5, `eflat` 0, `bflat` +4); it is within the borderline variation noted above.
- Crowded time per file (`crowd60`, original 0.247 s): Normal mode 0.487 / 0.490 / 0.484 s (about 1.96 times the original at every γ); Deep 1.105 / 1.055 / 1.049 s (−5%). Fast and Turbo crowded time not measured.
- **Result:** damping at γ 0.1 or 0.2 adds messages at every speed and in both modes (+9% on 10 Hz fading, +0.4% to +1% elsewhere), with the same wrong messages, mostly fewer chances, and no extra time. It does not give the time saving it was tested for. γ 0.1 and 0.2 are level on these sets. Built at γ 0.1 (next sections).

### Damping, research after the test (2026-11-20) [S66] [S67] [S68] [S69] [S70]

Done to close three gaps: the paper [S23] cites for damping was not read, no published γ value was known, and nothing was known about damping alongside our other changes.

- **The cited paper** (Fossorier, Palanki, Yedidia, 2003 report and 2007 journal version) [S66]. Damping appears once, in the section on extending their method to Gaussian noise: g∘f = α·f(this round) + (1 − α)·f(last round), 0 < α ≤ 1. Their α weights the new value, so our γ 0.1 is their α 0.9. They list it as one of four ways to curb correlation fed back round to round on codes with short cycles: scaling, offsetting, damping, clipping. They give no α value and no damping result. Their codes are dense, highly redundant parity-check matrices (255 bits, 5,355 checks), not sparse codes like ours. [S66: 2003 section 6; 2007 section 5]
- **Stepanov and Chertkov** [S67]. Damping (their Δ; standard decoding is Δ = ∞, smaller Δ means more damping) on a 155-bit code under Gaussian noise. At their SNR 3 with a 32-round limit, Δ = 1 cut decoding errors "by factor of about 40". The error rate "depends non-monotonically on Δ". More damping needs more rounds before decodes arrive. No best value is stated. [S67, sections IV and V]
- **Pretti** [S68]. Damps each bit's total belief, not each message. The γ is the weight on the old value, as ours. On a 1,057-bit code over a bit-flip channel: best γ 0.83 for that form, 0.35 for a second form; that form fails above about 0.5. Larger γ "progressively slows down the algorithm dynamics". A rule of thumb from the code's column and row weights gives γ ≥ 0.64 for their code. [S68, sections 3.2, 4.3]
- **Against:** Garcia Satorras and Welling [S69]. On a 96-bit LDPC code, 20 rounds, Gaussian and bursty noise: "damping didn't lead to improvements". No numbers given. Their reason: LDPC graphs are sparse, so little information cycles back. [S69, section 5.2]
- **WSJT-X** [S70]. Its FT8 decoder (`lib/ft8/bpdecode174_91.f90`, `decode174_91.f90`, version 2.7.0) does not damp: every round's messages are computed fresh. Its early-stop rule is the same as ours (5 rounds without improvement, from round 10, more than 15 failed checks). It allows 30 rounds.

**What this settles:**
- **γ value.** No source gives one for a code like JS8's. Published best values range from about 0.35 to 0.83, on other codes, channels and damping forms. One source finds no gain on a short LDPC code. The sources agree on two things. The best value depends on the code and must be measured. Too much damping slows decoding and loses decodes. Our test fits both: γ 0.1 and 0.2 gained at every speed, 0.3 was about even, and 0.5 lost. γ 0.1 rests on our own measurement, repeated on fresh sets (seeds 151 to 155). The sources give no reason to doubt that.
- **Alongside our scaling.** [S66] treats scaling and damping as two answers to the same problem. That is scaling of the messages. Our 2.83 / 6.0 setting scales the tone readings that go in. No source tests damping together with input scaling. Our test measured exactly that combination: Normal mode at 2.83 and Deep at 6.0.
- **Why it may help JS8 when [S69] saw no gain** (not proven): our decoder feeds its beliefs back into the tone readings each round (iterative demapping). It also decodes fading signals. Both add the round-to-round feedback that [S66] says damping curbs. [S69] had neither.
- **Measured at the build** [S71]: crowded-band time at Fast and Turbo (below).

### Damping, built (2026-11-20) [S71]

`src/decoder/ldpc.cpp`, `belief_propagation`: every message in both directions keeps 0.1 of its value from the round before (`kDamping = 0.1f`), messages starting at zero. Every caller, every speed, both modes. `refine_reliabilities` (the last try's ordering rounds) is unchanged, as in the test.

**Check against the tested copy (γ 0.1 column above)**, messages / wrong / chances, Normal mode then Deep:

| Sets | Normal mode | Deep |
|---|---|---|
| Normal-speed ordinary (7) | 3,152 / 0 / 2,842 | 3,453 / 1 / 6,709 |
| ITU conditions (8) | 3,453 / 0 / 2,440 | 3,561 / 2 / 6,329 |
| 10 Hz and 30 Hz, 0 to -12 dB (7) | 1,387 / 0 / 918 | 1,589 / 1 / 2,317 |
| Slow (6) | 2,364 / 0 / 1,126 | 2,426 / 0 / 2,553 |
| Fast (8) | 6,593 / 3 / 3,609 | 6,668 / 5 / 5,644 |
| Turbo (8) | 4,368 / 2 / 3,475 | 4,432 / 2 / 5,302 |

Every number equals the tested copy's. 19 of 19 project tests pass.

**Crowded-band time**, seconds per file, same machine, one run (`.speed.py`), original / before damping / after:

| Set | Original | Normal mode before → after | Deep before → after |
|---|---|---|---|
| Fast `bcrowd` (80 files, 2,960 signals) | 0.216 | 0.337 → 0.336 | 0.508 → 0.483 (−5%) |
| Turbo `ccrowd` (80 files, 1,520 signals) | 0.122 | 0.176 → 0.176 | 0.256 → 0.247 (−4%) |

Messages in the timing run: Fast Normal mode 902 → 909, Deep 927 → 932; Turbo Normal mode 444 → 444, Deep 461 → 464. Wrong messages the same (Fast 2, Turbo 1, in every column).

### Today's decoder against the original, re-run after damping (2026-11-20) [S72]

Our decoder at `2428ff6` (Normal mode and Deep) on the same 44 sets as [S62]; the original's counts are [S62]'s (its code is unchanged). Signals decoded (rate ± 95% range):

| Speed | Signals | Original | Normal mode, 798e6ce → 2428ff6 | Deep, 798e6ce → 2428ff6 |
|---|---|---|---|---|
| Normal | 27,000 | 18.5% | 33.4% → 34.0% ±0.6 | 35.7% → 36.2% ±0.6 |
| Fast | 14,820 | 26.9% | 44.1% → 44.5% ±0.8 | 44.6% → 45.0% ±0.8 |
| Turbo | 10,140 | 27.4% | 42.9% → 43.1% ±1.0 | 43.5% → 43.7% ±1.0 |
| Slow | 4,600 | 36.2% | 51.0% → 51.4% ±1.4 | 52.4% → 52.7% ±1.4 |
| All | 56,560 | 23.7% | 39.3% → 39.8% ±0.4 | 40.8% → 41.2% ±0.4 |

- 10 Hz fading at Normal speed: 1,280 → 1,394 of 5,600 (Normal mode), 1,486 → 1,599 (Deep).
- Wrong messages: 5 of 22,497 decoded (Normal mode), 11 of 23,324 (Deep), the same counts as before; against the original's 0 of 13,416 the two-sided split test gives 16.5% (cannot tell apart) and 1.0% (higher). 0 wrong on 1,300 noise-only files.
- Crowded time, all three re-timed in one run (seconds per file, original / Normal mode / Deep): Normal speed 0.248 / 0.489 / 1.048; Fast 0.218 / 0.339 / 0.490; Turbo 0.121 / 0.178 / 0.247; Slow 0.714 / 1.037 / 1.532. Deep is 4.23 times the original at Normal speed, down from 5.14 at 798e6ce (the retry skip and damping).

### Decode time and processor use: `149b046` against the original and v3.0.3 (2026-11-25) [S146]

**Decoders.** Original JS8Core `cba17f3` (`scorecard\bin\dec-orig`); JS8Call-improved v3.0.3 (`scorecard\bin\dec-v303`); ours `149b046` in Normal mode with callsign hints off, Normal mode with hints on (own call N0OWN plus 16 heard calls, the app's largest list, `src\engine\callsign_hints.hpp` `kMaxHeard`; none of the 17 calls is in the audio), and Deep with hints off. The original has no callsign hints at all (`hint_own_call` is not in `cba17f3`), so it never pays their cost.

**Method.** Each decoder ran 5 files per program start, pinned to one CPU of the test machine, the five decoders taking turns batch by batch (the order rotated each batch), one program at a time. A wrapper (`scorecard\.cpu_pecount.c`) counted each program's user-space processor instructions and cycles (Linux `perf_event_open`, all threads; the test machine ran with Docker's syscall filter off, which blocks the counters otherwise) and its user plus system processor time and wall time. Instruction counts do not change with other load on the PC; processor time changes little; wall time most. Start-up per program start, measured separately (one noise file alone against the same file 6 times in one start, 3 repeats): v3.0.3 0.49 s of processor time and 6.8 billion instructions (Qt and FFTW start-up), the others 0.03 s; it is taken out of every figure below, as an app starts its decoder once. Every decoder used one thread: wall time was never shorter than processor time.

**Processor seconds per file** (one file = one transmit period), and times the original:

| Set (files) | Speed, period | Original | v3.0.3 | Ours | Ours, hints on | Ours, Deep |
|---|---|---:|---:|---:|---:|---:|
| `crowd60`, 60 stations per file (30) | Normal, 15 s | 0.203 | 0.285 (1.40×) | 0.597 (2.94×) | 3.761 (18.5×) | 1.576 (7.75×) |
| `bcrowd`, 37 stations (25) | Fast, 10 s | 0.225 | 0.253 (1.13×) | 0.376 (1.67×) | 1.831 (8.13×) | 0.517 (2.30×) |
| `ccrowd`, 19 stations (30) | Turbo, 6 s | 0.111 | 0.121 (1.10×) | 0.186 (1.68×) | 0.875 (7.90×) | 0.257 (2.33×) |
| `ecrowd`, 60 stations (25) | Slow, 30 s | 0.736 | 0.802 (1.09×) | 1.104 (1.50×) | 3.615 (4.91×) | 1.942 (2.64×) |
| `rn_flat`, 4 stations (20) | Normal, 15 s | 0.053 | 0.052 (0.98×) | 0.155 (2.91×) | 0.318 (5.96×) | 0.383 (7.17×) |
| `noise4`, noise only (20) | Normal, 15 s | 0.019 | 0.019 (0.99×) | 0.090 (4.83×) | 0.199 (10.65×) | 0.244 (13.07×) |

- **Share of one core per period** (processor seconds ÷ period): largest is ours with hints on, `crowd60`, 25.1%; ours with hints off 4.0%, Deep 10.5%, v3.0.3 1.9%, original 1.4%. Slow crowded: ours 3.7%, hints on 12.1%. Fast crowded hints on 18.3%, Turbo crowded hints on 14.6%.
- **Instruction counts give the same ratios** (`crowd60`: v3.0.3 1.30×, ours 2.84×, hints on 16.95×, Deep 6.98×; `rn_flat` ours 3.07×), so the ratios are not an effect of other load.
- **Repeat:** `crowd60` was run twice; instruction counts identical, processor time per file within 1% (original 0.203 / 0.206 s, ours 0.597 / 0.603 s, hints on 3.761 / 3.785 s).
- **Other load:** Windows `\Processor(_Total)\% Processor Time` every second during the run (18:29:39 to 18:43:23 UTC, 817 samples): mean 16.3%, highest 53.5%, 77 samples over 25%. Inside the test machine 5% to 11% of its 24 CPUs were busy per batch.
- **What the time buys, `crowd60`** (1,800 signals): right frames original 116, v3.0.3 140, ours 416, Deep 494; hints on 416 (no hinted call in the audio, so the hint tries found nothing). 1 wrong frame in ours, hints on and Deep, the known one (`crowd60\S-20_8.wav`).
- **Hints cost the most:** on a crowded Normal-speed band the hint tries make ours 6.3 times slower than with hints off (0.597 → 3.761 s), as found before with older builds (section 10). The live test runs ours with hints on.
- **The earlier estimate** (chained from older measurements) was 2.5 times the original for crowded Normal speed; measured 2.94 times. The original measured 0.203 s per `crowd60` file here against 0.246 to 0.256 s in earlier runs; ours 0.597 s against 0.502 s at `4f21eb5`.
- **Cut short:** the 30-file `ecrowd` and `bcrowd` runs reached their time limit in the last batch (`ecrowd` hints on and Deep, `bcrowd` Deep missing 5 files), so both are counted on the first 5 batches (25 files) for every decoder. The cut-off programs kept running in the test machine (the script's timeout stopped only the counting wrapper); they did not use the processor during the later sets (wall time equals processor time there), but may have slowed the start of `bcrowd`, where wall time is 18% (v3.0.3) and 24% (original) above processor time. Instruction counts are not affected.
- **Not measured:** phone speed; the live VPS since `149b046`; hint lists shorter than 17 calls.

## 6. ft8_lib comparison

ft8_lib by Karlis Goba (MIT license) [S2]:

- Reads 1 tone at a time on a dB scale and scales the readings to a fixed spread (value 24, marked as found by experiment).
- Standard decode only: 25 rounds, no deep last try.
- One pass, with no removal of decoded signals.

It is simpler than our decoder, so nothing in it is worth borrowing.

## 7. Correction to an earlier claim

- Earlier I said "about half of the weakest signals are never noticed". No measurement supports it.
- A diagnostic run on 2026-11-18 found:
  - at -21 dB, 4 of 32 signals were never noticed;
  - at -19 and -20 dB, none were missed;
  - most failed signals were noticed, with 8 to 16 of 21 sync tones matching, and then failed in error correction.
- That run's output is only in that day's session record; it wasn't saved as a file.
- So the bigger losses are in reading and decoding, not in finding signals.

## 8. Recommended order

1. Add the ITU-R F.1487 fading model [S7] to the test audio generator, so changes are judged on realistic signals. **Done 2026-11-19** (section 5). [S9]
2. Add reading 2 tones at a time, and measure it. **Done 2026-11-19, with a Deep option** (section 4). [S13]
3. Tune the scaling setting, and measure it. **Measured 2026-11-19** (section 4): 6.0 is best on every set, with 1.5 times the time on a crowded band. **Changed 2026-11-19 for Deep only**; Normal keeps 2.83. [S19]
4. Deepen the last-try decode using the Wu and Hadjicostis shortcuts [S5], and measure it. **Done 2026-11-19** (section 4). [S10]

## 9. Not known yet

- **Tone shape, settled for JS8Core:** JS8Core's transmitter switches tones sharply with continuous phase and no smoothing (`src\tx\modulator.cpp`, lines 161 to 174). Our test signals use the same shape (`scorecard\synth_gen.cpp`, lines 131 to 133). FT8 smooths tone changes (Gaussian shaping, BT = 2) [S1, page 9], so the comparison with the paper may shift slightly. What other JS8 programs transmit is still unknown; their source is on the do-not-open list.
- How much each of the three methods adds on top of what our decoder already has. The paper does not break this out.
- ~~The Fast and Turbo speeds: none of this research covers them.~~ Measured 2026-11-19 (section 5) on computer-made audio. Still open: real on-air audio at these speeds. Slow speed measured 2026-11-19 for the fading changes (section 5): no losses. 10 Hz at Slow decodes nothing; cause found (wide-reading reach); reach 4 built for Slow 2026-11-20. Still open: the time and frequency fit under spread.
- ~~How often the last-try decode lets a wrong message through near real signals.~~ Measured 2026-11-19 (section 4): about 1 in 4,096 per last-try result reaching the CRC check. Still open: real on-air audio and the other nine fading conditions. (The runner-up gap, now 0.0025, was measured on Fast and Turbo too; section 4.)
- ~~Normal's rule of 10 sync tones for the 3-tone last try (`kBlockOsdMinSyncMatches`) rests on the "9 sync tones" pattern, which turned out to be chance.~~ Re-measured 2026-11-19 (section 4): kept; 9 sync tones adds 7% to 10% more wrong-message chances for 0.15% to 0.4% more messages.
- How fast the decoder runs on a phone. Not tested (phone testing is off until Rob says).
- ~~Our decoder on the other nine ITU fading conditions.~~ Measured 2026-11-19 at Normal speed (section 5): gains hold up to 1.5 Hz spread. At 10 Hz nothing decoded, even at 0 dB, where WSJT-X's FT8 reaches -8.6 dB: the signals were found but their tones misread about half the time (likely reason FT8 copes: Gray-coded tones; not proven). **Fixed for 10 Hz, 5ad9bbc** (spread-aware reading and pass 11, Normal and Deep): about half decode at 0 to -4 dB, 28% at -8 dB. Still open: **30 Hz spread decodes nothing at Normal or Fast speed** (Turbo: 29 of 400, section 5; cause found 2026-11-20: the candidate search misses most of these signals; no published fix found); the gap to FT8 at 10 Hz (50% at -8.6 dB; ours about -4 to -5.3 dB after iterative demapping, **about -8 dB on the fresh high-latitude set after the wide reading**, 2026-11-20, section 5); ~~feeding the last try the iterated readings~~ (built 2026-11-20 for Deep, small gain, section 5). ~~Iterative demapping (researched, not built).~~ Built 2026-11-20 (section 5): +5.5% messages on ordinary Normal-speed sets, +19% on fresh 10 Hz sets, fewer wrong-message chances, no extra time at Normal speed. ~~Fast and Turbo not run on these conditions or on the fix.~~ Measured 2026-11-20 (section 5): Fast 10 Hz 139 → 353 of 800, Turbo unchanged at 10 Hz, ordinary audio +0.3% to +1.8% chances and time; kept at every speed.
- Whether retuning the standard decode's early-stop rule would keep the bigger scale's gains without its slowdown on a crowded band. [S19]
- What a wrong scale costs an LDPC sum-product decoder in published measurements: the main paper (Saeedi and Banihashemi 2007) could not be reached. [S18]

## 10. Literature search for new methods (2026-11-20)

Four rounds of searching, no date limit, about 3 hours: 45 searches and 9 sources read. Goal (Rob): any gain, even 1%. Reading only; tests of the leads follow in this section.

### Leads, in the order to test them

1. **Re-read the same audio with small changes** [S73]. After the normal decode, the untouched audio is decoded again after one small change: a delay of a few samples, faint added noise (3% to 5% of the audio level; 30% destroys the weak signals), or a frequency shift under one bin. Every new message is kept. Measured on a recorded on-air hour of 20 m FT8: the changed re-reads alone add 15.3%; a 104-message test recording goes from 85 to 101 with five re-reads. The author's reason: borderline signals flip between found and lost from changes smaller than the noise; a finer candidate search gained nothing, the re-read changes the tone reading of signals the decoder gave up on. Cost: three re-reads took 7.6 s per period. Each extra last try is another 1 in 4,096 chance of a wrong message for us (FT8's check is 4 times stronger), so this fits Deep only. GPL program: idea only.
2. **Hints for heartbeat and CQ frames** [S78]. WSJT-X credits its hints with "up to 4 dB" for its 8 hint types together, no figure per type. Ours cover 3 of them, for directed frames only: my call, a heard station to my call, a heard station to anyone (`src\decoder\legacy_decoder.cpp`, `build_hints`). Missing: WSJT-X type a1 (CQ with the rest unknown) and a7 (a station heard in the last period); in JS8 these are heartbeat and CQ frames from heard stations. Our 10-minute heard-station memory (`include\js8core\engine.hpp`, `kHintHeardMinutes`) is already longer than the 4 periods measured in [S73] (+6.0%).
3. **A finer frequency fit from the sync tones' phases** [S76]. LogLab fits frequency from the phases of the 21 sync tones to "a few hundredths of a hertz" and adds a 4-tone reading: 2,903 of 3,600 signals against WSJT-X's 2,777, and 79% between -22 and -20 dB against WSJT-X's 54%, 0 false decodes; simulated audio only, AGPL (idea only). Ours steps frequency by 0.5 Hz (`src\decoder\decoder_tables.hpp`, `kFreqSearchSteps`), worst error 0.25 Hz: at Normal speed that turns the phase 0.12 of a cycle (43°) across 3 tones (my arithmetic; LogLab's text says "a third of a cycle", which I cannot reconcile). Deciding check: decode the test sets at their true frequencies.
4. **A phase check against wrong decodes** [S76]. Every decode must show its tones adding in phase over every run of 4 tones to 30 times the noise power; noise "never passed 24 in 48,000 tries", real decodes down to -23 dB scored above 30. A test the 12-bit CRC does not make. Risk: fast fading scrambles phase; LogLab added a second test for echo paths.
5. **Update checks one at a time, busiest first** (node-wise residual belief propagation) [S77]. Better than the fixed order at every round count and fixes most decoder traps, on a 1,944-bit code only. A 2024 study says one-at-a-time orders lose some advantage on short codes [S74]. Ours updates every check at once each round (`src\decoder\ldpc.cpp`, `belief_propagation`).
6. **Try every sign of the 3 least reliable bits** (saturated BP, 8 decodes) [S74]. Of five ensemble methods, this and added-noise decoding are the two that work on any code; saturated BP beat added noise on every code. Gains only in figures, against the standard decode alone; we already run a last try, so the gain for us is unknown.
7. **Faster last-try methods** [S79]: skip hopeless guesses using a cheap probability first. Time only; could pay for the deeper search we skip. Search summary only.
8. **Match the reading to the fading speed** [S76]: 5 fading classes from the sync tones, reading chosen per class; 8,818 against WSJT-X's 8,747 over 32 simulated conditions, +24% to +31% CPU. Our spread-aware reading already switches on spread.
9. **Follow drift** [S75]: steady drift fitted with the sync tones, believed only if it explains 10% more sync power; at 0.5 Hz/s 307 against 151 of 400; simulated only. Our test audio has no drift.
10. **Change the order decoded signals are removed in** [S73] [S79]: one example of two signal pairs that decoded only under one order; one decoder offers it with no measurement.
11. **Mark unsure decodes instead of dropping them** [S78]: WSJT-X shows "?" on likely-but-not-certain decodes and keeps them off PSK Reporter. Needs a decode-output field and Easy JS8.

### Areas searched with nothing usable for us [S79]

- Learned (neural) decoders: a few scale settings match them [S23], and we have scaling and damping.
- Combining repeated messages across periods (Q65 style): needs the same message sent many times (often 20 to 30).
- Accepting last-try answers with a short check: the nearest paper uses a distance limit, the same kind as ours.
- Bit reading under fading, noise bursts, steady carriers, combining the 1-, 2- and 3-tone readings, the tone-reading window, underwater modems, military 8-tone HF links, joint decoding of overlapping signals, code-aided synchronisation: no measured result that applies, or patents only.
- The LQ mode paper (2026): a new protocol on FT8's code with a standard receiver [S80].
- No published JS8-specific decoder research.

### The fit at the true frequency and time, and a second time fit (tested 2026-11-20) [S81] [S82]

**Ceiling check (lead 3).** Decoding the four Normal-speed sets at their deciding levels (`fflat` -19 to -21, `ffade` -17 to -20, `fflat2`, `ffade2`; 4,200 signals) with each candidate snapped to its true frequency, and then to its true frequency and start time:

| Mode | Today | True frequency | True frequency and time |
|---|---|---|---|
| Normal | 2,036 | 2,192 (+7.7%) | 2,438 (+19.7%) |
| Deep | 2,150 | 2,274 (+5.8%) | 2,583 (+20.1%) |

Wrong messages 0 or 1 in every row.

**Where the loss is.** Normal mode, same sets: frequency steps of 0.1 Hz instead of 0.5 Hz: 2,033 (no gain, so frequency precision is not the loss and lead 3's sync-phase fit is not needed for it). A time window twice as wide: 2,219 (+9.0%). **Fitting time again after the frequency is corrected: 2,259 (+11.0%).** Our fit searches time at the uncorrected frequency, then frequency, and never searches time again. WSJT-X searches time a second time, over ±4 samples, after correcting the frequency (`lib/ft8/ft8b.f90`, lines 141 to 152) [S82]; JS8Core's fit lacks that step.

**Two versions tested on every speed, both modes** (messages, and wrong-message chances on the signal sets): "time again + frequency again" (full time window, then frequency again) and the **WSJT-X version** (time again over half the window, no second frequency search).

| Sets | Mode | Today | Time again + frequency again | WSJT-X version |
|---|---|---|---|---|
| Normal speed, 7 sets | Normal | 3,152 / 2,842 | 3,593 / 2,814 | **3,585 / 2,735** (+13.7%) |
| Normal speed, 7 sets | Deep | 3,453 / 6,709 | 4,009 / 6,736 | **3,995 / 6,578** (+15.7%) |
| Fast, 6 sets | Normal | 19,721 / 12,105 | — | **28,962 / 8,471** (+46.9%) |
| Fast, 6 sets | Deep | 20,005 / 19,231 | — | **29,491 / 12,679** (+47.4%) |
| Turbo, 6 sets | Normal | 10,036 / 10,912 | — | **14,153 / 9,142** (+41.0%) |
| Turbo, 6 sets | Deep | 10,306 / 16,599 | — | **14,529 / 13,381** (+41.0%) |
| Slow, 6 sets | Normal | 2,364 / 1,126 | — | **2,761 / 1,076** (+16.8%) |
| Slow, 6 sets | Deep | 2,426 / 2,553 | — | **2,875 / 2,507** (+18.5%) |
| 10 Hz fading, 6 sets | Normal | 1,387 / 913 | — | **1,537 / 876** (+10.8%) |
| 10 Hz fading, 6 sets | Deep | 1,589 / 2,279 | — | **1,764 / 2,291** (+11.0%) |

- Wrong messages stayed at the chance level in every run (0 to 5; Slow Deep 2 against 0.61 expected).
- Wrong-message chances on noise-only files rose: Normal speed 22 → 24 (Normal mode) and 72 → 84 (Deep); Slow 11 → 16 and 29 → 43; Fast 10 → 11 and 23 → 24; Turbo 0 → 2 and 0 → 4.
- Crowded-band time per file (`.speed.py`, one file at a time; original / today / WSJT-X version; Deep today / Deep WSJT-X version): Normal speed `crowd60` 0.256 / 0.504 / 0.518 s (2.02 times the original, from 1.97; the original itself measured 0.248 and 0.256 s in two runs) / 1.086 / 1.121 s; Fast `bcrowd` 0.223 / 0.350 / 0.357 / 0.498 / 0.473 s; Turbo `ccrowd` 0.123 / 0.179 / 0.178 / 0.249 / 0.239 s; Slow `ecrowd` 0.713 / 1.030 / 1.116 / 1.525 / 1.551 s.
- Remaining ceiling: with the WSJT-X version, 2,262 of 4,200 decode on the four sets; at the true frequency and time, 2,437 (+7.7% still left).
- Not built (test copies only).

### Why the time fit loses: candidate start times are early (tested 2026-11-20) [S81] [S83]

**Measured.** Candidate start time minus true start time, every candidate within 1.5 Hz of a true signal (`scorecard\.cand_bias.py`): median **-0.043 s** at Normal speed (`fflat2`, 1,325 candidates; `ffade2` -0.041 s), **-0.039 s** Fast (`bflat`), **-0.020 s** Turbo (`cflat`), **-0.107 s** Slow (`eflat`). The fit then searches only a quarter symbol each side (0.040, 0.025, 0.0125 and 0.080 s), so at Fast and Turbo most true start times lie outside it. Decoded messages report times within a few ms of the truth (median -0.003, -0.007, -0.003, -0.016 s), so the bias belongs to the candidate search alone.

**Cause.** Our candidate spectra fill the whole 2-symbol FFT span with audio under a Nuttall window that peaks one symbol in (`src\decoder\legacy_decoder.cpp`, `build_window` and `find_candidates`), so a tone scores best when the window starts 2 coarse steps (half a symbol) before it; the `+ 0.5` step in the candidate time takes back half a step, leaving 1.5 steps, less the rounding of `start_step`. That predicts -0.040, -0.0375, -0.019 and -0.100 s: measured -0.043, -0.039, -0.020, -0.107. WSJT-X fills its candidate FFT with one symbol of audio, zero-padded to two (`lib/ft8/sync8.f90`, lines 34 to 38) [S83], so its candidate time has no such lag.

**Fix tested** (`scorecard\.patch_candfix.py`, `JS8_CANDFIX`): candidate time = (best step + `start_step` + 2) x step - start time. Bias after: -0.002 s (`fflat2`). Normal mode, 7 Normal-speed sets: start-time fix alone 3,152 → 3,492 (+10.8%); second time fit alone 3,585; both 3,578 (the two repair the same loss at Normal speed). On top of the second time fit, the start-time fix adds Fast 28,962 → 32,687 (+12.9%, chances 8,471 → 6,390), Turbo 14,153 → 16,255 (+14.9%, chances 9,142 → 7,980), Slow 2,761 → 2,860 (+3.6%, chances same).

**Both together against today:**

| Sets | Normal mode | Deep |
|---|---|---|
| Normal speed, 7 sets | 3,152 → 3,578 (+13.5%); chances 2,842 → 2,708 | 3,453 → 4,020 (+16.4%); 6,709 → 6,615 |
| Fast, 6 sets | 19,721 → 32,687 (+65.7%); 12,105 → 6,390 | 20,005 → 33,248 (+66.2%); 19,231 → 9,444 |
| Turbo, 6 sets | 10,036 → 16,255 (+62.0%); 10,912 → 7,980 | 10,306 → 16,611 (+61.2%); 16,599 → 11,555 |
| Slow, 6 sets | 2,364 → 2,860 (+21.0%); 1,126 → 1,077 | 2,426 → 2,980 (+22.8%); 2,553 → 2,649 |
| 10 Hz fading, 6 sets | 1,387 → 1,556 (+12.2%); 913 → 879 | 1,589 → 1,789 (+12.6%); 2,279 → 2,309 |

- Wrong messages at the chance level, except Slow Deep: 2 against 0.65 expected, the second run in a row at 2 (earlier 2 against 0.61). Not yet explained.
- Chances on noise-only files up everywhere: Normal speed 22 → 28 (Normal mode), 72 → 87 (Deep); Fast 10 → 16, 23 → 39; Turbo 0 → 6, 0 → 11; Slow 11 → 16, 29 → 59.
- Crowded time per file, original / today / both fixes, Normal mode: Normal speed 0.249 / 0.489 / 0.509 s (2.04 times the original; the original measured 0.248 to 0.256 s over three runs, so 1.99 to 2.04 times); Fast 0.210 / 0.331 / 0.333 s; Turbo 0.118 / 0.174 / 0.168 s; Slow 0.697 / 1.005 / 1.101 s (+9.6%). Deep, today → both fixes: 1.046 → 1.083 s; 0.477 → 0.422 s; 0.243 → 0.220 s; 1.483 → 1.496 s.
- Not built (test copies only).

### Re-reading the same audio with small changes, tested (2026-11-20) [S73] [S81]

Test program copy (`scorecard\.patch_reread.py`, `JS8_REREAD`): after the normal decode, the file is decoded again after each change and only new messages are kept. Deep, 7 Normal-speed sets, on top of the second time fit (messages / chances on signal sets / noise chances / time for the run):

| Re-reads | Result |
|---|---|
| None | 3,995 / 6,578 / 84 / 34 s |
| Delay half a coarse step | 4,360 (+9.1%) / 13,543 / 178 / 61 s |
| Delay a quarter coarse step | 4,285 (+7.3%) / 13,300 / 174 / 63 s |
| Noise at 4% of the audio level | 4,084 (+2.2%) / 13,344 / 167 / 66 s |
| All three | 4,514 (+13.0%) / 26,855 / 365 / 121 s |

With both fit fixes, the half-step delay adds only 4,020 → 4,199 (+4.5%) for 6,615 → 13,348 chances and twice the time: about 1 expected wrong message per 110 messages gained, against Deep's 1 per 2,100 today. **Not worth building.** A wider fit window gained nothing once the second time fit was in (3,577 against 3,585, Normal mode). A finer candidate time grid was tried and decoded less (2,442), because the test copy shifted candidate times early by 0.03 s (the start-time rounding changes with the step); not retried.

### Hints for heartbeat and CQ frames, tested (2026-11-20) [S78] [S84]

**What was tested** (lead 2). One extra hint per heard station: frame type 0 (payload bits 0 to 2), the station's 50-bit callsign (bits 3 to 52), data flag clear (bit 72), first-frame flag set (bit 74). The CQ flag (bit 53) stays free, so one hint covers heartbeat and CQ. Every transmission's first frame carries the first-frame flag (`src\engine\engine.cpp`, `replace_unsent_text`). The directed-frame number rule in `keeps_hint` applies to directed hints only. Test copies on top of both fit fixes (`JS8_REFIT=2`, `JS8_CANDFIX=1`); the hints are switched on by `JS8_HBHINT`.

**Sets.** Generator copy with a new `heartbeat` mode: 4 signals per file, 300 of each kind: heartbeat from a heard station, CQ from a heard station, heartbeat from an unknown station, unknown directed frame. Own call N0OWN plus 16 heard calls, 50 files per level. Normal speed -19 to -24 dB, Fast -17 to -22, Turbo -14 to -19, Slow -22 to -27. Noise-only: 200 files per speed, plus 2,000 more at Normal speed.

**Messages from heard stations' heartbeats and CQs** (directed hints → plus heartbeat hints; the other two kinds unchanged in every run):

| Speed | Mode | Heartbeats | CQs | Both kinds |
|---|---|---|---|---|
| Normal | Normal | 107 → 146 | 104 → 148 | 211 → 294 (+39%) |
| Normal | Deep | 115 → 155 | 112 → 154 | 227 → 309 (+36%) |
| Fast | Normal | 98 → 119 | 101 → 131 | 199 → 250 (+26%) |
| Turbo | Normal | 70 → 110 | 70 → 102 | 140 → 212 (+51%) |
| Slow | Normal | 106 → 156 | 98 → 158 | 204 → 314 (+54%) |

- All messages on the Normal-speed set: 418 → 501 (+20%) in Normal mode, 459 → 541 (+18%) in Deep.
- Wrong messages: 0 in every run, signal and noise sets.
- Hint results reaching the CRC check on noise: Normal speed, 2,000 files, 2,834 → 20,818 (6.3 times); 3 passed the CRC (1 directed, 2 heartbeat) and the evidence limit (`kHintMaxDiscrepancy`, 0.12) rejected all 3. Each 200-file set: 0 passed, except Fast, where 1 passed and was rejected.
- Crowded-band time per file, own call plus 16 heard calls, first 5 files of each set, both fit fixes, directed hints → plus heartbeat hints: Normal speed 2.70 → 3.73 s (+38%), Fast 0.76 → 0.95 s (+26%), Turbo 0.50 → 0.63 s (+27%), Slow 1.57 → 1.73 s (+10%).
- Not built (test copies only).

**Found on the way: hints already cost most of the crowded-band time.** Every crowded-band time in this note was measured without hints. The app passes the own call plus up to 16 heard stations (`src\engine\callsign_hints.hpp`, `kMaxHeard`), so a crowded band fills the list. Today's decoder (test copy, no test setting on), same 5 files, no hints → own call plus 16 heard calls: Normal speed 0.64 → 2.92 s (4.6 times), Fast 0.42 → 1.69 s (4.0 times), Turbo 0.21 → 0.76 s (3.6 times), Slow 1.10 → 1.70 s (1.5 times). With both fit fixes on, the hinted times fall to 2.70, 0.76, 0.50 and 1.57 s. The hint retry runs 33 hints (16 + 1 + 16) on both kinds of evidence for every weak signal that failed. No hint-time measurement was found earlier in this note; the 2.04 times the original quoted above holds only with no stations heard.

### The two time-fit fixes, built (2026-11-21) [S85]

**Slow Deep's wrong messages, checked first.** The 2 wrong messages on the old Slow sets were `eflat S-25_7.wav` (pass 10, sync 9, 27 hard errors, ratio 0.0552, reported -60 dB) and `ecrowd S-23_3.wav` (pass 9, sync 14, 26 hard errors, ratio 0.0599, reported -30 dB): both last-try results. Today's decoder gave 0 on the same files. Fresh Slow sets three times the size (`eflat3`, `efade3`, `emm3`: 600 files each, -18 to -25 dB; `ecrowd3`: 90 files of 60 signals; `enoise3`: 300 files; seeds 131 to 135), Deep: today 7,111 messages, 0 wrong, 1.72 expected; both fixes 8,637 (+21.5%), 2 wrong, 1.63 expected. Over old and fresh sets together: 4 wrong against 2.28 expected, about 1 chance in 5. Chance level; nothing to fix.

**Built** (`4f21eb5`, `src\decoder\legacy_decoder.cpp`): candidate time = (best step + `start_step` + 2) × step - start time; inside the fit, after the frequency search, time is searched again at the found frequency over ± half a quarter symbol. No setting; every speed, both modes. Project tests: 19 of 19 passed. A counting copy of the built code gave the same messages, wrong messages and chances as the tested copy on every group in both modes (Normal speed 3,578 / 2,708 and Deep 4,020 / 6,615; Fast 32,687 / 6,390 and 33,248 / 9,444; Turbo 16,255 / 7,980 and 16,611 / 11,555; Slow 2,860 / 1,077 and 2,980 / 2,649; 10 Hz 1,556 / 879 and 1,789 / 2,309).

**Against the original, the 44 sets of [S62]** (signals decoded; `2428ff6` → `4f21eb5`):

| Speed | Signals | Original | Normal mode | Deep |
|---|---|---|---|---|
| Normal | 27,000 | 18.5% | 34.0% → 36.9% ±0.6 | 36.2% → 40.0% ±0.6 |
| Fast | 14,820 | 26.9% | 44.5% → 68.0% ±0.8 | 45.0% → 69.0% ±0.7 |
| Turbo | 10,140 | 27.4% | 43.1% → 62.1% ±0.9 | 43.7% → 63.0% ±0.9 |
| Slow | 4,600 | 36.2% | 51.4% → 62.2% ±1.4 | 52.7% → 64.8% ±1.4 |
| All | 56,560 | 23.7% | 39.8% → 51.6% ±0.4 | 41.2% → 53.7% ±0.4 |

- 10 Hz fading at Normal speed: 1,394 → 1,561 of 5,600 (Deep 1,599 → 1,796).
- Wrong messages: Normal mode 5 → 1 (of 29,200 decoded), Deep 11 → 5 (of 30,391); original 0 of 13,416. Neither is now told apart from the original (two-sided test: 100% and 33.2% chance of luck). Noise-only sets: 0 for all three.
- Crowded time per file, original / Normal mode / Deep: Normal speed 0.246 / 0.502 (2.04×) / 1.083 s (4.40×); Fast 0.215 / 0.339 (1.58×) / 0.431 s (2.00×); Turbo 0.121 / 0.170 (1.40×) / 0.224 s (1.85×); Slow 0.721 / 1.133 (1.57×) / 1.545 s (2.14×). Normal speed in Normal mode is 2.04 times the original, over the results page's limit of 2 times. All measured with callsign hints off.

### Harsher test audio: drift and clock offsets (2026-11-21) [S86]

**Question (Rob):** are the gains over the original an artefact of clean computer-made audio?

**Real-world sizes, researched.** Drift: WSJT-X's FT8 decoder has no drift correction; a WSJT-X developer put the harmless limit at about half a tone spacing per transmission, and a reply gave about 3 Hz over 12.6 s (0.24 Hz/s) as still fine (wsjt-devel, 2018); LogLab tested 0.5 Hz/s [S75]. Clock offset (DT): operator guides call ±1 s fine and adjust a clock beyond 1 s; most stations sit at +0.2 to +0.6 s; no published distribution found. Sound-card clock error, typically 50 to 100 ppm (baudline): at 100 ppm a 1,500 Hz tone moves 0.15 Hz and a 15 s cycle stretches 1.5 ms (my arithmetic), well inside the fit, so not modelled.

**Generator** (`scorecard\synth_gen.cpp`, git-excluded): `drift=<Hz/s>` gives each signal a steady drift at a random rate within ± that, centred on mid-frame; `clock=<s>` moves each signal's start by a random amount within ± that (a frame starting before the file loses its first samples). Both draw from their own random stream: `ecrowd3` and `ffade` remade byte for byte identical, truth files included. Check: 0 dB, no drift 40 of 40 decoded, 0.25 Hz/s 40 of 40, 2 Hz/s 16 of 40.

**Sets.** The 12 flat, 1 Hz fading and crowded sets of every speed (`fflat ffade crowd60 bflat bfade bcrowd cflat cfade ccrowd eflat efade ecrowd`, settings confirmed by remaking each truth file), remade from the same seeds with drift 0.25 Hz/s (`_d`), clock ±1 s (`_c`, start times -0.99 to +1.78 s) and both (`_dc`): same frames, frequencies and noise, only drift and timing differ. Normal mode; the base sets reproduce [S85]'s counts exactly.

**Labels.** Original test audio: the 12 base sets above, made 2026-11-19 and 2026-11-20, steady frequencies, start times 0 to 0.8 s, plain random noise. New audio (made 2026-11-21): the same sets remade from the same seeds with one or both changes added: drift (`_d`), clock off (`_c`), drift + clock off (`_dc`).

**Messages decoded, totals of the three sets per speed** (original JS8Core `cba17f3` / ours before the start-time fix `2428ff6` / ours now `4f21eb5`):

| Speed (signals sent per column) | Original test audio | New audio: original + drift | New audio: original + clock off | New audio: original + drift + clock off |
|---|---|---|---|---|
| Normal (5,000) | 1,569 / 2,209 / 2,356 | 1,494 / 2,003 / 2,139 | 1,537 / 2,165 / 2,345 | 1,451 / 1,964 / 2,128 |
| Fast (6,960) | 2,331 / 3,368 / 4,838 | 2,231 / 3,284 / 4,758 | 2,061 / 3,114 / 4,697 | 2,012 / 3,046 / 4,623 |
| Turbo (5,520) | 1,743 / 2,581 / 3,522 | 1,721 / 2,552 / 3,552 | 1,251 / 1,930 / 3,062 | 1,229 / 1,916 / 3,030 |
| Slow (3,400) | 1,462 / 1,969 / 2,397 | 587 / 857 / 1,064 | 1,433 / 1,960 / 2,427 | 592 / 813 / 1,009 |

- **The gains over the original hold on harsher audio, and mostly grow.** `4f21eb5` against the original, original test audio → new audio: original + drift + clock off: Normal speed 1.50 → 1.47 times, Fast 2.08 → 2.30, Turbo 2.02 → 2.47, Slow 1.64 → 1.70.
- **New audio: original + clock off hurts the original most at Turbo** (-28%) and Fast (-12%); `4f21eb5` loses 13% and 3%. On new audio: original + clock off, the start-time fix gains over `2428ff6`: Normal speed +8.3%, Fast +51%, Turbo +59%, Slow +24%.
- **New audio: original + drift hurts Slow badly, every decoder:** the original -60%, `4f21eb5` -56%. A Slow frame lasts 25.3 s, so 0.25 Hz/s moves the tones up to 6.3 Hz across it, two Slow tone spacings (3.125 Hz). At Normal speed the same rate costs 9% (`4f21eb5`), at Fast and Turbo almost nothing (shorter frames, wider tones). Drift following (lead 9 [S75]) now has a measured target: Slow speed.
- Wrong messages over the 48 sets: original 0 of 24,704 decoded, `2428ff6` 7 of 35,738 (0.020%), `4f21eb5` 4 of 47,951 (0.008%), at the chance level.
- Not covered: drift that wanders rather than runs steadily; real band noise and interference; real recordings.

## 11. Live KiwiSDR side-by-side test (2026-11-21)

**What it is.** Receive-only real band audio, at Rob's request (2026-11-21). A public KiwiSDR receiver sends USB audio, 0 to 3000 Hz above the dial, converted to exactly 12,000 samples per second. The same audio goes at the same moment to two engines: the original JS8Core `cba17f3`, and ours `4f21eb5` in Normal decoding mode (Deep off). Both decode all four speeds over 200 to 2500 Hz, the band both engines ship with. A web page shows both decoders' results side by side, frame by frame. Tool files (not committed): `scorecard\live\server.py`, `index.html`, `js8live.cpp`, plus offline checks `feedtest.py`, `feedtest2.py`, `dumpcheck.py` [S87].

**Callsign hints.** Our engine collects up to 16 heard callsigns as decoding hints on every decode pass (`src\engine\engine.cpp`, `hints_.fill`), with no setting to turn it off. The original has no hints. The first results below (15:49 to 15:55 UTC) ran ours with hints off, through a test-copy switch `JS8_NOHINTS`. From 16:01 UTC, at Rob's decision, ours runs as shipped, with hints on, as Easy JS8 runs it.

**Checks before live use.**
- Reference file `scorecard\wav0\A_2_9.wav` through both live programs: 9 frames each, the same frames.
- Computer-made Fast, Turbo and Slow files (`bflat\S-15_0`, `cflat\S-12_0`, `eflat\S-18_0`) through both: every speed decodes in both programs.

**Problems found and fixed in the test tool.**
- kiwiclient v1.11 (master, downloaded 2026-11-21) asks for the websocket address `/<time>/SND`. KiwiSDR v1.902 answers that address with silence, then drops the connection after 10 s. The Kiwi's own web page uses `/ws/kiwi/<time>/SND` (from its `kiwisdr.min.js`), and with that address audio flows. Changed in the container copy of `kiwi/client.py` only.
- One KiwiSDR (Chester, UK) reported 11,998.902 samples per second, another (Warrenton, VA) 12,000. kiwiclient's own resampler module gives an exact 12,000 output. The plain `samplerate` package would round the ratio, about 0.14% off on 20.25 kHz Kiwis.
- KiwiSDRs drop a second connection from the same address with "too busy". A leftover kiwirecorder process caused this twice; the server now stops its child processes when stopped.
- Stations reached through kiwisdr.com's proxy (`*.proxy.kiwisdr.com`) time out from this network: 410 of the 841 listed stations, and 8 of 8 tested (2026-11-21 16:50 UTC) gave no answer in 6 to 8 s. W4KEL (`71.51.165.29:8073`) accepted the connection but sent no audio for 4 minutes with no reason given; its status page showed 4 of 4 users at the time.
- Connection status (2026-11-21 16:57 UTC). Before this the page showed only **Connecting…** for both failures above. Now the server reads the station's `/status` page before connecting (0.1 s on a working station, 8 s limit), and the top bar names the failure: **Can't reach station: no answer in 10 s (try N)**, **Station full: X of Y users**, **Connected, no audio for N s. Station may be full: pick another** (after 30 s), plus the earlier busy, password and time-limit messages. Proxy stations carry an **unreachable from here** tag in the station list. Checked on the page with a proxy station and Carleton Place, and offline with a fake silent station and a fake full station.
- Station list shows only stations that answer (2026-11-21 17:17 UTC, Rob's request). When the list loads (then every 10 minutes) the server reads each station's `/status` page, 6 s limit, 60 at a time, and drops proxy stations and any that do not answer; user counts come from that check. First run: 423 of 841 answered, 384 with a free channel, 9 s. Spot check: 8 of 8 randomly picked listed stations with a free channel sent 5 s of audio at 7.078 MHz. Not caught: a station that answers the check, then refuses the audio connection (W4KEL, 17:09 UTC: 3 of 4 users, then "Too busy now").
- Audio clips of frames ours misses (from 2026-11-21 17:47 UTC, Rob's request). First such frame, before clips existed: 17:40:15 UTC, KA1GXR Ashland MA, 7.078 MHz, Normal, `NV8P: KE2DMC HEARTBEAT SNR +01` at 800.0 Hz, -10 dB, decoded by the original only; a +19 dB signal sat at 795.9 Hz in the same period (4 Hz away, tones are 6.25 Hz apart). Its audio was not kept. The server now keeps the last 60 s of audio in memory; when a frame is settled as "only original" (8 s after the decode), it saves the audio from 10 s before that frame's period to the save moment (about 35 s for Normal, 0.8 MB) to `scorecard\live\results\clips\<period UTC>_<speed>_<Hz>_<station>_<dial>.bin`, with a `.json` beside it (station, text, frame, original's SNR, DT and frequency). Only-ours frames and both-decoded frames are not saved. Replay: `scorecard\live\replayclip.py <clip> /opt/js8live_orig|/opt/js8live_ours` plays it at real speed (clip length + about 15 s). Checks: fake rows saved one clip, for the only-original frame only; a known 15 s test file (`rn_flat\S-06_0.wav`, 4 frames) made into a clip gave 4 of 4 in both decoders on replay.
- Favorite stations (2026-11-21 18:26 UTC, Rob's request): a star per station in the station list, saved on this PC in `scorecard\live\results\favorites.json`; favorites sort first, a **Favorites only** box filters to them, and a favorite that does not answer stays in the list, greyed, tagged **not answering now**, and cannot be picked. Checked on the page (star, reload, filter, not-answering favorite, removal); test favorites removed afterwards.
- Third decoder: JS8Call-improved release v3.0.3 (2026-11-21 20:12 UTC, Rob's request) [S90]. Release tag `v3.0.3`, commit `4c592bd`, build file version 3.0.3, fetched into the js8live machine (`/src/v303`). Live program `scorecard\live\js8live_v303.cpp`: the decoding calls and settings of `scorecard\desk_ref.cpp` (200 to 2500 Hz, one transmit period per call), one process per speed, plus JS8Core's varicode for frame text. v3.0.3's decoder has no callsign hints and no depth setting: its `JS8_Mode/JS8.cpp` notes say the OSD decoder is no longer used and depth is fixed at 2, and its parameter block (`JS8_Include/commons.h`) has no depth field, so there is no deeper mode to select. The server hands it each period's audio once the period has ended (the other two decode as audio arrives, Normal about 13.7 s into the period). Checks: 60 of 60 test files (Normal, Turbo, Slow at -18 and -21 dB) give the same frames as the saved v3.0.3 test-set run; one known file per speed through the server's period cutting gives 4 of 4 at every speed in the right period; live time offsets match the original's within 0.07 s. Counts reset to zero at 20:12:33 UTC (Rob's decision): a `reset` line in `results\live.jsonl`; the 436 frames before it stay in the file, uncounted. The page shows three columns and two rows of boxes (ours vs original, ours vs v3.0.3); audio clips are now saved when the original or v3.0.3 decodes a frame ours misses. First 5 minutes, KiwiSDR Roseburg OR, 7.078 MHz: 8 frames; original 8, v3.0.3 6, ours 8. v3.0.3's two misses: 493.8 Hz, 6.7 Hz from a +2 dB signal; 751.6 Hz at -21 dB.
- Hosted on the VPS (2026-11-21 20:28 UTC, Rob's request): https://floople.ca/js8core-testing/, no password. Files in `/home/w3bguru/js8live` (decoder programs copied from the js8live machine, same Ubuntu 24.04.5; kiwiclient with the websocket-address change; server, page, saved counts and favorites). systemd service `js8live` (127.0.0.1:8090, restarts itself); Apache passes `/js8core-testing/` to it from `floople.ca-ssl.conf`. Install script `~/js8live/deploy/install.sh` (packages libqt6core6t64, libfftw3-single3, python3-numpy, libsamplerate0, python3-cffi-backend; proxy_http; config backed up first). Checked: page 200, all three decoders run all four speeds, about 350 MB memory. The PC copy keeps running separately with its own counts. Relay stations from the VPS: the kiwisdr.com relay accepts connections there (it does not from Rob's PC), but of 402 relay stations only 60 answered their status page (60 at a time, 6 s limit); one at a time, 12 of 12 timed out. The station list still skips relay stations, so the VPS lists 416 of 835. An earlier statement of about 830 reachable from the VPS was wrong: it came from a connection test to the relay only.
- v3.0.3 stopped on the VPS at 22:51:06 UTC (2026-11-21): the server part that hands v3.0.3 each finished period (`v303_feeder`) hit `IndexError: list index out of range` when a gap in the station's audio (sdr.hfunderground.com drops about every 20 min 20 s, logged as "audio gap: time reference reset") covered a whole period. One loop fed all four speeds, so all four stopped; the four decoder programs kept running with no audio. 228 frames after that counted as v3.0.3 misses (v3.0.3 0 of 228; original JS8Core 200, ours 227). Fixed 23:40 UTC: a period with no audio is skipped and logged, and an error on one speed no longer stops the others.
- Since 23:43 UTC (2026-11-21, Rob's request) a miss counts only when the decoder was running. Every finished decode pass is recorded with its speed and period (original JS8Core and ours: period taken from the pass start time with the same rule the decodes use, measured passes 13.5–13.7 s into Normal, 8.5–8.7 s Fast, 3.9–5.1 s Turbo (two per period), 26.2–26.4 s Slow; v3.0.3: period reported by the program, 0.1–0.4 s after the period ends). When a frame settles (8 s), the decoders that decoded it or finished a pass over its period are saved with it. In each pair (ours vs original JS8Core, ours vs v3.0.3) a frame counts only when both were checked; others go to a new "Not checked (decoder not running)" box, and the decode list shows "not running: not checked". A red line under the status names any decoder speed with no finished pass for over two periods while audio arrives. Tested on the VPS by stopping v3.0.3 Normal at 23:41:25: the red line read "v3.0.3 Normal: no decode pass for 85 s", 2 frames went to Not checked for ours vs v3.0.3, ours vs original JS8Core unchanged. Counts reset to zero on both copies (reset lines 23:43:08 PC, 23:43:40 VPS). The first period after connecting is always Not checked for v3.0.3: it decodes whole periods only and does not get the part before the connection.
- PC copy, 23:43 UTC: station 72.172.110.98 port 8175 ("0-30 MHz SDR | Alberta") drops the connection about every 25 s with "Too busy now. Reconnecting after 15 seconds". With that, the three decoders do not get the same audio (v3.0.3 gets the stretch pieced together, original JS8Core and ours get it with gaps), and clips saved there are not real misses of ours.
- Timestamp fault on late audio (found 2026-11-22 00:15 UTC, VPS, station kk6pr.ddns.net port 8077, KK6PR Crooked River Ranch OR). The server took any block arriving more than 1 s later than its clock expected as a dropout and started a new time reference. At 00:09:34 (1.1 s late) and 00:09:53 (2.5 s late) the station's audio was only delayed and then arrived in a burst; the new reference followed the burst, so the burst's blocks were stamped 0–5 ms apart instead of 100 ms (seen in the saved clips). After that, original JS8Core and ours decoded with DT 2.3–2.6 s and their decodes and decode passes were filed one period early, while v3.0.3 (cut by the same stamps) kept DT about 0.3. The same transmission then showed as two rows, e.g. N7JFF: KE2DMC 1400 Hz Normal (ours 00:10:00 DT 2.6; v3.0.3 00:10:15 DT 0.2) and WD4KAV @HB 744 Hz Fast (original JS8Core and ours 00:09:50 DT 2.3; v3.0.3 00:10:00 DT -0.1), and frames were wrongly marked "not running: not checked". W3HFU's 13 dropouts in the 6 h before were real dropouts (clip at 23:11:26 shows normal 70–100 ms steps). Fixed 00:17 UTC: a new time reference starts only when audio stays late for 3 s; audio that catches up keeps the old reference (logged "audio arrived late … then caught up"). Simulated: a 2.5 s late burst gives 0 irregular steps (old code: 26, a 2.6 s jump then 0 ms steps, the same pattern as the clips); a real 15 s dropout restarts after 3 s, with the 3 s of blocks before that stamped 14.7 s early. VPS counts since 23:43 UTC include about 1 minute of these kk6pr rows (16 frames in n/a for ours vs v3.0.3).
- Stations dropping the test 10 s after connecting ("Too busy now", then a retry every 15 s): KiwiSDR source (jks-prv/Beagle_SDR_GPS, public version 1.711, `support/stats.cpp`): 10 s after a connection (EXT_API_DECISION_SECS) the station counts web files it served to that address; fewer than 3 means a "non-Kiwi app", and when the app connections exceed the owner's limit (`ext_api_nchans`) it sends `too_busy` and drops it. kiwirecorder loads no web page, so the test is an app; it opens one audio connection only (`--nc`, no `--wf`; the page's waterfall is computed from that audio). Stations that dropped us showed `ext_api=0` or `1` on their status page (72.172.110.98 Alberta 0, 99.158.143.182 0, ciw321.cfars.ca 1); stations that worked showed 3–8. The stations run KiwiSDR 1.902, whose `ext_api` status field is not in the public source, so its meaning (the owner's app limit) is inferred: 194 of 429 stations show 4 (looks like a default), every 0 dropped us. Of 429 stations checked from the VPS 2026-11-22 00:45 UTC: ext_api 0: 82, 1: 38, 2: 36, 3 or more: 262, no answer: 11. Since 00:56 UTC (Rob's request) stations with ext_api 0 or 1 are left out of the list (VPS: 121 of 428; PC: 125 of 430); a favorite among them shows greyed with "allows N app connections: drops this test". A station with a higher limit can still drop us when other apps fill it; the status page shows the limit only, not the use.
- v3.0.3 "not running: not checked" right after a connect (e.g. VE6JY Lamont, 00:31:00 Fast, KK7POP decoded by original JS8Core and ours): the server's v3.0.3 feeder skipped any period whose start it had not heard, while original JS8Core and ours decode whatever audio they have at each period's end. The skip was in the feeder, not a limit of the v3.0.3 decoder. Since 01:03 UTC 2026-11-22 each block is placed at its own time in the period and the seconds without audio (before the connect, or in a gap) are silent; a short period is logged ("period 01:03:15 has 9.7 of 15 s of audio, rest silent"). Checked on the VPS (W9XA Batavia IL): after a reconnect at 01:03:20, v3.0.3 got the partial Turbo (3.7 of 6 s), Normal and Slow (9.7 s) periods and finished passes for them; the 01:03:15 Normal frame counted as checked (v3.0.3 did not decode KC6ZTT: W7SUA), n/a stayed at 1.
- Audit of the three decoders in the live test: v3.0.3 misses stations that overlap a stronger one, from a bug in v3.0.3's own signal subtraction (2026-11-22, Rob's question: "3.0.3 seems to be missing more than I think it should be") [S91].
  - Live counts, frames all three decoders were checked on (VPS 23:43 to 01:12 UTC, 259 frames; PC 23:44 to 00:43 UTC, 47 frames): the original JS8Core decoded 23 frames v3.0.3 missed; v3.0.3 decoded 8 the original JS8Core missed. Two-sided odds of a 23-to-8 split by chance: 1.1%. On the real-traffic sets (section 12) the two are level: v3.0.3 41.9%, original JS8Core 40.5% of 268,800 messages.
  - Same audio, no live feed: the saved audio `/tmp/live_dump.bin` in the js8live machine (2026-11-21 15:51:07 to 16:01:01 UTC, 594 s, the Warrenton VA 7.078 MHz connection of the first results below), cut into 39 Normal periods, each decoded as one 15 s file: original JS8Core (`bin\dec-orig`) 41 frames, v3.0.3 (`bin\dec-v303`) 39; 2 only the original JS8Core decoded, 0 only v3.0.3.
  - The 2 frames, period 15:55:30 UTC, all answers to K9JVA's heartbeat: `N3DNA: K9JVA HEARTBEAT SNR -21` at 794.75 Hz, +4 dB, DT -0.07 s, under `K4KUS: K9JVA HEARTBEAT SNR +08` at 795.88 Hz, +8 dB (v3.0.3 +9), DT 0.94 s (same frequency, 1 s apart in time); and `KE8SNO: K9JVA HEARTBEAT SNR +06` at 751.0 Hz, -9 dB. The original JS8Core decoded 7 frames in that period, v3.0.3 5 (K4KUS and four others).
  - Ruled out. Time stamps on the audio blocks: over the 594 s the stamps drift 14 ms in total and the largest step error is 3 ms. v3.0.3's own switches, each alone, same 5 frames: `JS8_SOFT_COMBINING=0`, `JS8_LDPC_FEEDBACK=0`, `JS8_LLR_ERASURE_THRESH=0`, `JS8_DISABLE_FREQ_TRACKING=1`, `JS8_DISABLE_TIMING_TRACKING=1`. Decode timing: the desktop program decodes a Normal period twice, once 12.64 s of it is in and again 1.5 s later (`JS8_UI/mainwindow.cpp`, `decodeEnqueueReadyExperiment`); those two decodes one after the other in one process give 39 frames, the same as one full-period decode. Search band: the desktop default is 500 to 2500 Hz (`JS8_UI/WideGraph.cpp`: filter on, centre 1500, width 2000); the test gives all three decoders 200 to 2500 Hz.
  - Cause. `JS8_Mode/JS8.cpp` lines 2355 to 2356 of v3.0.3 shift the subtraction filter with `std::rotate(filter.begin(), filter.begin() + NFILT / 2, filter.begin() + NFILT + 1)`: only inside its first 1,401 elements (NFILT 1400). The taps for time lags -700 to -1 samples land at +701 to +1400 instead of at the end of the array, 1,401 samples (117 ms) from their place, so a decoded signal is only partly removed. The original JS8Core places them at the end (`build_subtraction_filter` in `src\decoder\legacy_decoder.cpp`, there since the first commit `587e222`, with a comment naming this fault). A test copy of v3.0.3 with that one call changed to rotate the whole array: 41 frames, the same frames as the original JS8Core, all 7 in the 15:55:30 period.
  - The JS8Call-improved team already fixed it: commit `691bdb4` "Fix and validate JS8 signal subtraction" (2026-09-17), in their `master` branch through pull request 372 (merged 2026-10-09). It builds the filter with the negative lags at the end of the array ("matching the original Fortran layout", their comment) and also skips a subtraction that would not lower the decoded signal's matched-correlation power. v3.0.3 (2026-07-13) is still their latest release; `master` has 15 commits to `JS8.cpp` after it. That commit applied to the v3.0.3 source (`git apply`, 7 of 7 hunks): 41 frames on the recording, the same frames as the one-call test copy and as the original JS8Core. No bug report was sent (Rob: "Post nothing").
  - Live test changed, Rob's decision (2026-11-22): the v3.0.3 column now runs v3.0.3 with commit `691bdb4` applied, labelled **v3.0.3 (bug fixed)**, with a note on the page. Source `/src/v303fix` in the js8live machine (copy of `/src/v303` plus `scorecard\live\v303-fix-691bdb4.diff`), program `js8live_v303fix` built from the unchanged `scorecard\live\js8live_v303.cpp` (17 s); the released build stays beside it as `js8live_v303`. Check on both machines, period 15:55:30 through the live programs: released 5 frames, fixed 7. Counts reset to zero: PC 01:45:51 UTC, VPS 01:47:29 UTC. The README and results-page tables stay on v3.0.3 exactly as released (Rob: "test as 3.0.3 is for users today"); the fixed copy was not run on the real-traffic sets. README carries a note and the live test address.
  - Not checked: the original Fortran filter layout (taken from the team's comment only); how much the fix changes v3.0.3 on live audio beyond the 594 s recording (the reset counts will show it).
- Password on the live page's controls (2026-11-22 01:47 UTC, Rob's request, before the page address went into the README). The four controls that change the test (**Connect / retune**, **Stop**, **Apply** time correction, the favorite stars; the page's only POST requests) need a password; watching needs none. The page asks once and keeps it in that browser; `server.py` checks it against `scorecard\live\control.pass` (salt and PBKDF2-SHA256 hash, 200,000 rounds, written by `scorecard\live\setpass.py`; no file = controls open) and refuses every password for 2 s after a wrong one. Checked on the PC copy and on https://floople.ca/js8core-testing/: no password 401, wrong password 401, right password 200, **Stop** without password 401, page and decode data 200, `control.pass` over the web 404; on the page, a wrong password shows "Wrong password. Nothing was changed.", the right one is asked once and the next click sends no prompt.
- A frame from a period with a gap in the station's audio counts for no decoder (2026-11-22 02:05 UTC, Rob's decision).
  - Found: 16 minutes after the 01:47 reset the VPS scoreboard read ours 7, original JS8Core 0, v3.0.3 (bug fixed) 0. The station (K2RH, `sdr.k2rh.radio:8072`, New Jersey) had dropped the connection 36 times in those 16 minutes ("Too busy now", a retry 15 s later); the page received 3,610 samples per second instead of 12,000, and a Normal period held about 9 of its 15 s. Ours decoded 7 frames from such periods (for example 01:59:30 UTC, `KU4B: AC2T HEARTBEAT SNR +01` at 649 Hz, -16 dB); the other two decoded none. All three got the same damaged audio, but a frame with part of its audio missing is not a fair test of any decoder.
  - Rule: the server records the seconds of audio heard in every finished period (in `v303_feeder`, the measure behind its "has 8.6 of 15 s of audio" log line). When a frame settles (8 s), a period short of audio by more than 0.5 s, or one whose end was never heard, marks the frame `gap` (saved with the frame). A gapped frame is left out of the per-speed table, goes to the n/a box of both pairs, is greyed in the decode list with "audio gap: not counted", gets the plain colour on the waterfall, and no audio clip is saved for it. The period a connection starts in is always gapped.
  - Checks: 5 made-up frames (gapped period, full period, period end never heard, not yet settled, full period that ours missed) gave the expected per-speed counts and both pairs. Live, VPS on W3HFU Westminster MD (`sdr.hfunderground.com:8074`) from 02:06:31 UTC: the connect period 02:06:30 (12.6 of 15 s) had 4 frames, all n/a; periods from 02:06:45 count; by 02:08 UTC original JS8Core 7, v3.0.3 (bug fixed) 6, ours 7 frames at 11,990 samples per second, all three decoding the same heartbeats.
  - Counts reset to zero on the VPS at 02:05 UTC (the 7 K2RH frames are left in the file, uncounted). PC copy restarted with the rule at 02:05:40 UTC. Tool files: `scorecard\live\server.py`, `patch_page_gap.py` (page change, run on both pages).
  - Downside: a frame that ended before the gap in its own period is left out too.
- The engine decodes a frame once it is in, before its period ends: Normal-speed decodes arrived 13.7 s into their own 15 s period. The page first filed them one period early (15 s early in the list and on the waterfall). Fixed 2026-11-21 16:10 UTC: the period is the one in which the frame ended (start delay + 79 symbols), allowing 1 s early and up to one period late. UTC times in the first-results table below are period labels from before the fix; frame counts are unaffected.

**Page (2026-11-21, wide-screen version).** Top bar with audio status and an **SDR settings** drop-down (station, frequency, connection details); progress strip (each speed's current period, and each decoder's last decode pass: frames found, how long ago, how long it took); scoreboard on the left; waterfall of the same audio (0 to 3000 Hz, 2.93 Hz per column, 4 rows a second, last 75 s) with a box around each decoded signal, coloured by which decoder got it; one line per decode, original and ours side by side. Scoreboard boxes: only ours, only original, total frames (decoded by either), and each "only" count as a percent of total frames.

**Saved results (from 2026-11-21 16:28 UTC).** Every decode is written as it arrives to `scorecard\live\results\live.jsonl` on this PC's disk (one line per session start, Stop, or frame update; last line per frame wins). On start, the server reads it back, shows the same scoreboard, and reconnects to the last station and dial unless Stop was the last action. The first 50 frames were copied in from the running server. Restart check: 51 frames before a deliberate restart, 51 after, reconnected by itself; each restart misses about 7 s of audio, equally for both decoders. From 16:40 UTC the scoreboard is one running total over every station and frequency (Rob's decision); the decode list marks each station change with a line naming the station.

**First results.** KiwiSDR at Warrenton, VA (`kiwisdr.k1ra.us:8075`), dial 7.078 MHz USB, Saturday 2026-11-21 from 15:49 UTC. Only Normal-speed traffic was heard. "Frames" are single transmission periods of one station; with no record of what was sent, the base is frames decoded by either decoder.

| Period (UTC) | Frames decoded by either | Original | Ours | Both | Only original | Only ours |
|---|---|---|---|---|---|---|
| 15:49 to 15:50 (first connection) | 10 | 9 (90%) | 10 (100%) | 9 | 0 | 1 (VE2OXQ at -28 dB) |
| 15:51 to 15:55 (second connection) | 25 | 25 (100%) | 25 (100%) | 25 | 0 | 0 |
| Total | 35 | 34 (97%) | 35 (100%) | 34 | 0 | 1 |

- Median time offset (DT) of decodes: -0.26 s, so no time correction was needed.
- On 20 m (14.078 MHz) from Chester, UK, 47 s of audio held no decodable JS8 in either decoder at any of 8 one-second start shifts. The spectrum showed one steady carrier at 1983 Hz and one 65 Hz-wide signal at 2360 to 2420 Hz.
- Too few frames to compare the decoders yet: one extra frame in 35.

## 12. Real-traffic test audio (2026-11-21) [S88]

**Question (Rob):** the earlier test audio is random 12-character frames on the sets our settings were chosen on, so it cannot show whether the decoder is tuned to the test data. Make new audio from real-style JS8 traffic, never used to choose a setting, and run the same test at every speed.

**Audio.** Generator `scorecard\real_gen.cpp` (git-excluded). One list of 700 messages, 100 each of 7 kinds, built into frames by JS8's own message builder (`build_message_frames`), all text in capitals:

| Kind | Example from the list | Frames per message (same at every speed) |
|---|---|---|
| Heartbeat | `VA3OSO: @HB HEARTBEAT FN03` | 1 |
| CQ | `VA3OSO: CQ CQ CQ FN03` | 1 |
| Contact reply | `OH2ABC: KC2LMN GRID?`, `CE3ABC: VU2XYZ SNR -12` | 1 to 2 (2 for abroad callsigns) |
| Directed short text | `G4DEF/P: W7RT QRZ? AGN PSE` | 2 to 4 |
| Relay | `KD9QRS: W1AW>AA5B PSE QSL MY SIGNAL REPORT` | 3 to 6 |
| Ragchew | `KH6ABC: N0XYZ NICE TO MEET YOU. RIG HERE IS AN IC7300 AT 20 WATTS ...` | 5 to 7 |
| Weather report | `N0XYZ: @ALLCALL WX DENVER SUNNY 12C WIND SW 14 KMH` | 3 to 5 |

- 40 stations from 7 regions (North America, Europe, Asia, Oceania, South America, Africa, Pacific), including short (`W1A`), portable (`G4DEF/P`) and abroad (`VE3/G4XYZ`) callsigns. First message `CQ CQ CQ FN03` from VA3OSO, last `@ALLCALL THE WEATHER WAS GREAT IN TORONTO TODAY, BTU`.
- The same list in the same order at every speed. Normal speed packs free text with the huffman/dictionary packer and Fast, Turbo and Slow with the fast dictionary packer, as JS8 does, so frame counts per level differ slightly: Normal 1,913, Fast, Turbo and Slow 1,904.
- A message of n frames goes out in n cycles in a row, at one frequency and one start time. 8 levels, -6 to -27 dB in 3 dB steps, at every speed. New seed 2101 for every set.
- 48 sets, folders `scorecard\r<speed>_<kind><variant>`: speed `n` Normal, `f` Fast, `t` Turbo, `s` Slow; kind `flat` (no fading, 4 signals per file), `fade` (ITU 1 Hz / 2 ms, 4 per file), `crowd` (Normal and Slow 60 per file, Fast 37, Turbo 19, the counts of the earlier crowded sets); variant none, `_d` (drift up to 0.25 Hz/s), `_c` (clock off up to 1 s), `_dc` (both). 44.7 GB.
- Crowded sets: 1% to 8% of frames (Turbo 1.3%, Fast 4.2%, Normal 6.9%, Slow 7.5%) are exact copies of another frame in the same file (two stations sending the same text line in the same cycle); a copy counts once.

**Decoders.** Original JS8Core `cba17f3` (`scorecard\bin\dec-orig`) and ours `4f21eb5` (built from `095adee`, same decoder code), Normal mode, callsign hints off in both. Checked first at -10 dB: both decoded 1,911 of 1,911 frames, 0 wrong.

**Scoring.** Frame: decoded in its file. Whole message: every frame of the message decoded. Wrong: a decoded frame that was not sent. Script `scorecard\.real_dec.py` saves every decoded frame to `scorecard\real_out\`; `.real_count.py`, `.real_sum.py` and `.real_level.py` count.

**Results, all 8 levels; each row adds the no-fading, fading and crowded sets of one speed:**

| Speed and audio | Frames sent | Original: frames | Ours: frames | Frame gain | Original: whole messages (of 16,800) | Ours: whole messages | Message gain | Wrong, original / ours |
|---|---|---|---|---|---|---|---|---|
| Normal, plain | 44,816 | 55.2% ±0.5 (24,756) | 60.8% ±0.5 (27,243) | +10.0% | 51.9% ±0.8 (8,715) | 57.7% ±0.7 (9,696) | +11.3% | 0 / 0 |
| Normal, + drift | 44,816 | 54.4% ±0.5 (24,397) | 59.5% ±0.5 (26,678) | +9.3% | 51.1% ±0.8 (8,578) | 56.5% ±0.7 (9,499) | +10.7% | 0 / 0 |
| Normal, + clock off | 44,816 | 54.9% ±0.5 (24,625) | 60.7% ±0.5 (27,215) | +10.5% | 51.6% ±0.8 (8,666) | 57.8% ±0.7 (9,718) | +12.1% | 0 / 0 |
| Normal, + drift + clock off | 44,816 | 54.2% ±0.5 (24,279) | 59.4% ±0.5 (26,642) | +9.7% | 50.5% ±0.8 (8,491) | 56.5% ±0.7 (9,488) | +11.7% | 0 / 1 |
| Fast, plain | 44,984 | 42.9% ±0.5 (19,297) | 52.2% ±0.5 (23,474) | +21.6% | 38.5% ±0.7 (6,461) | 48.7% ±0.8 (8,174) | +26.5% | 0 / 0 |
| Fast, + drift | 44,984 | 42.8% ±0.5 (19,241) | 52.0% ±0.5 (23,388) | +21.6% | 38.2% ±0.7 (6,420) | 48.5% ±0.8 (8,154) | +27.0% | 0 / 1 |
| Fast, + clock off | 44,984 | 41.2% ±0.5 (18,540) | 51.7% ±0.5 (23,269) | +25.5% | 36.4% ±0.7 (6,118) | 48.4% ±0.8 (8,138) | +33.0% | 0 / 0 |
| Fast, + drift + clock off | 44,984 | 41.3% ±0.5 (18,594) | 51.4% ±0.5 (23,115) | +24.3% | 36.7% ±0.7 (6,164) | 47.8% ±0.8 (8,038) | +30.4% | 0 / 2 |
| Turbo, plain | 45,432 | 28.5% ±0.4 (12,958) | 37.4% ±0.4 (17,012) | +31.3% | 24.0% ±0.6 (4,031) | 33.9% ±0.7 (5,690) | +41.2% | 0 / 0 |
| Turbo, + drift | 45,432 | 28.5% ±0.4 (12,963) | 37.2% ±0.4 (16,915) | +30.5% | 24.2% ±0.6 (4,059) | 33.7% ±0.7 (5,658) | +39.4% | 0 / 1 |
| Turbo, + clock off | 45,432 | 23.5% ±0.4 (10,692) | 35.0% ±0.4 (15,916) | +48.9% | 18.8% ±0.6 (3,166) | 31.1% ±0.7 (5,224) | +65.0% | 0 / 0 |
| Turbo, + drift + clock off | 45,432 | 23.3% ±0.4 (10,578) | 34.9% ±0.4 (15,836) | +49.7% | 18.7% ±0.6 (3,147) | 31.0% ±0.7 (5,210) | +65.6% | 0 / 1 |
| Slow, plain | 44,488 | 68.3% ±0.4 (30,404) | 74.4% ±0.4 (33,100) | +8.9% | 65.4% ±0.7 (10,991) | 72.0% ±0.7 (12,094) | +10.0% | 0 / 2 |
| Slow, + drift | 44,488 | 43.4% ±0.5 (19,328) | 55.7% ±0.5 (24,779) | +28.2% | 38.0% ±0.7 (6,386) | 49.6% ±0.8 (8,331) | +30.5% | 0 / 2 |
| Slow, + clock off | 44,488 | 68.4% ±0.4 (30,410) | 74.6% ±0.4 (33,189) | +9.1% | 65.5% ±0.7 (11,012) | 72.1% ±0.7 (12,116) | +10.0% | 0 / 2 |
| Slow, + drift + clock off | 44,488 | 43.0% ±0.5 (19,151) | 55.6% ±0.5 (24,737) | +29.2% | 37.7% ±0.7 (6,339) | 49.6% ±0.8 (8,335) | +31.5% | 0 / 2 |
| **All 48 sets** | **718,880** | **44.5% (320,213)** | **53.2% (382,508)** | **+19.5%** | **40.5% of 268,800 (108,744)** | **49.7% (133,563)** | **+22.8%** | **0 / 14** |

Wrong: ours 14 of 382,508 decoded frames (0.0037%); original 0 of 320,213.

**The level range dilutes the gain.** Frames decoded per level, all 12 sets of a speed added (22,244 to 22,716 frames per level):

| Level (dB) | Normal: original → ours | Fast | Turbo | Slow |
|---|---|---|---|---|
| -6 | 99.6% → 99.9% | 97.8% → 99.8% | 87.5% → 98.1% | 85.4% → 93.8% |
| -9 | 99.2% → 99.8% | 96.1% → 99.6% | 74.6% → 94.4% | 85.4% → 93.5% |
| -12 | 98.2% → 99.6% | 85.7% → 98.3% | **42.7% → 77.1% (+80.6%)** | 82.6% → 91.4% |
| -15 | 88.6% → 98.0% | **51.9% → 86.4% (+66.4%)** | 2.9% → 19.4% | 81.5% → 89.8% |
| -18 | **51.0% → 74.3% (+45.6%)** | 5.0% → 30.5% | 0.0% → 0.1% | 68.6% → 82.3% |
| -21 | 1.1% → 9.3% | 0.0% → 0.0% | 0.0% → 0.0% | **42.0% → 59.0% (+40.7%)** |
| -24 | 0.0% → 0.0% | 0.0% → 0.0% | 0.0% → 0.0% | 1.0% → 10.9% |
| -27 | 0.0% → 0.0% | 0.0% → 0.0% | 0.0% → 0.0% | 0.0% → 0.0% |

- **The gains hold on audio never used to choose a setting.** At the level where each speed decodes about half, ours decodes 41% to 81% more frames than the original.
- The all-levels figures (+9% to +50%) are smaller only because the same 8 levels are used at every speed: at the strong levels both decode nearly everything, at the weak levels both decode nothing.
- Whole messages gain more than frames (Normal +11.3% vs +10.0%, Turbo +41.2% vs +31.3%): a message needs every frame, so a higher frame rate multiplies over its frames. Long messages gain most: at Turbo ragchews +69.8% (16.6% → 28.2% of 9,600), heartbeats +42.2% (25.6% → 36.3%).
- Slow at -6 to -15 dB stops at about 85% (original) and 94% (ours) because half of the Slow sets carry drift. Checked at -6 dB: plain Slow sets decode 99.7% to 100% in both; drift sets decode original 65.5% to 77.5%, ours 81.5% to 94.7% (no fading, fading, crowded). Drift costs Slow frames at every level (section 10, harsher test audio).
- Not covered: Deep mode; real recordings; callsign hints on.

**JS8Call-improved v3.0.3, the current desktop release, on the same 48 sets (run 2026-11-21) [S90].** Release tag `v3.0.3` (commit `4c592bd`, 2026-07-12; published 2026-07-13; build file version 3.0.3). Its `JS8_Mode/JS8.cpp` (2,913 lines) differs from the development commit `0130e04` tested first (4,275 lines; about 2,000 changed lines). Built as `scorecard\bin\dec-v303` from the same test program `scorecard\desk_ref.cpp` against the release source, with no changes. Checked: decodes at all four speeds with no errors (20 files each at -12 dB). Callsign hints off; 20 files per program start.

| Speed | Whole messages: original | v3.0.3 | Ours | v3.0.3 vs original | Ours vs v3.0.3 | Frames: original | v3.0.3 | Ours | Wrong, original / v3.0.3 / ours |
|---|---|---|---|---|---|---|---|---|---|
| Normal (67,200 messages, 179,264 frames) | 51.3% ±0.4 (34,450) | 52.4% ±0.4 (35,240) | 57.1% ±0.4 (38,401) | +2.3% | +9.0% | 54.7% (98,057) | 55.4% (99,329) | 60.1% (107,778) | 0 / 0 / 1 |
| Fast (67,200, 179,936) | 37.4% ±0.4 (25,163) | 38.0% ±0.4 (25,561) | 48.4% ±0.4 (32,504) | +1.6% | +27.2% | 42.1% (75,672) | 42.6% (76,589) | 51.8% (93,246) | 0 / 0 / 3 |
| Turbo (67,200, 181,728) | 21.4% ±0.3 (14,403) | 25.1% ±0.3 (16,872) | 32.4% ±0.4 (21,782) | +17.1% | +29.1% | 26.0% (47,191) | 29.5% (53,587) | 36.1% (65,679) | 0 / 0 / 2 |
| Slow (67,200, 177,952) | 51.7% ±0.4 (34,728) | 51.9% ±0.4 (34,863) | 60.8% ±0.4 (40,876) | +0.4% | +17.2% | 55.8% (99,293) | 55.9% (99,397) | 65.1% (115,805) | 0 / 0 / 8 |
| **All 48 sets** (268,800, 718,880) | **40.5% (108,744)** | **41.9% (112,536)** | **49.7% (133,563)** | **+3.5%** | **+18.7%** | **44.5% (320,213)** | **45.8% (328,902)** | **53.2% (382,508)** | **0 / 0 / 14** |

Frames at the level where each speed decodes about half, original / v3.0.3 / ours: Normal -18 dB 51.0% / 52.6% / 74.3% (ours +41.1% against v3.0.3); Fast -15 dB 51.9% / 54.6% / 86.4% (+58.2%); Turbo -12 dB 42.7% / 52.8% / 77.1% (+46.0%); Slow -21 dB 42.0% / 41.5% / 59.0% (+42.3%).

- **v3.0.3 is close to the original JS8Core decoder** at Normal, Fast and Slow (whole messages +0.4% to +2.3%), and better at Turbo (+17.1%; +43.6% and +51.6% on Turbo fading with clock off). Ours receives more whole messages than v3.0.3 in all 48 rows of `scorecard\real_out\sum_v303.txt` (12 audio rows per speed): +2.8% to +54.7%.
- **Where v3.0.3 is below the original:** Fast crowded plain and with drift (-1.7% each), Slow no-fading and fading sets (0.0% to -3.7%), Slow at -21 dB (-1.1% of frames). Above: Normal crowded (+4.8% to +8.3%) and every Turbo row (+3.1% to +51.6%).
- **Wrong frames:** v3.0.3 0 of 328,902 decoded (95% range 0% to 0.0011%).
- **Time:** v3.0.3 runs faster than the original: Normal no-fading set 26 s (original's measured estimate 49 s), Normal crowded 11 s (19 s), Slow no-fading 42 s (102 s). All 48 sets: 1,067 s for 43 sets plus 117 s for the 5 timed first.
- **Against the development commit tested first (`0130e04`, below):** v3.0.3 receives 1.7% more whole messages in all (112,536 against 110,703); slightly fewer at Turbo (16,872 against 17,002).

**Unreleased JS8Call-improved development code on the same 48 sets (run 2026-11-21, kept for the record) [S89].** Not a release: commit `0130e04` (2026-10-29) is development code, build file version 0.0.0 ("Development"), 147 commits after release v3.0.2 and not part of release v3.0.3. It was picked by mistake because this repository's GitHub check `.github/workflows/desktop-interoperability.yml` is pinned to it; the release results are above. Its `JS8_Mode/JS8.cpp` is identical to the latest development commit `0c8f77c`. It was run through `scorecard\bin\dec-desk`, built from `scorecard\desk_ref.cpp`: a copy of `tools\reference\desktop_wav_reference.cpp` with Fast and Turbo added and an optional `--records` first argument. Decoding calls are unchanged; each file is decoded over the mode's transmit length (Normal 15 s, Fast 10 s, Turbo 6 s, Slow 30 s). Checked: on 20 Normal and 20 Slow files it gives exactly the same output as the earlier desktop program `scorecard\bin\dec-pc`; 20 files per program start give the same decodes as 1 file per start (Normal, Turbo and Slow fading files, 10 each). Callsign hints off.

| Speed | Whole messages: original | Desktop | Ours | Desktop vs original | Ours vs desktop | Frames: original | Desktop | Ours | Wrong, original / desktop / ours |
|---|---|---|---|---|---|---|---|---|---|
| Normal (67,200 messages, 179,264 frames) | 51.3% ±0.4 (34,450) | 51.0% ±0.4 (34,277) | 57.1% ±0.4 (38,401) | -0.5% | +12.0% | 54.7% (98,057) | 55.0% (98,574) | 60.1% (107,778) | 0 / 0 / 1 |
| Fast (67,200, 179,936) | 37.4% ±0.4 (25,163) | 37.8% ±0.4 (25,377) | 48.4% ±0.4 (32,504) | +0.9% | +28.1% | 42.1% (75,672) | 42.8% (77,065) | 51.8% (93,246) | 0 / 0 / 3 |
| Turbo (67,200, 181,728) | 21.4% ±0.3 (14,403) | 25.3% ±0.3 (17,002) | 32.4% ±0.4 (21,782) | +18.0% | +28.1% | 26.0% (47,191) | 30.1% (54,652) | 36.1% (65,679) | 0 / 0 / 2 |
| Slow (67,200, 177,952) | 51.7% ±0.4 (34,728) | 50.7% ±0.4 (34,047) | 60.8% ±0.4 (40,876) | -2.0% | +20.1% | 55.8% (99,293) | 55.4% (98,627) | 65.1% (115,805) | 0 / 0 / 8 |
| **All 48 sets** (268,800, 718,880) | **40.5% (108,744)** | **41.2% (110,703)** | **49.7% (133,563)** | **+1.8%** | **+20.6%** | **44.5% (320,213)** | **45.8% (328,918)** | **53.2% (382,508)** | **0 / 0 / 14** |

Frames at the level where each speed decodes about half, original / desktop / ours: Normal -18 dB 51.0% / 54.5% / 74.3% (ours +36.2% against the desktop); Fast -15 dB 51.9% / 56.2% / 86.4% (+53.6%); Turbo -12 dB 42.7% / 54.6% / 77.1% (+41.2%); Slow -21 dB 42.0% / 43.2% / 59.0% (+36.5%).

- **The desktop decoder is close to the original JS8Core decoder** at Normal, Fast and Slow (whole messages -2.0% to +0.9%), and better at Turbo (+18.0%; +51.8% and +60.3% on Turbo fading with clock off). Ours receives more whole messages than the desktop decoder in all 48 rows of `scorecard\real_out\sum3.txt` (12 audio rows per speed): +2.7% to +59.4%.
- **Where the desktop decoder is below the original:** crowded band at Normal (-1.6% to -9.9%) and Fast (-10.6% to +2.5%), Slow with drift (-3.9% to -7.0%), and strong signals at Normal, Fast and Slow (Normal -6 dB 98.6% against 99.6%; Slow -6 dB 82.4% against 85.4%). Where it is above: weak signals (Normal -21 dB 2.6% against 1.1%) and Turbo at every level.
- **Wrong frames:** desktop 0 of 328,918 decoded (95% range 0% to 0.0011%).
- **Time:** started one file per program, the desktop program took 680 ms per Normal file against 124 ms for the original; 20 files per start, 199 ms against 71 ms (most of the single-file time is start-up). With 20 files per start, the first pass over all 48 sets took 1,863 s (9 crowded sets passed their limit and were cancelled), and the re-run of those 9 with longer limits 205 s; crowded Normal sets 32 to 36 s each against the original's measured 19 s.

## 13. Second look for improvements (2026-11-22)

Rob's request: look the decoder over for more improvements, from different research. Reading and counting only. **Nothing in this section is tested or built.** Rob (2026-11-22): the suggestions are noted here to come back to.

### What the live on-air test shows [S92]

VPS copy of the live test (section 11), station W3HFU Westminster MD, 7.078 MHz, from the 02:05:47 UTC reset to 14:21 UTC 2026-11-22 (12.3 hours). 947 frames were checked by all three decoders in periods with no audio gap.

| Decoder | Frames decoded | Share of the 947 |
|---|---|---|
| Original JS8Core `cba17f3` | 837 | 88.4% |
| JS8Call-improved v3.0.3 (bug fixed) | 811 | 85.6% |
| Ours `4f21eb5`, Normal mode, hints on | 944 | 99.7% |

- Ours decoded 107 frames the original JS8Core missed (+12.8%) and 136 that v3.0.3 (bug fixed) missed; the original decoded none that ours missed.
- Frames by ours' reported signal level (3 dB steps, lower edge; frames / original / v3.0.3 (bug fixed) / ours): -30 dB 2 / 0 / 0 / 2; -27 dB 70 / 25 / 24 / 69; -24 dB 119 / 84 / 82 / 119; -21 dB 140 / 127 / 112 / 138; -18 dB 150 / 140 / 136 / 150; -15 dB and stronger 466 / 461 / 457 / 466. All of ours' extra frames are at -21 dB and weaker.
- **Ours missed 3 frames, all decoded by v3.0.3 (bug fixed) only:** `IU2SKJ: G0BMH HEARTBEAT SNR -21` (02:12:00 UTC, 797.4 Hz, v3.0.3 reported -25 dB); `WB7TSQ: AC2T HEARTBEAT SNR -03` (02:29:15, 844.8 Hz, -21 dB, DT 0.3 s); `WB7TSQ: KB1JCU HEARTBEAT SNR -16` (02:39:00, 845.2 Hz, -20 dB, DT 0.3 s). Two of the three are the same station on the same frequency. Cause not checked. Clips on the VPS: `~/js8live/results/clips/20261122-022915_Normal_845Hz_sdr.hfunderground.com_7078.0kHz.bin` and `20261122-023900_Normal_845Hz_...bin`.
- The PC copy of the live test was not running on 2026-11-22 (no `js8live` container on the PC).

**What is on the air.** The 909 Normal-speed frames in the same window (gapped periods included), by kind:

| Kind | Real example from the results file | Frames | Share |
|---|---|---|---|
| Heartbeat reply | `K3FHP: K8IMT HEARTBEAT SNR -15` | 493 | 54% |
| Later frame of a longer message (no callsign prefix) | `HI RON. RIG IS ` (after `NA4SA: K0NEO  `, 2090.6 Hz) | 226 | 25% |
| Heartbeat | `K8IMT: @HB HEARTBEAT DN18` | 95 | 10% |
| Other first frame | `K3FHP: KN4HSD GRID` | 77 | 8% |
| CQ | not listed here (18 counted by the pattern `: CQ`) | 18 | 2% |

Other speeds in the window: Fast 28 frames, Slow 20, Turbo 1.

**How much of it could be known before it arrives** (counted from the decodes themselves):

- Heartbeat replies (493): the station being answered had itself been decoded 1 period earlier for 267 and 2 periods earlier for 10 (277, 56%); not decoded in the 8 periods before for 216 (44%), though other replies in the same period often name the same answered station (02:29:15: `WB7TSQ: AC2T ...`, `N3DNA: AC2T ...`, `VE4SS: AC2T ...`). The replying station had been decoded in the 10 minutes before for 384 (78%). Both known: 218 (44%).
- Heartbeats and CQs (113 counted by the patterns `@HB`, `: CQ`, `@ALLCALL CQ`, or `HEARTBEAT` without `SNR`): 71 (63%) were bit-for-bit the same frame as one decoded earlier in the window; 67 within the hour before.
- All 683 first frames: 119 exact repeats of an earlier frame. 84 different sending stations in 12.3 hours.
- Longer messages: 50 runs of two or more frames began with a decoded first frame (219 frames; whole run decoded by ours 50 of 50, original 43, v3.0.3 (bug fixed) 42). 32 more runs (57 frames) began with a later frame, so their first frame was missed by all three decoders. 20 later frames had no decoded frame one period earlier on the same frequency (±4 Hz); 2 of the 20 were in gapped periods. **This count is rough:** a frame is taken as a later frame when its text has no `CALLSIGN: ` prefix, which also catches the second frame of a compound callsign (`AZ/MUT/60G HEARTBEAT SNR -19`), and a station reconnect hides frames.

**What our decoder uses of this today** (`build_hints` and the hint retry in `src\decoder\legacy_decoder.cpp`, `src\engine\callsign_hints.hpp`): three directed-frame hints only (heard station to own call, anyone to own call, heard station to anyone). Each fixes the frame type, the two flags and one or two callsigns, then runs belief propagation and the last try per hint. Not used: the answered station as a known "to" callsign, the HEARTBEAT SNR command, a stored copy of a repeated heartbeat or CQ frame, and the frequency and time offset of a station that is in the middle of a message. Heartbeat and CQ hints were tested and not built (section 10, [S84]).

### Research

**WSJT-X "a7" decoding, read in its code** [S93]. `ft8_a7_save` keeps each decode's time offset, frequency and "call_1 call_2" (plus grid), up to 200 per sequence, for the last finished period of the same parity. In the next period of that parity, after the normal three passes, `ft8_a7d` goes back to each saved frequency: time searched ±10 then ±4 steps, frequency ±2.5 Hz in 0.5 Hz steps. It builds 206 complete candidate messages from the two callsigns (plain, RRR, RR73, 73, CQ form, grid, and 200 signal reports from -50 to +49 in both forms), encodes each to its 174 bits, and scores each by the sum of |reading| over the bits that disagree, taking the lowest of four reading sets (1-, 2-, 3-tone and a normalised 1-tone). Accepted when the best distance is at most 100.0 and the second-best is at least 1.3 times the best. No belief propagation, no last try, no CRC check on that path. It runs only when "Enable AP" is on. **No published gain figure was found:** the release notes say only that additional messages are marked 'a7' (2.6.0-rc1, read as a summary only) [S101]. The FT8 paper's most-guessing setup reaches -22.7 dB against -20.8 fade-free and -22.1 against -18.6 on fading [S1, Table 6].

**JS8Call-improved after v3.0.3** [S94]. v3.0.3 (2026-07-13) is still the latest release; a development build dated 27 October sits above it as a pre-release. 14 commits to `JS8_Mode/JS8.cpp` after the release, all dated 2026-10-09, six read: coherent sync over each 7-tone sync block with a soft power-ratio gate (`d1555d4`); a second, weaker sync threshold tried only when the normal one found nothing new (`9451a65`); a rescue decode that retries the best failed attempt for up to 80 rounds at three scales when at most 12 checks failed (`dab17d6`); phase-coherent tone scores for the 58 data tones from a phase, frequency and drift fit to the sync tones (`a867d22`); the subtraction fix already used in the live test (`691bdb4`); a re-read of the tones using the decoder's output (`873784e`, title and file names only). None states a measured result. **The development commit `0130e04` tested in section 12 already contains these** (checked: `coherent_likelihood.h`, `decoder_aided_redemod.h` and `whitening_processor.h` exist at `0130e04` and not at tag `v3.0.3`). On the 48 real-traffic sets it received 41.2% of whole messages, the original JS8Core 40.5%, ours 49.7% [S89].

**The CRC used inside the last try** [S95] [S96].
- Zhou and Lentmaier (2019), read in full except figures: with the usual scheme the last try searches the code's message bits (ours: 87) and the CRC only throws out answers afterwards. In their "Scheme 2" the CRC bits are treated as part of the code, so the search runs over the true message bits only (ours would be 75) and every candidate already satisfies the CRC. On a 128-bit code with 72 message bits and an 8-bit CRC, Scheme 2 beat the usual scheme by 0.5 dB at search order 2 and 1 dB at order 3, measured at 1 block error in 10,000 (their Fig. 3), with fewer candidates to build. They give no wrong-message figures for Scheme 2.
- WSJT-X has the same choice as a setting: `osd174_91` takes `k` from 77 to 91; the comment says any or all of the 14 CRC bits can be used for detecting incorrect codewords, the others being "cascaded with the LDPC code". **FT8 runs with `Keff=91`: all 14 CRC bits kept for detection, none inside the search.** No comment says why.
- For JS8 (my arithmetic): order 2 over 75 bits is 1 + 75 + 2,775 = 2,851 candidates against today's 3,829 over 87.
- **The cost:** with all 12 CRC bits inside the search, every last-try answer passes the CRC, so the CRC stops no wrong message from the last try; only the discrepancy limit and the runner-up gap would. A split is possible (for example 4 bits inside, 8 kept for checking: a failed result would then pass 1 time in 256, not 1 in 4,096). The paper's gain is at a far lower error rate than our working point (about half the frames decoding), so the gain for us is not known.
- Also read: WSJT-X runs its last try up to twice per pass, on the readings plus belief propagation's output after 1 round and after 2 rounds (`zsave`, `maxosd=2`), search order 2 with the first filter (`ndeep=2`) [S95]. Ours orders the last try by 3 damped rounds (section 4), the same family.

**Calibrating the readings** [S98]. Wu, El-Khamy, Lee and Kang (2013), read in full except figures: readings made with the "best tone" shortcut are mis-scaled, and the fix is a scale factor per bit position within the symbol, found from known bits by maximising one curve, I(s) = 1 - mean of log2(1 + exp(-(sign of the true bit) × reading × s)). The best factor differs per bit position and moves with signal level; sum-product decoding (ours) is sensitive to it, min-sum is not. Szczecinski (2011): the same single-factor idea derived another way (factor = 2 × mean ÷ variance of the readings for a known bit, when they are near-Gaussian). Neither tests 8-tone FSK. Ours uses one scale for all 174 readings of every reading type (2.83; 6.0 in Deep, section 4) and has never measured a factor per bit position or per reading type (1-tone, log, 2-tone, 3-tone, spread). Our test audio has known bits, so the curve can be measured directly.

**Newer last-try search methods** [S97]. Liang and Ma (2024) and Akyıldız and Mahdavifar (2026): "local constraint" ordered statistics decoding adds δ extra bits to the trusted set and lists candidates in order of likelihood; aimed at reaching the same result with fewer candidates. Only 128-bit codes tested; the figures' numbers were not readable; no stopping rule in them works as a reject test for wrong answers. Li and Yu (2023): needs a trained network per code. **A time saving at best, not more messages.**

**Phase-coherent reading** [S99]. Three papers on tracking carrier phase with the decoder's help were found; all are for phase-keyed signals with slowly changing phase, none for tone-keyed signals or HF. Result sentences only were read. JS8Call-improved's own coherent reading is in the code already measured above. **No evidence yet that this beats what we have.**

**Readings under static crashes** [S100]. Mestrah, Savard, Goupil, Gelle and Clavier (2018, 2019): a reading that grows with the received value near zero and shrinks again for very large values, with two settings estimated from the received packet itself; it beat clipping and blanking on a 20,000-bit code with two-level keying. Result sentences only were read. Not tested on short codes or tone-keyed signals, and our test audio has no static crashes. **Not ready to test:** needs real recordings with crashes first.

### Suggestions, noted to come back to (Rob, 2026-11-22)

None is tested or built. Times are my estimates, not measured.

**Status, 2026-11-22 evening:** 1 led to the whole-frame fix (`4e9ecd2`, below). 2, first part (heartbeat replies): tested, not built, results below. 3: measured, a scale per bit position gains nothing; it led to the bolder spread reading, tested, not built, below. 4: tested, not worth building, below. Parts 2 and 3 of suggestion 2 are not tested.

1. **Replay the two WB7TSQ clips through ours** to find why it missed the same station twice. About 15 minutes (test machine start about 1 minute, build about 1 minute, replay about 50 s per clip per decoder).
   - **Replayed 2026-11-22, about 15:57 UTC, on the VPS** (`~/js8live/replayclip.py` with `bin/js8live_ours`, Normal mode, all three clips, no file changed; 64 s, 76 s and 60 s):
     - 02:29:15 clip: `WB7TSQ: AC2T HEARTBEAT SNR -03` **decodes on replay** (844.8 Hz, -21 dB; 8 decodes in the clip). The live miss does not repeat on the same audio. Cause not found.
     - 02:39:00 clip: `WB7TSQ: KB1JCU HEARTBEAT SNR -16` **still missed** (4 decodes). Three of the four are replies naming the same answered station: `IU2SKJ: KB1JCU HEARTBEAT SNR -18` (747.9 Hz, -23 dB), `IU2ITE: KB1JCU HEARTBEAT SNR -14` (567.2 Hz, -17 dB), `WB5BNV: KB1JCU HEARTBEAT SNR -14` (490.6 Hz, -23 dB).
     - 02:12:00 clip: `IU2SKJ: G0BMH HEARTBEAT SNR -21` **still missed** (3 decodes, none naming G0BMH).
     - Not checked: Deep mode (`scorecard\live\js8live.cpp` has no Deep switch); why the first clip differs between live and replay; whether WB7TSQ was on the heard-station list at 02:39:00.
2. **Known-frame matching** [S92] [S93], in three parts:
   - Heartbeat replies: once a heartbeat, or one reply naming a station, is decoded, score weak signals against the complete list of likely replies (heard station × answered station × the SNR values), WSJT-X a7 style: distance against the readings, best must beat the runner-up by a set ratio. Targets 54% of on-air frames.
   - Repeated heartbeats and CQs: keep each heard station's complete frame and score against it. 63% of on-air heartbeats and CQs were repeats.
   - Stations in the middle of a message: look at the same frequency and time offset in the next period.
   - Scoring one complete frame is a sum over 174 readings, against a belief propagation run plus a last try per hint today, so it may also remove the hint slowdown of section 10 (not measured).
   - Downsides: a matched frame has no CRC protection (every list entry is a valid frame), so a wrong one reads as a real `X: Y HEARTBEAT SNR nn` that was never sent; it needs its own limit measured on noise files and may belong behind Deep. The test audio has no heartbeat-then-reply sequences across periods: the generator needs a new mode first. Gain unknown; nearest measurement is the heartbeat-hint test, +26% to +54% on those frames, 0 wrong [S84].
   - First part, Normal speed, test copy only: about 2 to 3 hours.
3. **Measure the reading scale per bit position and per reading type** [S98]: one counting run over existing sets with known bits; then test any factor that differs from today's. Cheap; gain unknown (the single-scale test in section 4 gained 0.2% to 1.7%).
4. **CRC bits inside the last try** [S95] [S96]: the largest published gain of this round (0.5 to 1 dB on another code, at a much lower error rate) and the largest wrong-message risk. Test as a split (some CRC bits inside, some kept for checking), counting wrong-message chances as in section 4.
5. Not recommended now: local-constraint search (time only), phase-coherent reading (no evidence), static-crash readings (no test audio).

### Cause of the two repeat misses: the end of every frame is never read (2026-11-22)

Rob (2026-11-22): leave the 02:29:15 miss (it decodes on replay), study the other two. Test copies only; **nothing in `src\` changed, nothing built into the decoder.**

**How it was found** [S102] [S103]. The two VPS clips were cut to 15 s WAV files starting at the frame's period start (`clip2wav.py`) and decoded with `js8core-wav-decode-test` at HEAD (decoder `4f21eb5`): both still missed, Normal mode and Deep. A stage report on a test copy (`patch_stage2.py`) showed both signals found at the right frequency and time (844.25 Hz / time offset 0.345 s against v3.0.3 (bug fixed)'s 845.2 Hz / 0.30 s; 796.88 Hz / 0.755 s against 797.4 Hz / 0.74 s) and then dropped at the sync check: 4 of the 21 sync tones read right, 7 needed (`kWeakSyncMinSpread`). Printing the strongest tone of each sync symbol (`patch_rows.py`) showed **the third sync block (symbols 72 to 78) empty in every signal**, decoded ones too (`IU2SKJ: KB1JCU HEARTBEAT SNR -18`: `4 2 5 6 1 3 0 | 5 2 5 6 1 3 0 | 0 0 0 0 0 0 0`).

**The cause.** `attempt_decode` and the sync scoring read the downsampled channel only up to `Mode::payload_samples` = 79 symbols × 32 = 2,528 samples (12.64 s at Normal speed) **from the start of the period**. A frame starts 0.5 s + its time offset into the period, so its last symbols are past that point and read as silence: at time offset 0 the last 3 sync tones; at 0.3 s (typical) 5 sync tones; above about 0.62 s data tones too. The same holds at every speed. The channel itself holds 3,200 samples (16 s). WSJT-X FT8 reads to `NP2=2812` (`ft8b.f90`, `sync8d.f90`), and JS8Call-improved v3.0.3 also reads to 2,812: `JS8.cpp` defines `constexpr int NP2 = 2812;` at file level and `DecodeMode` uses the unqualified `NP2` when reading symbols (the per-speed `Mode::NP2 = NN * NDOWNSPS` is used only in subtraction). The original JS8Core `cba17f3` and upstream JS8Core `main` (fetched 2026-11-22) have our limit. v3.0.3 also has the same 7-of-21 sync check, plus frequency and timing trackers on by default.

**Test copy** (`patch_readn2.py`): the five uses of `Mode::payload_samples` in `legacy_decoder.cpp` (sync scoring, frequency rotation, tone reading, wide reading) read to `min(2812, channel length)` instead: v3.0.3's rule. Normal and Slow 2,812; Fast 2,000 and Turbo 1,440 (whole channel). Both clips then decode in Normal mode and Deep, the same frames v3.0.3 (bug fixed) decoded: `IU2SKJ: G0BMH HEARTBEAT SNR -21` (frame `R-eq9-oEl9qA`, 797.4 Hz, -25 dB) and `WB7TSQ: KB1JCU HEARTBEAT SNR -16` (frame `Uqw5eH9y5nqF`, 844.25 Hz, -19 dB). A read length of 3,200 gave the same two decodes.

**Results** (`cmp2.py`, same program with and without the setting; percent of signals sent ± 95% range; wrong = decoded messages that were never sent):

| Test audio | Mode | Signals sent | Before | After | Change | Gained / lost | Wrong before / after |
|---|---|---|---|---|---|---|---|
| Normal speed, 12 synthetic sets (fflat, ffade, crowd60 and their _c clock, _d drift, _dc versions) | Normal | 20,000 | 8,968 (44.8% ±0.7) | 9,371 (46.9% ±0.7) | +403 (+4.5%) | 675 / 272 | 0 / 1 |
| same | Deep | 20,000 | 9,512 (47.6% ±0.7) | 9,916 (49.6% ±0.7) | +404 (+4.2%) | 731 / 327 | 1 / 2 |
| Normal speed, 6 real-traffic sets (rn_flat, rn_fade, rn_crowd, and _c) | Normal | 89,632 | 54,458 (60.8% ±0.3) | 55,079 (61.5% ±0.3) | +621 (+1.1%) | 1,058 / 437 | 0 / 1 |
| same | Deep | 89,632 | 55,295 (61.7% ±0.3) | 55,961 (62.4% ±0.3) | +666 (+1.2%) | 1,097 / 431 | 6 / 4 |
| Fast, 6 sets (bflat, bfade, bcrowd, and _c) | Normal | 13,920 | 9,535 (68.5% ±0.8) | 10,022 (72.0% ±0.8) | +487 (+5.1%) | 643 / 156 | 0 / 0 |
| same | Deep | 13,920 | 9,673 (69.5% ±0.8) | 10,158 (73.0% ±0.7) | +485 (+5.0%) | 638 / 153 | 1 / 1 |
| Turbo, 6 sets (cflat, cfade, ccrowd, and _c) | Normal | 11,040 | 6,584 (59.6% ±0.9) | 7,718 (69.9% ±0.9) | +1,134 (+17.2%) | 1,190 / 56 | 1 / 0 |
| same | Deep | 11,040 | 6,679 (60.5% ±0.9) | 7,788 (70.5% ±0.9) | +1,109 (+16.6%) | 1,164 / 55 | 1 / 1 |
| Slow, 6 sets (eflat, efade, ecrowd, and _c) | Normal | 6,800 | 4,824 (70.9% ±1.1) | 4,856 (71.4% ±1.1) | +32 (+0.7%) | 122 / 90 | 0 / 1 |
| same | Deep | 6,800 | 4,976 (73.2% ±1.1) | 5,012 (73.7% ±1.0) | +36 (+0.7%) | 122 / 86 | 4 / 5 |

Noise-only sets (noise4, bnoise, cnoise, enoise): nothing decoded before or after, both modes. Largest single-set gains: Turbo with clock offsets, ccrowd_c 633 → 879 (+39%), cfade_c 1,247 → 1,599 (+28%).

**Wrong-message chances** (`.patch_lasttry.py` copies; results reaching the CRC check that were not the sent message, each passing 1 time in 4,096):

| Speed, sets | Normal mode before → after | Deep before → after |
|---|---|---|
| Normal: noise4, fflat, ffade, crowd60, fflat_c, ffade_c, crowd60_c | 2,565 → 2,464 (−4%) | 6,447 → 6,105 (−5%) |
| Fast: bnoise, bflat, bfade, bcrowd, bfade_c, bcrowd_c | 2,409 → 1,819 (−24%) | 3,713 → 2,948 (−21%) |
| Turbo: cnoise, cflat, cfade, ccrowd, cfade_c, ccrowd_c | 2,332 → 1,334 (−43%) | 3,523 → 2,029 (−42%) |
| Slow: enoise, eflat, efade, ecrowd | 663 → 765 (+15%) | 1,637 → 1,964 (+20%) |

**Time** (seconds per file, 12 runs in parallel): no set more than 5.1% slower (largest: Deep on rn_flat 0.196 → 0.206 s; Deep on the real-traffic flat and fading sets +3.9% to +5.1%); crowd60 Normal mode 0.618 → 0.620 s, Deep 1.370 → 1.337 s; Turbo crowded sets 7% to 12% faster (ccrowd_c Normal mode 0.207 → 0.182 s).

**Why some messages are lost.** On 960 rn_flat files at -21 and -18 dB, 104 lost and 218 gained; the lost ones are spread evenly over time offsets 0 to 0.77 s, the gained ones lean late. Three lost ones traced: the time fit moved 1 to 3 downsampled samples (5 to 15 ms) and a borderline decode (last try, or 21 to 30 hard errors) then failed. Over all decodes the time fit got **more** accurate: mean error 5.35 → 4.25 ms (2,408 and 2,522 decoded signals). So the losses are borderline decodes flipping, not a bias.

**Not known:** why Slow gains almost nothing and its wrong-message chances rise; whether a Slow read length other than 2,812 does better (no source gives one).

**Built 2026-11-22 (Rob's decision: Normal, Fast and Turbo).** `src\decoder\legacy_decoder.cpp`: `kFrameReadSamples = 2812` and `kReadSamples<Mode>` = the smaller of 2,812 and the channel length at Normal, Fast and Turbo (event modes 0, 1, 2), `payload_samples` at Slow and mode I; the five reads listed above use it. Checked: 19 of 19 project tests pass; both clips decode; on every set above, both modes, the built decoder decodes exactly the same messages as the test copy at Normal, Fast and Turbo (0 gained, 0 lost, same wrong) and as the decoder before the change at Slow [S103].

**Real-traffic test re-run for 4e9ecd2 (2026-11-22)** [S104]: ours only, Normal mode, all 48 sets of section 12 (`.real_dec.py`, 1,437 s, no set over its limit), counted with `.real_count.py` and `.real_sum3.py` (env `DESK=v303`) against the saved original JS8Core `cba17f3` and v3.0.3 results. Whole messages received (every frame decoded):

| Speed | Messages sent | Original JS8Core | JS8Call-improved v3.0.3 | Ours 4f21eb5 | Ours 4e9ecd2 | 4e9ecd2 vs 4f21eb5 | 4e9ecd2 vs original JS8Core | 4e9ecd2 vs v3.0.3 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Normal | 67,200 | 51.3% ±0.4 (34,450) | 52.4% ±0.4 (35,240) | 57.1% ±0.4 (38,401) | 57.8% ±0.4 (38,871) | +1.2% | +12.8% | +10.3% |
| Fast | 67,200 | 37.4% ±0.4 (25,163) | 38.0% ±0.4 (25,561) | 48.4% ±0.4 (32,504) | 49.4% ±0.4 (33,209) | +2.2% | +32.0% | +29.9% |
| Turbo | 67,200 | 21.4% ±0.3 (14,403) | 25.1% ±0.3 (16,872) | 32.4% ±0.4 (21,782) | 35.4% ±0.4 (23,767) | +9.1% | +65.0% | +40.9% |
| Slow | 67,200 | 51.7% ±0.4 (34,728) | 51.9% ±0.4 (34,863) | 60.8% ±0.4 (40,876) | 60.8% ±0.4 (40,876) | same | +17.7% | +17.2% |
| All speeds | 268,800 | 40.5% ±0.2 (108,744) | 41.9% ±0.2 (112,536) | 49.7% ±0.2 (133,563) | 50.9% ±0.2 (136,723) | +2.4% | +25.7% | +21.5% |

Frames: ours 4e9ecd2 54.3% (390,550 of 718,880; 4f21eb5 53.2%, 382,508); +22.0% against the original JS8Core, +18.7% against v3.0.3. At the level where each speed decodes about half: Normal -18 dB 74.3% → 77.0% ±0.6, Fast -15 dB 86.4% → 89.4% ±0.4, Turbo -12 dB 77.1% → 85.6% ±0.5, Slow -21 dB 59.0% (same). Wrong frames: 13 of 390,563 decoded, 0.0033% (95% range 0.0018% to 0.0057%; 4f21eb5: 14 of 382,522); by speed Normal 3, Fast 1, Turbo 1, Slow 8. README and `docs\decoder-vs-original.html` updated to these figures 2026-11-22.

**Live test score for ours 4f21eb5, for the record** (VPS page https://floople.ca/js8core-testing/, Rob's screenshot, 2026-11-22; "Scoreboard, all stations": one running total since the 02:05 UTC reset on W3HFU Westminster MD, 7.078 MHz; the page log also shows clips from station 75.115.112.187 at 17:56 UTC). The live test still ran 4f21eb5, not 4e9ecd2.

| Speed | Original JS8Core | v3.0.3 (bug fixed) | Ours 4f21eb5 |
|---|---:|---:|---:|
| Slow | 19 | 19 | 21 |
| Normal | 1,420 | 1,378 | 1,594 |
| Fast | 99 | 97 | 108 |
| Turbo | 3 | 3 | 3 |
| All | 1,541 | 1,497 | 1,726 |

- Ours vs original JS8Core: ours only 185, original JS8Core only 0, total frames 1,726, n/a 11; ours 10.7%, original JS8Core 0.0%; +185 frames (12.0%).
- Ours vs v3.0.3 (bug fixed): ours only 237, v3.0.3 (bug fixed) only 8, total frames 1,734, n/a 13; ours 13.7%, v3.0.3 (bug fixed) 0.5%; +229 frames (15.3%). Frames still inside the 8 s wait: 0.
- At 18:44:11 UTC the page's `api/state` showed 1,543 / 1,499 / 1,728 (two more frames each since the screenshot).

### Live test switched to 4e9ecd2; the live engine decodes Normal before late frames end (2026-11-22) [S105]

**Switch** (Rob, 2026-11-22). At 18:56:34 UTC the VPS live test's `bin/js8live_ours` became 4e9ecd2 and the counts were reset (a `reset` line in `results/live.jsonl`). Built in the PC's `js8live` container like the program it replaces: `/src/ours_4e9ecd2` = `/src/ours` with 4e9ecd2's `legacy_decoder.cpp` and `engine.cpp`, plus the same `JS8_NOHINTS` test switch (not set on the VPS, so callsign hints stay on). The old program is kept beside it as `bin/js8live_ours.bak-4f21eb5`; the page label reads "Ours (4e9ecd2)" (backup `index.html.bak-4e9ecd2`). The 4f21eb5 score up to the switch is the table above.

**Replay check** (`replayclip.py`, each clip played through the live program at real speed, as live audio arrives):

| Clip | Frame ours missed live | 4f21eb5 program | 4e9ecd2 program |
|---|---|---|---|
| 02:39:00 | `WB7TSQ: KB1JCU HEARTBEAT SNR -16` (time offset 0.30 s by v3.0.3) | missed live | **decoded** (844.2 Hz, -19 dB; 6 decodes) |
| 02:12:00 | `IU2SKJ: G0BMH HEARTBEAT SNR -21` (time offset 0.74 s by v3.0.3) | missed (3 decodes) | **missed** (3 decodes, twice) |

The WAV test program decodes both clips with 4e9ecd2 (section above), because it decodes the whole 15 s file.

**Cause of the 02:12 miss.** The live engine decodes Normal speed once per period, when 79 symbols plus 1.0 s are in: 79 × 1,920 + (0.5 + 0.5) × 12,000 = 163,680 samples = **13.64 s** into the period (`src\engine\engine.cpp`, `build_slot_plans`, `required`; `retry` = one period, so no second try). This is JS8Call's `samplesNeeded` rule. A frame starts 0.5 s plus its time offset into the period and lasts 12.64 s, so at time offset 0.74 s it ends at 13.88 s: its last 0.24 s (about 1.5 of the 7 tones of the third sync block) is not yet heard when the engine decodes. Frames with time offset above 0.5 s are cut this way; WB7TSQ (0.30 s, ends 13.44 s) is not. The original JS8Core uses the same engine, so it has the same cut. Fast: 79 × 1,200 + 0.7 × 12,000 = 103,200 samples = 8.6 s of 10 s; Slow: 79 × 3,840 + 1.0 × 12,000 = 315,360 samples = 26.28 s of 30 s; Turbo: 79 × 600 = 47,400 samples = 3.95 s of 6 s, and retried every `kTurboRetryFrames`.

**Desktop v3.0.3 decodes later and again.** In the v3.0.3 source, `JS8_USE_EXPERIMENTAL_DECODE_TIMING` is not defined anywhere, so `mainwindow.cpp` runs `decodeEnqueueReadyExperiment`, not `decodeEnqueueReady`/`isDecodeReady` (which has the 13.64 s rule). For Normal, Fast and Slow it decodes when at least 1 s of new audio has come in and the period holds at least 79 symbols less 1.5 s (Normal 11.14 s), and when 1.5 s has come in and the period holds 79 symbols, each time with all of the period's audio so far (`d.sz = cycleFramesReady`). The check runs on every block of audio, so at Normal speed it decodes at 11.14 s and then at least 1 s apart: the last decode of a period comes about 14 s in or later (if one comes at 14.0 s or later, the next falls in the next period). This corrects section 11, which says the desktop decodes a Normal period twice, at 12.64 s and 1.5 s later: that reading left out the rule that starts at 11.14 s. Turbo decodes once, at `samplesNeeded`. In the live test v3.0.3 gets each period after it ends (the page says so), close to its desktop's last decode.

**Not known yet:** how many live frames ours and the original JS8Core lose to the 13.64 s decode time; the real-traffic and synthetic sets do not show it, because they decode whole 15 s files.

**Possible change, not built, not tested (Rob's decision):** a second Normal, Fast and Slow decode at the end of the period in the engine, as desktop v3.0.3 does, keeping the 13.64 s decode so early decodes are not delayed. Quickest deciding test: a test copy of the engine with the extra decode, replaying the 02:12 clip.

### Heartbeat replies: answered-station hint and list matching, tested (2026-11-22) [S92] [S93] [S106]

Suggestion 2 above, first part. **Test copies only: nothing in `src\` changed, nothing built into the decoder.** Normal speed only. Decoder under test: `4e9ecd2` with callsign hints on (own call N0OWN plus the heard list; today's hints use the first 16 heard calls).

**Two steps were tested.**

1. **Answered-station hint.** One more callsign hint per answered station: "anyone to `<answered station>`, HEARTBEAT SNR". It fixes the frame type, the "to" callsign, the command (29) and the flags; the sender and the SNR stay free. The result must pass the CRC and the 0.12 evidence limit, like every hint today. It does not need the sender to be on the heard list. This step came out of the testing; it is not in the suggestion list above.
2. **List matching** (WSJT-X a7 style). A signal that failed every pass and every hint is scored against the complete list of frames `<heard station>: <answered station> HEARTBEAT SNR nn` (every heard station × every answered station × the 62 SNR values). Score d = share of the reading's total strength that disagrees with the list frame, taken as the smaller of the 1-tone and the 3-tone reading. The best frame is accepted when d ≤ 0.20 and the runner-up's d is at least 1.5 times larger. **A match is not checked by the CRC** (every list frame is a valid frame).

**Real on-air facts behind the design** (VPS live results, W3HFU, 7.078 MHz, 2026-11-22 02:05 to 14:21 UTC, 493 heartbeat replies; saved clips):

- The frame layout matches: all 18 real replies in the saved clips are single frames with first and last flags set (type 3), for example `K4VDO: WV8EZ HEARTBEAT SNR +09`.
- The answered station is known for 435 of 493 replies (88%): named by another reply decoded in the same period (414, 84%), or its own heartbeat decoded 1 or 2 periods earlier (277, 56%). Periods with replies answer 1 station (170 periods), 2 (13) or 3 (1).
- The replying station had been decoded in the 10 minutes before for 384 (78%), in the 60 minutes before for 449 (91%). Stations decoded in the 10 minutes before: median 20, most 31; in 60 minutes: median 48, most 60. So a list of 16 heard stations is too short; the tests below use 16 and 64.
- A replying station comes back on the frequency of its last decode (within 1 Hz) for 148 of the 384 (30% of all replies); for the others the change is over 10 Hz. Its time offset is within 0.05 s of its last decode for 364 of the 384.

**Test audio** (made by a test copy of the generator, `scorecard\.patch_kfgen.py`; callsigns are made up; 4 signals per file, 50 files per level): "listed reply" = heartbeat reply from a heard station to an answered station, for example `OD8HEN: OO2GWS HEARTBEAT SNR +19`; "not-listed reply" = the same from a station that is not on the heard list; "other" = a directed frame between unknown stations.

**Results, 64 heard stations × 3 answered stations** (list of 11,904 frames; 400 files, levels -19 to -26 dB; percent of signals sent ± 95% range):

| Decoder | Listed replies (800 sent) | Not-listed replies (400 sent) | Other (400 sent) | Wrong messages |
|---|---|---|---|---|
| Today (`4e9ecd2`, hints on) | 226 (28.3% ±3.1) | 107 (26.8% ±4.3) | 114 (28.5% ±4.4) | 0 |
| + answered-station hint | 287 (35.9% ±3.3), +27% | 146 (36.5% ±4.7), +36% | 114 | 0 |
| + list matching only | 364 (45.5% ±3.5), +61% | 107 | 114 | 0 |
| + both | 364 (45.5% ±3.5), +61% | 146 (36.5% ±4.7), +36% | 114 | 0 |

All replies together: 333 → 510 of 1,200 (+53%). Listed replies by level, of 100 sent each (-19 / -20 / -21 / -22 / -23 / -24 dB): today 99 / 86 / 32 / 9 / 0 / 0; answered-station hint 100 / 95 / 71 / 20 / 1 / 0; both 100 / 97 / 85 / 55 / 23 / 4. Nothing decodes at -25 or -26 dB in any run.

**Results, 16 heard stations × 2 answered stations** (list of 1,984 frames; 500 files, levels -19 to -28 dB):

| Decoder | Listed replies (1,000 sent) | Not-listed replies (500 sent) | Other (500 sent) | Wrong messages |
|---|---|---|---|---|
| Today | 288 (28.8% ±2.8) | 99 (19.8% ±3.5) | 102 (20.4% ±3.5) | 0 |
| + answered-station hint | 312 (31.2% ±2.9), +8% | 147 (29.4% ±4.0), +48% | 102 | 0 |
| + list matching only | 379 (37.9% ±3.0), +32% | 99 | 102 | 0 |
| + both | 379 (37.9% ±3.0), +32% | 147 (29.4% ±4.0), +48% | 102 | 0 |

The gain on listed replies is smaller here because today's hints already cover all 16 heard stations; with 64 heard they cover only the first 16.

**Deep, 64 × 3 set:** today 242 listed, 118 not-listed, 126 other, 1 wrong; with both steps 368, 150, 126, 1 wrong (the same wrong frame in both runs, so not from the new steps).

**Controls for wrong messages:**

| Control | Today | + answered-station hint | + both |
|---|---|---|---|
| 5,000 not-listed replies (1,250 files, -20 to -24 dB, lists 64 × 3) | 1,174 decoded (23.5% ±1.2), 0 wrong | 2,002 decoded (40.0% ±1.4), +71%, 0 wrong | 2,002 decoded, 0 wrong, 0 list matches accepted |
| 2,400 noise-only files (noise4 and a fresh 2,000) | 0 decoded | 0 decoded | 0 decoded, 0 list matches accepted of 5,676 scored |
| 1,440 real-traffic files (rn_flat at -18, -21, -24 dB; lists unrelated to the traffic) | 2,523 decoded, 1 wrong | not run alone | the same 2,523 frames, the same 1 wrong; 0 list matches accepted of 8,265 scored |

- **Wrong-message chances of the answered-station hint** (hint results that would be accepted if the CRC passed: they keep the hint and are within the 0.12 limit; each passes the CRC 1 time in 4,096). Noise, 2,400 files: today's hints 5, the answered-station hint 0 more. The 5,000 not-listed replies: today's hints 86, the answered-station hint 879 more, for 828 more messages: about 1 wrong message expected per 3,900 gained (879 / 4,096 = 0.21). The 64 × 3 signal set: today's hints 34, answered-station hint 142 more.
- **False list matches on not-listed replies** (the worst case: the frame differs from a list frame only in the sender and the SNR). A bigger control, 50,000 not-listed replies (12,500 files, fresh lists 64 × 3, 69,088 signals scored): d ≤ 0.20 with ratio ≥ 1.5 gave **1 false match**; ratio ≥ 1.6 gave 0, and so did d ≤ 0.16 with ratio ≥ 1.5. Gains on the 800 listed replies at those limits: +138, +125 and +123. With the ratio alone at 1.3 (WSJT-X a7's value) there were 24 false matches. Example from the test audio at ratio 1.3: sent `TT6BKH: NA6RDZ HEARTBEAT SNR +00` (not listed, -20 dB), matched as `NB0WQU: NA6RDZ HEARTBEAT SNR +08` with d 0.174 and ratio 1.37; with TT6BKH added to the list the true frame scores 0.056.
- What a wrong message from today's hints looks like (seen once, in the known-frequency run below): sent `GG7HSN: ZQ8FIF HEARTBEAT SNR -22`, decoded by the "heard station to anyone" hint as `GG7HSN: MQ0FCH/P HEARTBEAT SNR -21`.

**Time per file** (4 files at a time):

| Set | Today | + answered-station hint | + both, list 64 × 3 × 62 | + both, list 16 × 3 × 62 |
|---|---|---|---|---|
| 80 files of the 64 × 3 set (-21, -22 dB) | 0.219 s | 0.230 s (+5%) | 0.418 s (+91%) | 0.280 s (+28%) |
| crowd60 (60 signals per file), 30 files | 2.585 s | 2.756 s (+7%) | 3.239 s (+25%) | not run |

The list-matching time is test code: the list is rebuilt for every file and four readings are scored where two are used. The same crowd60 files with no hints at all take 0.511 s per file, so today's hints (own call plus 16 heard) already make a crowded decode 5.1 times slower (the hint slowdown of section 10).

**What stops it going lower.** Below about -23 dB the signal search finds no candidate at the signal, so no step gets a try. Listed replies not decoded today, 64 × 3 set, per 100 sent: at -23 dB 43 have a candidate within 4 Hz (42 of them score the sent frame best); at -24 dB 15 (13); at -25 dB 7 (5); at -26 dB 6 (1). Candidates with 6 or fewer sync tones read right were scored too and added no match, so the 7-sync-tone rule stays.

**Known frequency and time** (WSJT-X a7 looks at the station's saved frequency and time offset). Test copy `scorecard\.patch_kfat.py`: a try is added at the true frequency and time of every listed reply, whatever the signal search found. 16 × 2 set, 1,000 listed replies: today 288; the added tries alone let today's passes and hints decode 329, with 1 wrong message (the example above); list matching on top, runner-up ratio ≥ 1.4 and no d limit: **514 (51.4% ±3.1), +78% over today**, 0 false matches on the signal set and 0 on 2,400 noise files with 3 random added spots each (7,200 spots). Gained by level: -21 dB 18, -22 dB 58, -23 dB 65, -24 dB 30, -25 dB 9, -26 dB 2. At ratio 1.3: 550, with 1 false match on the signal set and 2 on noise. On air this applies to the 30% of replies whose sender returns on its last frequency.

**Not known, not done:**

- In every test the answered stations and the heard list were given to the decoder in advance. On air the answered station is known for 88% of replies, and mostly from a reply decoded in the same period, so the decoder would have to retry failed signals after its first decodes. Not tested.
- The engine gives the decoder the heard stations only (`DecodeState::hint_heard_calls`): no answered station, no frequency or time per station, and at most 16 stations within 10 minutes (`CallsignHints`). All three need engine work.
- Fast, Turbo and Slow, fading and drift sets: not run.
- At a known frequency the list could be cut to that one station's frames (62 × answered stations), which lowers the false-match chance; not tested.
- Repeated heartbeats and CQs, and stations in the middle of a message (parts 2 and 3 of the suggestion): not tested.

### Reading scale per bit position, measured; a bolder spread reading, tested (2026-11-22) [S98] [S107]

Suggestion 3 above. **Test copies only: nothing in `src\` changed.**

**The measurement.** A test copy (`scorecard\.patch_sc.py`) prints, for every signal whose bits are known, each reading multiplied by the true bit's sign, in the decoder's own scale. For each group of bits the factor s is found that makes the readings carry the most information about the true bits, I(s) = 1 − mean log2(1 + exp(−s × value)) (Wu and others 2013 [S98]). Factor 1.0 = the decoder's scale is already the best for that group; above 1 = the readings are too timid. Normal speed, Normal mode: 578 signals from `fflat` (-19 to -21 dB) and 743 from `ffade` (-17 to -20 dB), decoded or not, each at its best time and frequency fit.

| Reading | Audio | Best factor: all bits | Tone's 1st bit | 2nd bit | 3rd bit | Information gained by one factor per bit position |
|---|---|---|---|---|---|---|
| 1-tone amplitude | fade-free | 1.2 | 1.2 | 1.1 | 1.1 | +0.0001 bit per bit |
| 1-tone amplitude | fading | 1.1 | 1.1 | 1.1 | 1.0 | +0.0002 |
| 1-tone logarithmic | fade-free | 1.1 | 1.1 | 1.1 | 1.1 | 0 |
| 1-tone logarithmic | fading | 0.9 | 0.9 | 0.9 | 0.8 | +0.0002 |
| 2-tone | fade-free | 1.1 | 1.1 | 1.1 | 1.1 | 0 |
| 2-tone | fading | 1.0 | 1.0 | 1.0 | 1.0 | 0 |
| 3-tone | fade-free | 1.0 | 1.1 | 1.1 | 1.0 | +0.0001 |
| 3-tone | fading | 0.9 | 0.9 | 0.9 | 0.9 | 0 |
| Spread | fade-free | **1.4** | 1.4 | 1.4 | 1.5 | +0.0002 |
| Spread | fading | 0.9 | 0.9 | 0.9 | 1.0 | +0.0001 |

- **A factor per bit position gains nothing:** the three positions want the same factor within 0.1, and so do the parity half and the message half of the frame. Not worth building.
- The scale of 2.83 is already within 0.9 to 1.2 of the most informative scale for the 1-, 2- and 3-tone readings.
- **One reading stands out:** the spread reading (pass 7's iterative demapping and pass 11) is 1.4 times too timid on fade-free audio: information per bit 0.530 at today's scale, 0.549 at 1.4.

**A bolder spread reading, tested.** Test copy `scorecard\.patch_spf.py`: the plain spread reading's tone scores are multiplied by a factor (`JS8_SPF`); the wide spread reading used on fast fading at Normal and Slow speeds has its own setting (`JS8_SPFW`) and stays at 1.0. With both at 1.4 the nine sets gave 5,746, and at higher factors the two 10 Hz sets lost (296 + 292 at 1.0, 284 + 274 at 3.0), which is why the wide reading is left alone. Right messages (percent of signals sent ± 95% range at factors 1.0 and 2.5), Normal mode:

| Test audio | Signals sent | Factor 1.0 (today) | 1.4 | 1.7 | 2.5 | Wrong at 1.0 / 2.5 | Wrong-message chances at 1.0 / 2.5 |
|---|---|---|---|---|---|---|---|
| Normal speed, 9 sets the factor was looked at on (fflat, ffade, fflat2, ffade2, crowd60, crowd2, itu_hm_f, itu_ld_f, noise4) | 12,200 | 5,653 (46.3% ±0.9) | 5,746 (+1.6%) | 5,771 (+2.1%) | 5,801 (47.5% ±0.9), +2.6% | 2 / 2 | 3,351 / 3,317 |
| Normal speed, 3 fresh sets made after (seeds 14, 14, 34) | 6,400 | 2,546 (39.8% ±1.2) | 2,598 (+2.0%) | 2,618 (+2.8%) | 2,636 (41.2% ±1.2), +3.5% | 0 / 0 | 1,901 / 1,838 |
| Real traffic, Normal speed (rn_flat, rn_fade, rn_crowd at -18, -21, -24 dB; 4,320 files) | 16,806 | 5,221 (31.1% ±0.7) | 5,296 (+1.4%) | 5,334 (+2.2%) | 5,362 (31.9% ±0.7), +2.7% | 1 / 1 | 3,257 / 3,221 |
| Fast (bflat, bfade, bcrowd, bhm_f, bld_f, bnoise) | 7,760 | 5,592 (72.1% ±1.0) | 5,644 (+0.9%) | 5,647 (+1.0%) | 5,662 (73.0% ±1.0), +1.3% | 1 / 0 | 1,159 / 1,133 |
| Turbo (cflat, cfade, ccrowd, chm_f, cld_f, cnoise) | 6,320 | 4,547 (71.9% ±1.1) | 4,600 (+1.2%) | 4,611 (+1.4%) | 4,607 (72.9% ±1.1), +1.3% | 0 / 0 | 902 / 870 |
| Slow (eflat, efade, ecrowd, ehm, enoise) | 3,800 | 2,490 (65.5% ±1.5) | 2,518 (+1.1%) | 2,527 (+1.5%) | 2,524 (66.4% ±1.5), +1.4% | 0 / 0 | 824 / 833 |
| All rows | 53,286 | 26,049 | 26,402 (+1.4%) | 26,508 (+1.8%) | 26,592 (+2.1%) | 4 / 3 | 11,394 / 11,212 |

- The two runs decode the same files, so the change is clearer in gained and lost frames, factor 1.0 → 2.5: nine sets 161 gained, 13 lost; fresh sets 100 gained, 10 lost; real traffic 149 gained, 8 lost.
- Factors 3.0 and 4.0 on the nine sets: 5,809 and 5,793; on the fresh sets 3.0 gave 2,642. The gain flattens between 2.5 and 3.0.
- The 10 Hz sets do not lose at 2.5 at any speed: Normal 296 + 292 unchanged (they use the wide reading), Fast 309 + 314 → 313 + 318, Turbo 327 + 331 → 327 + 332, Slow `ehm` 93 → 93.
- Deep, Normal speed, the 12 sets: 8,974 → 9,150 of 18,600 (+2.0%), 5 wrong in both, chances 12,664 → 12,495.
- Deep at the other speeds, factor 1.0 → 2.5 (same sets as the table): Fast 5,670 → 5,728 of 7,760 (+1.0%), 1 wrong in both, chances 1,920 → 1,909; Turbo 4,588 → 4,638 of 6,320 (+1.1%), 0 wrong, chances 1,358 → 1,311; Slow 2,596 → 2,622 of 3,800 (+1.0%), 2 wrong in both, chances 2,115 → 2,082. Deep crowded-band time (crowd60, 30 files, 4 at a time, two runs each): 1.865 and 1.926 s per file → 2.020 and 2.101 s (+9%).
- **Time** (crowd60, 30 files, 4 at a time, two runs each, no callsign hints): factor 1.0 0.590 s per file; 1.4 0.601 s (+2%); 1.7 0.630 s (+7%); 2.5 0.654 s (+11%). `fflat` (4 signals per file): 0.122 → 0.120 s. Crowded Normal-speed time was already 2.04 times the original JS8Core at `4f21eb5` (section 10), over the 2-times limit.
- This matches the 2026-11-19 finding for the other readings (section 4): belief propagation decodes more with bolder readings than the most informative scale (6.0 beat 2.83 on every set, at 1.5 times the crowded time), which is why Deep uses 6.0.
- **Built 2026-11-22 (Rob's decision: 1.4 in Normal mode, 2.5 in Deep).** `src\decoder\legacy_decoder.cpp`: `kSpreadBoldness = 1.4` and `kSpreadBoldnessDeep = 2.5` multiply the two plain spread weights (`w0`, `w1`) in `build_spread`; the wide weights are not changed. Committed as `803477b`. Checked: 19 of 19 project tests pass. The built decoder decodes exactly the same frames as the test copy (factor 1.4 in Normal mode, 2.5 in Deep) on all 32 sets in each mode: the 12 Normal-speed sets, 6 Fast, 6 Turbo, 5 Slow and the 3 real-traffic sets at -18, -21 and -24 dB. Right messages, before → built:

| Speed, sets | Signals sent | Normal mode | Wrong, Normal mode | Deep | Wrong, Deep |
|---|---|---|---|---|---|
| Normal speed, 12 sets | 18,600 | 8,199 → 8,344 (+1.8%) | 2 → 2 | 8,974 → 9,150 (+2.0%) | 5 → 5 |
| Fast, 6 sets | 7,760 | 5,592 → 5,644 (+0.9%) | 1 → 0 | 5,670 → 5,728 (+1.0%) | 1 → 1 |
| Turbo, 6 sets | 6,320 | 4,547 → 4,600 (+1.2%) | 0 → 0 | 4,588 → 4,638 (+1.1%) | 0 → 0 |
| Slow, 5 sets | 3,800 | 2,490 → 2,518 (+1.1%) | 0 → 0 | 2,596 → 2,622 (+1.0%) | 2 → 2 |
| Real traffic, Normal speed, 3 sets | 16,806 | 5,221 → 5,296 (+1.4%) | 1 → 1 | 5,664 → 5,764 (+1.8%) | 2 → 2 |
| All rows | 53,286 | 26,049 → 26,402 (+1.4%) | 4 → 3 | 27,492 → 27,902 (+1.5%) | 10 → 10 |

  Crowded-band time on the built decoder (crowd60, 30 files, 4 at a time, two runs each, no callsign hints): Normal mode 0.522 and 0.527 s per file → 0.540 and 0.543 s (+3%); Deep 1.115 and 1.115 s → 1.210 and 1.194 s (+8%).

**Real-traffic test re-run for 803477b (2026-11-22)** [S109]: ours only, Normal mode, all 48 sets of section 12 (`.real_dec.py`, 1,505 s, no set over its limit), counted with `.real_count.py` and `.real_sum3.py` (env `DESK=v303`) against the saved original JS8Core `cba17f3` and v3.0.3 results. Whole messages received (every frame decoded); the 4e9ecd2 column is copied from the 4e9ecd2 re-run above (its decodes were not kept):

| Speed | Messages sent | Original JS8Core | JS8Call-improved v3.0.3 | Ours 4e9ecd2 | Ours 803477b | 803477b vs 4e9ecd2 | 803477b vs original JS8Core | 803477b vs v3.0.3 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Normal | 67,200 | 51.3% ±0.4 (34,450) | 52.4% ±0.4 (35,240) | 57.8% ±0.4 (38,871) | 58.0% ±0.4 (38,962) | +0.2% | +13.1% | +10.6% |
| Fast | 67,200 | 37.4% ±0.4 (25,163) | 38.0% ±0.4 (25,561) | 49.4% ±0.4 (33,209) | 49.6% ±0.4 (33,360) | +0.5% | +32.6% | +30.5% |
| Turbo | 67,200 | 21.4% ±0.3 (14,403) | 25.1% ±0.3 (16,872) | 35.4% ±0.4 (23,767) | 35.6% ±0.4 (23,897) | +0.5% | +65.9% | +41.6% |
| Slow | 67,200 | 51.7% ±0.4 (34,728) | 51.9% ±0.4 (34,863) | 60.8% ±0.4 (40,876) | 60.9% ±0.4 (40,945) | +0.2% | +17.9% | +17.4% |
| All speeds | 268,800 | 40.5% ±0.2 (108,744) | 41.9% ±0.2 (112,536) | 50.9% ±0.2 (136,723) | 51.0% ±0.2 (137,164) | +0.3% | +26.1% | +21.9% |

- Frames: ours 803477b 54.5% (391,849 of 718,880; 4e9ecd2 54.3%, 390,550): +22.4% against the original JS8Core, +19.1% against v3.0.3.
- At the level where each speed decodes about half: Normal -18 dB 77.0% → 77.6% ±0.5, Fast -15 dB 89.4% → 89.6% ±0.4, Turbo -12 dB 85.6% → 86.0% ±0.5, Slow -21 dB 59.0% → 59.3% ±0.6.
- Wrong frames: 12 of 391,861 decoded, 0.0031% (95% range 0.0016% to 0.0053%; 4e9ecd2: 13 of 390,563); by speed Normal 3, Fast 1, Turbo 1, Slow 7.
- The gain is smaller than on the test sets (+1.4%) because most real-traffic levels are either strong enough for every decoder or too weak for all; the change acts near each speed's limit.
- README and `docs\decoder-vs-original.html` updated to these figures 2026-11-22.

**Live test switched to 803477b (Rob, 2026-11-22)** [S110]. At 22:16:11 UTC the VPS live test's `bin/js8live_ours` became 803477b and the counts were reset (a `reset` line in `results/live.jsonl`), on station KiwiSDR VE2RM, Mont-Rigaud QC, 7078.0 kHz. Built in the PC's `js8live` container as before: `/src/ours_803477b` = `/src/ours_4e9ecd2` with 803477b's `legacy_decoder.cpp` (the only source file changed since 4e9ecd2), so the `JS8_NOHINTS` test switch is still in and still not set on the VPS (callsign hints on). The old program is kept beside it as `bin/js8live_ours.bak-4e9ecd2`; the page label reads "Ours (803477b)" (backup `index.html.bak-803477b`). Replay check (`replayclip.py`): the 02:39:00 clip gives the same 6 decodes as the 4e9ecd2 program, including `WB7TSQ: KB1JCU HEARTBEAT SNR -16`; the 02:12:00 clip gives the same 3 decodes, with `IU2SKJ: G0BMH HEARTBEAT SNR -21` still missed (the engine's 13.64 s decode time, section above). 90 s after the restart: audio at 12,024 samples per second, 7 frames each for the original JS8Core, v3.0.3 (bug fixed) and ours, none decoded by one decoder only.

### CRC bits inside the last try, tested (2026-11-22) [S95] [S96] [S108]

Suggestion 4 above. **Test copy only; not built.** `scorecard\.patch_crcin.py` on `src\decoder\ldpc.cpp`: in the last-try passes (8 to 11) only, the first m of the 12 CRC bits are made part of the code, so every candidate the search builds already satisfies them and the search runs over 87 − m free bits. The remaining 12 − m CRC bits are still checked afterwards, so a wrong last-try result passes 1 time in 2^(12 − m). The callsign-hint retry is not changed. Checks: m = 0 gives exactly today's decodes on `fflat` and `ffade`; with m = 12 all 102 last-try results on 100 files passed the CRC.

Normal speed, Normal mode, 11 signal sets (the 8 signal sets and 3 fresh sets above, 18,600 signals) plus 2,400 noise-only files, today's acceptance limits:

| CRC bits inside | Right messages | Wrong messages | Last-try results failing the CRC | Wrong expected from those (÷ (2^(12−m) − 1)) |
|---|---|---|---|---|
| 0 (today) | 8,199 (44.1%) | 2 | 5,404 | 1.3 |
| 2 | 8,393 (+2.4%) | 4 | 3,985 | 3.9 |
| 4 | 8,555 (+4.3%) | 6 | 2,669 | 10.5 |
| 6 | 8,677 (+5.8%) | 20 | 1,666 | 26 |
| 8 | 8,760 (+6.8%) | 44 | 937 | 62 |
| 12 | 8,845 (+7.9%) | 226 (12 of them on noise-only files) | none can fail | not applicable |

The gain is real, but so is the paper's missing figure: with 4 bits inside, 356 messages gained for about 9 more wrong ones expected (1 per 39); with all 12, 646 gained for 224 more wrong (1 per 2.9). Deep's trade is about 1 per 2,100.

**Same risk, stricter limit.** The runner-up gap (`kOsdMinRunnerUpGap`, 0.0025 today) was raised until the expected wrong messages came back to today's level (`scorecard\.patch_ltlim.py`; the same sets without the 2,000 fresh noise files):

| CRC bits inside | Runner-up gap | Right messages | Wrong | Results failing the CRC | Wrong expected |
|---|---|---|---|---|---|
| 0 (today) | 0.0025 | 8,199 | 2 | 5,252 | 1.28 |
| 2 | 0.005 | 8,239 (+0.5%) | 3 | 1,795 | 1.75 |
| 2 | 0.01 | 7,853 (−4.2%) | 0 | 312 | 0.30 |
| 4 | 0.01 | 8,162 (−0.5%) | 2 | 228 | 0.89 |
| 4 | 0.02 | 7,353 (−10.3%) | 0 | 14 | 0.05 |

At about the same wrong-message risk the message count is about the same as today: +0.5% for 37% more risk, or −0.5% for 30% less. **The gain at today's limits came from loosening the CRC check, not from a better search. Not worth building.** Only the runner-up gap was moved; the discrepancy limit stayed at 0.065. Fast, Turbo, Slow and Deep were not run.

## 14. Third look: a wider search (2026-11-22)

Rob's request: keep searching and broaden it. 11 web searches, 12 sources opened, plus four places in our own code. Reading only. **Nothing in this section is tested or built.** Areas chosen because sections 4 to 13 had not covered them: signal subtraction, the candidate search, checks on message content, other decoders' code (ft8mon, the JTDX CE3TSK fork, WSPR), drift, and language used inside the decoder.

### Where another project found its gains [S111] [S112]

The JTDX CE3TSK fork (FT8, GPL, idea only) published two more documents after the paper in [S73]: a description of its decoder (6 September 2026) and a list of 85 numbered changes with a measurement for each (3 November 2026). Its test audio: one crowded 20 m recording with 104 checked messages, and one recorded on-air hour of 240 periods.

- **Failed decodes are noise.** A unit that decoded every failed candidate again on slightly changed audio found nothing: 2,438 of 2,475 failed candidates failed the sync check again. The author's conclusion: the gains of re-reading come from the candidate search and the subtraction, not from decoding harder. A deeper last try for every candidate was "no weak-signal lever on a crowded band".
- **The subtraction filter matters.** Its two recipes use different smoothing windows for the subtraction (3,400 samples cosine, 4,000 samples cosine-squared). Running one recipe with the other's window lost 9 of 100 messages (91 against 100); with the right window per recipe, one preset went from 93 to 99.
- **Two candidates per frequency.** Its search keeps a second start time per frequency bin (the best one within ±0.52 s of the nominal start), so a weak station under a stronger one on the same frequency at another start time gets its own candidate. No figure for this change alone.
- **Candidate limit.** Its limit of 450 candidates per pass dropped real candidates on a busy band; raised to 2,000. No figure alone.
- **A pass on the leftover audio.** After every decode is subtracted, one more pass with the sync threshold at 0.8 of normal: "the unit that finds what the members miss". FT4 figures: +13 messages, 0 lost on a quiet recorded hour (1,875 to 1,888, +0.7%), nothing on a crowded file. Lowering the sync threshold in the ordinary passes lost on the crowded file (67.4 against 68.2 messages) and gained 1.2% on the quiet hour.
- **A candidate with no sync check at a known frequency and time.** When a station was heard before, the decoder tries its frequency at the start time it was last heard at, skipping the sync limits (a first build that kept the limits never survived a strong neighbour). FT4, with the two callsigns also known: about +1 dB on the reply's threshold, alone and under a -5 dB neighbour 40 Hz away, 0 wrong decodes in 294 runs.
- **Content checks only on doubtful decodes.** JTDX checks callsign structure, callsign prefix against grid, and field ranges only for decodes weaker than -20.5 dB or reached through a hint, and never when the message carries the operator's own call. New in the fork: a report value no transmitter can send is rejected, and two message types nobody sends on HF are rejected (about 10 and about 50 wrong decodes a month in the author's log, nearly all below -19 dB).
- **A known-callsign file costs more than it saves.** Rejecting messages whose callsigns are missing from a 2024 callsign file lost 44 decodes in 240 periods, about 3 of them wrong decodes; switched off.
- **AGC compensation** (a different sync score) lost 5 messages on the crowded recording.
- **Where the gains sit:** against the classical JTDX recipe, about one fifth of each recipe's added decodes are at -24 dB or weaker, half at -23 to -21 dB, a quarter at -20 to -18 dB, none above -17 dB.

### Our subtraction against WSJT-X and WSPR [S111] [S113] [S114] [S118]

Ours (`src\decoder\legacy_decoder.cpp`, `build_subtraction_filter` lines 422 to 449 and `subtract_reference` lines 1559 to 1599; `src\decoder\decoder_tables.hpp` line 28): the decoded signal's strength and phase over time are smoothed with a cosine-squared window of `kFilterLength` = 1,400 samples at 12,000 samples per second (0.117 s), the same at all four speeds.

| Decoder | Window | Length | In symbols (my arithmetic) | Frame-end correction |
|---|---|---|---|---|
| Ours, Slow (3,840 samples per tone) | cosine-squared | 1,400 samples | 0.36 | none |
| Ours, Normal (1,920) | cosine-squared | 1,400 samples | 0.73 | none |
| Ours, Fast (1,200) | cosine-squared | 1,400 samples | 1.17 | none |
| Ours, Turbo (600) | cosine-squared | 1,400 samples | 2.33 | none |
| WSJT-X FT8 `subtractft8` (1,920) | cosine-squared | 4,000 samples | 2.08 | yes |
| WSPR `subtract_signal2` (256 at 375 samples per second) | sine | 360 samples | 1.4 | yes |
| JTDX CE3TSK fork (1,920) | cosine or cosine-squared | 3,400 or 4,000 samples | 1.77 or 2.08 | not read |

- **Frame-end correction:** in the first and last half-window of the frame the smoothing window hangs over the frame's edge, so the smoothed strength comes out too low (down to about half at the very first and last sample, my arithmetic from the window shape). WSJT-X and WSPR divide by the share of the window that is inside the frame. Ours has no such step: `subtract_reference` multiplies by the filter and subtracts.
- WSJT-X also has an optional fit of the subtraction's start time (tries -90, 0 and +90 samples, measures the energy left between 9.4 Hz below and 53.1 Hz above the signal, fits the minimum, and does not subtract at all when the fit is poor). The FT8 decoder calls it switched off.
- No source gives a reason for 1,400, 4,000 or 360, and none measures one length against another on JS8. Released JS8Call-improved v3.0.3 also uses 1,400 (section 11). A longer window averages more noise out of the estimate but follows fading less closely; the best length per speed has to be measured.

### Our candidate search against the CE3TSK list [S111] [S112] [S118]

Ours (`find_candidates` in `src\decoder\legacy_decoder.cpp`, lines 673 to 764; `decoder_tables.hpp` lines 31 and 33):

- One start time per frequency bin: the best-scoring one (lines 673 to 724). A second station on the same frequency at another start time gets no candidate until the first is decoded and subtracted.
- After a candidate is picked, every other entry within `Mode::az` Hz of it is dropped (line 760).
- At most `kMaxCandidates` = 300 per pass (line 756). **Counted 2026-11-23:** never reached on the crowded sets, the real-traffic sets or live audio; largest 290 ("Lead 2 counted" below, [S136]).
- Sync threshold `kMinSync` = 1.5 in every pass; no pass on the leftover audio with a lower threshold. JS8Call-improved's unreleased code has a second, weaker threshold tried when the normal one found nothing new (section 13, [S94]).

### ft8mon, read in full [S115]

Robert Morris's FT8 decoder (`ft8.cc`, 84,766 characters, no licence stated: idea only). The file records no measured gains. Methods ours does not have:

- **A starting belief per bit, measured from real traffic.** A table of 174 values, one per codeword bit: how often that bit was 1 in correctly decoded messages. Most are near 0.5; several are 0.01 to 0.03 or 0.98. Used as the starting belief when the readings are made (`apriori174`, `use_apriori` on by default). For JS8, 54% of on-air Normal-speed frames are heartbeat replies (section 13), so some bit positions will be far from 0.5; the live results file holds the decoded frames to measure this from.
- **Readings from the signal's own statistics.** Per decode attempt, two distributions are built from the 79 × 8 tone values: the strongest tone of each symbol (the sync tones' known tone for sync symbols) and all tones. Each bit's reading is a Bayes calculation from those two distributions, not a fixed scale.
- **Noise level per symbol:** each tone value is divided by the weakest of the 8 tones, averaged over ±7 symbols. The author's comment: it helps, reason unknown; no figure.
- **Subtraction:** before subtracting, frequency (±0.25 Hz, 3 points) and time (±0.075 symbol, 4 points) are fitted again on the full-rate audio by how smoothly the phase runs along the known tones. Strength and phase are measured per symbol, with a ramp of 0.11 symbol between tones.
- **Last period's decodes are subtracted first**, at a freshly fitted frequency and time, before the first pass.
- Its last try runs only when at least 70 of the 83 checks pass, and the author's comment warns against a search depth beyond 6: too many wrong results.

### Drift, from the WSPR decoder [S114]

WSPR's decoder `wsprd` (WSJT-X, GPL, idea only) treats drift as a straight-line frequency change across the frame. For each candidate the coarse search tries 9 drift values, -4 to +4 Hz over the 110.6 s frame (my arithmetic: up to ±2.2 Hz per minute), together with 5 frequencies and 32 start times, and keeps the best sync score; then it tries half a step either side once. Every later stage (reading the tones, subtraction) applies the chosen drift. Its last pass switches the drift search off: the code comment gives the reason as a steadier frequency estimate. No measured gain is recorded. Our harsh test audio drifts up to 0.25 Hz/s (15 Hz per minute), about 7 times WSPR's search range, and drift costs every decoder over half its Slow-speed messages (section 10, [S86]). This is the second described drift method, after LogLab's [S75].

### Language used inside the decoder [S116] [S117]

- **Language redundancy in compressed text** (Jiang, Li and Bruck, 2015): English text compressed with a Huffman code per character still has most of its redundancy, and a word list finds it. Their example: of 438,128 candidate corrections of a noisy paragraph that decode through the Huffman code, 4 have every word in the word list. Their codes are 4,095 bits and longer, on storage channels with hard bits; nothing on short frames. Only the lines matching search words were read in the three papers.
- **A language model inside the last try** (Yue, Vucetic and Li, May 2026): a byte-level neural model's guess for each bit is blended with the channel reading, both for choosing the trusted bits and for scoring candidates. 1.5 dB better than the plain last try on 8-byte English messages (127-bit code, 64 message bits), about twice the time (time figure from a summary of the results section). Plain bytes, not compressed text; English sentences only; no figure for callsigns, numbers or wrong-but-fluent outputs. A second paper from the same group states that a plausible wrong output cannot be told from a right one without the channel information.
- **What this means for JS8:** our data frames are Huffman text or dictionary-coded words, chosen per frame by whichever packs more characters (`src\protocol\varicode_frames.cpp`, lines 514 to 541). The earlier content check tested only the frame format and rejected 13% of random frames (section 4). A check of the decoded text itself (do the characters form likely text) has not been measured. A neural model is out of reach for a phone and its wrong-output risk is unmeasured; the cheap forms are the per-bit starting belief above and a text check on doubtful last-try results.

### Three sources from Rob (2026-11-22) [S120] [S121] [S122]

**Torrieri, Cheng and Valenti (2008), Rob's copy `docs\torrieri2008.pdf`, text read in full; the figures are images, not read.** Same authors and receiver as [S14]: 8-tone signals read without phase, a decoder that passes its beliefs back to the tone reading, and two levels estimated from the block itself with the expectation-maximization method: the noise-plus-interference level A and the signal level B.

- With interference on part of the band, the receiver that used average levels did poorly; estimating A alone or B alone closed part of the gap to known levels, and estimating both closed it "almost completely" (their Fig. 4; the curve values are in the figure).
- **The new part: a noise level per stretch of a block.** When interfering stations come and go inside a block, one noise level for the block is wrong. They estimate the signal level once for the block and the noise level for each sub-block of 4 to 10 symbols. With 50 interfering users and 8 tones: 4 dB better than one level per block. With very few interferers the single level is better (the noise is then steady and a longer average is more exact). They state it adds essentially no computing.
- Their blocks are 20 to 108 symbols at one frequency; the code is a 2,048-bit turbo code. Nothing on short codes.
- **Ours:** the plain readings are scaled once per frame: all 174 readings are brought to unit spread and multiplied by 2.83 (6.0 in Deep) (`src\decoder\legacy_decoder.cpp`, lines 1048 to 1073). There is no noise level per stretch of the frame. A frame of another speed overlaps only part of ours (a 6 s Turbo or 10 s Fast frame against a 12.64 s Normal frame), and static crashes are short. ft8mon's noise level per symbol over ±7 symbols [S115] is the same idea from a second source. Gain for us not known.

**Gündüz, Wigger, Tung, Zhang and Xiao (2024), arXiv 2409.17557, the link Rob sent.** A survey of joint source and channel coding; section III and the reference list read in full through a fetch report, section I and most of section II not read. No tone-keyed signals, no short codes, no amateur modes, and no gain figure for any method that fits us (its one figure: about 0.6 dB for an image scheme with turbo codes, conditions not given). Its use to us is the reading list for one idea, **a receiver that uses what it knows about the message while the transmitter stays unchanged**:

- J. Hagenauer, "Source-controlled channel decoding", IEEE Transactions on Communications, vol. 43, no. 9, 1995: the decoder starts each message bit from how likely that bit is. The root paper for the per-bit starting belief (lead 4).
- A. Murad and T. Fuja, "Joint source-channel decoding of variable-length encoded sources", Information Theory Workshop 1998; J. Hagenauer and R. Bauer, "The turbo principle in joint source channel decoding of variable length codes", Information Theory Workshop 2001; M. Jeanne, J.-C. Carlach and P. Siohan, "Joint source-channel decoding of variable-length codes for convolutional codes and turbo codes", IEEE Transactions on Communications, vol. 53, no. 1, 2005: Huffman-coded text decoded together with the error-correcting code. Our data frames are Huffman or dictionary coded (above).
- J. Garcia-Frias and J. Villasenor, "Joint turbo decoding and estimation of hidden Markov sources", IEEE Journal on Selected Areas in Communications, vol. 19, no. 9, 2001: the decoder learns the message statistics as it goes, none needed in advance.
- The LDPC papers it lists redesign the code, which we cannot do.
- None of these five is read yet.

**Heinen and Vary (2005), Rob's copy `docs\heinen05.pdf`, searched by keyword and its comparison section read.** New error-correcting codes designed for speech-coder values, decoded by estimating the value. It changes the transmitter, so it does not apply to JS8. Its benchmark names the method above (source-controlled channel decoding, its references [4] to [8]); the comparison figures are images.

### The decoder starting from likely bits: Hagenauer's method without his 1995 paper [S123] [S124]

No free copy of Hagenauer's 1995 paper was found (two searches; Rob could not find one either). Two free sources describe the method and what it gains.

- **Hagenauer's own patent** (US 5,511,081, filed 1993, expired): the decoder adds a term to its score for each message bit, taken from how likely that bit is to be 1. The term counts for more when the signal is poor and for little when it is good. The likelihoods come from the frames already decoded: for each bit position, how often it changed from one frame to the next over the last several frames, with recent frames weighted more; the first frame gets no term. Known bits get the largest value the decoder allows. The patent gives no gain figure. First 39,948 of 63,079 characters read in full; several formulas did not display.
- **The 1995 paper's abstract** (search summary only): decoding errors cut by a factor of 4 to 5 for a correlated digitised source over fade-free and Rayleigh fading channels.
- **Abrardo (arXiv 0711.1986, about 2007):** every message bit comes with a guess that is right with a known chance. The decoder's formula for the starting belief is the natural log of (chance the bit is 0 ÷ chance it is 1), the same quantity our readings use. With guesses right 90% of the time: 0.5 dB and 0.9 dB gain on two convolutional codes, about 1.5 to 1.6 dB on a 1,000-bit turbo code, 2.1 dB for ideal long codes (these four figures from a summary of the paper's later sections). **Getting the chance wrong costs little:** assuming 80% when the truth is 90% costs 0.1 dB, assuming 95% costs under 0.08 dB (no error-correcting code, read in full); the paper calls the method robust up to 95%. One 100-bit case is in a figure, no number in the text.
- **For us:** in belief propagation the same step is adding that starting belief to each message bit's reading before decoding; ft8mon does this with its 174-value table [S115]. The gains above are for every message bit being 90% predictable. A JS8 frame will have some bits near 50/50 and some far from it, so the gain depends on the count in lead 4. Hagenauer's paper is not needed to run that count or the test.

### Lead 4 counted: how predictable each bit of a real frame is (2026-11-22) [S125]

Rob's go-ahead for the count only. Counting, no decoder change. Frames: the VPS live-test results file (17,128 row lines, 2026-11-21 16:10 to 2026-11-22 23:06 UTC, every count reset included; 32 KiwiSDR stations at Normal speed). The PC copy (3,796 row lines, 2026-11-21 16:10 to 2026-11-22 00:43 UTC) is the same live test: 1,194 of its 1,246 Normal-speed frames are also in the VPS file (same period and frame), so it is not used as independent traffic. One frame = one row (the last row line per station session, speed, period and 12-character payload, as `server.py` keeps them). Only frames that at least two of the three decoders decoded are counted, so a wrong decode is not counted as traffic.

**What could be counted.** A frame's 87 message bits are its 72 payload bits (12 characters × 6 bits), 3 frame-type bits and 12 CRC bits (`legacy_encode`, `src\decoder\legacy_decoder.cpp` lines 1751 to 1775). The rows save the 12 characters, so the 72 payload bits are exact. The live program prints the frame-type bits (`scorecard\live\js8live.cpp` line 116), but `server.py` does not save them, and the CRC bits follow from those. **The 3 frame-type bits and 12 CRC bits are not counted.**

Terms used below:
- **Share of 1s** for a bit position: the fraction of frames with a 1 there. 0.50 means the bit tells the decoder nothing in advance; 0.10 or 0.90 means it is right 90% of the time if guessed.
- **Predictable bits per frame:** 72 minus the sum, over the 72 positions, of each position's uncertainty in bits (0 for a bit that is always the same, 1 for a 50/50 bit). It is how many of the 72 bits a decoder knows in advance, on average, from the shares alone.
- **Held out:** the shares measured on the first half of the frames by time (Normal speed: before 2026-11-22 03:52 UTC), then scored on the second half, and the other way round. It shows whether the shares hold on traffic they were not measured on.

| Speed | Frames | Bits near 50/50 (0.45 to 0.55) | Bits 0.25 to 0.45 or 0.55 to 0.75 | Bits 0.10 to 0.25 or 0.75 to 0.90 | Bits beyond 0.10 or 0.90 | Predictable bits per frame | Held out (first half to second, second to first) |
|---|---|---|---|---|---|---|---|
| Normal | 4,277 | 39 | 25 | 8 | 0 | 3.3 of 72 | 1.8 and 3.7 of 72 |
| Fast | 264 | 27 | 40 | 5 | 0 | 3.6 of 72 | 3.5 and 0.5 of 72 |
| Slow | 34 | 13 | 30 | 22 | 7 | 13.8 of 72 | too few frames |
| Turbo | 21 | too few frames | | | | | |

- **Normal speed, the most lopsided bits:** position 1 (share 0.25), 2 (0.84), 32 (0.75), 60 to 66 (0.79 to 0.82, or 0.27). The most lopsided of all is position 2 at 0.84. Position n = frame character ((n - 1) ÷ 6) + 1, bit ((n - 1) mod 6) + 1, most significant first.
- The shares move with the hours and stations heard: held out gives 1.8 and 3.7 at Normal speed, against 3.3 measured on the frames themselves; at Fast speed 3.5 and 0.5 on 132 frames per half.
- **Inside one frame kind it is larger.** Heartbeat replies (2,059 Normal-speed VPS frames, decoded text containing `HEARTBEAT SNR`): 12 of 72 bits beyond 0.10 or 0.90, 12.8 predictable bits per frame. Later frames of a message (1,140, no `CALLSIGN: ` prefix): 1 bit beyond 0.10 or 0.90, 4.2 predictable bits. The decoder does not know the kind before it decodes, so one table for all frames is the 3.3 figure (1.8 to 3.7 held out).
- **Against the published gains:** the 0.5 to 2.1 dB in [S124] is for every message bit right 90% of the time: 72 × (1 - 0.469) = 38 predictable bits per 72 (my arithmetic; 0.469 = uncertainty of a 90/10 bit). Real Normal-speed traffic gives 3.3 (1.8 to 3.7 held out), a tenth of that or less. The gain for us at that level is not measured; no source gives a figure at this level.
- **The frame kind with the most predictable bits is already covered more strongly:** the answered-station hint for heartbeat replies (section 13, [S106]) fixes the frame type, the "to" callsign, the command and the flags outright, not as guesses. It measured +48% on not-listed replies (16 heard × 2 answered set) and +71% on the 5,000-reply control, 0 wrong.
- **Verdict (my call, from these counts):** a single per-bit table for all frames is not worth a decoder test: about 2 to 4 of 72 bits per frame, no bit beyond 84/16. Lead 4 is closed unless the frame-type bits, once saved, turn out to be lopsided. Downside of closing it: Slow speed shows 13.8 predictable bits, but on 34 frames only, too few to trust.

### Lead 1 tested: subtraction window length and frame-end correction (2026-11-22) [S126]

Rob's go-ahead for the test. Test copy only, nothing in `src\` changed: `scorecard\.patch_fl.py` on a copy of 803477b's `legacy_decoder.cpp` (with `.patch_lasttry.py` for wrong-message chances). `JS8_FL` sets the window length in samples (today `kFilterLength` = 1,400 at every speed); `JS8_FEC=1` adds the WSJT-X frame-end correction. Counter `scorecard\.set_count.py`, per-set table `scorecard\.fl_sum.py`. Container `js8fl`, removed after.

Terms used below:
- **Window length:** how many audio samples the subtraction averages over when it measures a decoded signal's strength and phase before removing it. In symbols = length ÷ samples per tone (Normal 1,920, Fast 1,200, Turbo 600, Slow 3,840).
- **Crowded sets:** many overlapping signals per file, where subtraction decides whether a weaker signal under a stronger one is found. **Fading crowded sets:** the same with ITU mid-latitude disturbed fading (1 Hz spread, 2 ms delay).
- **Chances:** last-try results that reached the CRC check and failed it; each one would pass by luck 1 time in 4,096, so expected wrong messages = chances ÷ 4,096 (section 4).
- ± = 95% range of the share decoded.

New sets, made in the container with `synth_gen` and deleted with it (remade in seconds from the seeds):
- First batch: Normal `ncrowd5` (seed 402, 60 signals, -19/-20/-21 dB, 20 files per level) and `nfcrowd` (401, fading, 60 signals, -15/-18/-21); Fast `bfcrowd` (411, fading, 37 signals, -11/-14/-17); Turbo `cfcrowd` (412, fading, 19 signals, -8/-11/-14); Slow `efcrowd` (413, fading, 60 signals, -17/-20/-23, 10 files per level). Normal `nhcrowd` (403, 10 Hz fading, 0/-6/-12 dB): 18 of 1,800 decoded at every length, so it measures nothing.
- Fresh batch, made after the lengths were picked, used only for the check: Normal `ncrowd6` (421) and `nfcrowd2` (422), Fast `bcrowd6` (423) and `bfcrowd2` (424), Turbo `ccrowd6` (425) and `cfcrowd2` (426), Slow `ecrowd6` (427) and `efcrowd2` (428); same signals and levels as the first batch at each speed (no fading in the `crowd6` sets).

**First batch, Normal mode, messages right** (sets: the crowded `crowd60`/`bcrowd`/`ccrowd`/`ecrowd`, `crowd2`/`bcrowd2`/`ccrowd2`/`ecrowd3`, the real-traffic crowded set `rn_crowd`/`rf_crowd`/`rt_crowd`/`rs_crowd` (Slow: levels -12 to -21 dB only, 144 of 288 files, to keep one setting near 2 minutes), the 4-signal flat and fading sets, the noise set, and the new fading crowded set):

| Speed (sent) | Today 1,400 | 1 symbol | 2 symbols | 3 symbols | 4 symbols | 6 symbols | Wrong (all lengths) |
|---|---|---|---|---|---|---|---|
| Normal (22,840 + 3,600 in `ncrowd5`/`nfcrowd`) | 12,242 / 1,728 | 12,444 (+1.7%) / – | 12,738 (+4.1%) / 2,039 (+18.0%) | 12,808 (+4.6%) / 2,091 (+21.0%) | 12,833 (+4.8%) / 2,100 (+21.5%) | 12,842 (+4.9%) / 2,095 (+21.2%) | 1 or 2 per run |
| Fast (30,408) | 18,337 | 18,097 (-1.3%) | 18,846 (+2.8%) | 19,053 (+3.9%) | 19,088 (+4.1%) | 19,062 (+4.0%) | 0 or 1 |
| Turbo (25,096) | 12,554 (today = 2.33 symbols) | 12,146 (-3.2%) | 12,517 (-0.3%) | 12,578 (+0.2%) | 12,545 (-0.1%) | 12,484 (-0.6%) | 0 |
| Slow (10,600 + 7,036 in `rs_crowd` part) | 14,758 + 6,945 | 15,019 + 6,988 (+1.8% / +0.6%) | 15,107 + 7,002 (+2.4% / +0.8%) | 15,125 + 7,002 (+2.5% / +0.8%) | 15,130 + 7,002 (+2.5% / +0.8%) | not run | 1 |

- Normal row: two numbers = the 6 older sets / the new `ncrowd5` + `nfcrowd`. The 1 symbol and 6 symbols columns for the new sets: 1 symbol not run; "6 symbols" there is 11,520 samples. The older-set 1, 3 and 6 symbol runs at Normal speed had the frame-end correction on (it has no effect, next bullet). All gains are on the crowded sets: the 4-signal flat and fading sets change by at most 8 messages at any length at any speed (largest: Turbo `cfade` 1,676 today, 1,668 at 6 symbols; Fast `bflat` 1,480 today, 1,487 at 4 symbols).
- **Frame-end correction:** no effect. Normal speed, all 6 older sets: 1,400 samples 12,242 without, 12,241 with; 3,840: 12,738 / 12,729; 7,680: 12,833 / 12,831. Not run at other speeds.
- **Fading crowded sets** peak at 2 to 4 symbols and fall at 6 (Fast `bfcrowd`: 886 today, 926 / 928 / 924 at 2 / 3 / 4 symbols, 902 at 6). A window longer than about 4 symbols starts to lag the fading.
- **Decode time:** no trend measured (each subtraction is the same FFT size at any length). Seconds per setting at Fast: 28 today, 25 to 35 at other lengths; Turbo 17 today, 16 to 18; Slow 103 today, 88 to 95.

**Fresh batch** (not used to pick the lengths), 2 crowded sets + the noise set per speed, Normal and Deep mode:

| Speed (sent) | Mode | Today 1,400 | 2 symbols | 3 symbols | Wrong (today / 2 / 3) | Chances (today / 2 / 3) |
|---|---|---|---|---|---|---|
| Normal (7,200) | Normal | 1,761 (24.5% ±1.0) | 2,051 (28.5% ±1.0), +16.5% | 2,100 (29.2% ±1.0), +19.3% | 0 / 0 / 0 | 2,779 / 2,869 / 2,868 |
| Normal (7,200) | Deep | 2,079 (28.9% ±1.0) | 2,429 (33.7% ±1.1), +16.8% | 2,511 (34.9% ±1.1), +20.8% | 1 / 1 / 0 | 6,190 / 6,434 / 6,546 |
| Fast (4,440) | Normal | 2,527 (56.9% ±1.5) | 2,672 (60.2% ±1.4), +5.7% | 2,725 (61.4% ±1.4), +7.8% | 1 / 0 / 1 | 1,069 / 1,025 / 1,022 |
| Fast (4,440) | Deep | 2,596 (58.5% ±1.4) | 2,745 (61.8% ±1.4), +5.7% | 2,791 (62.9% ±1.4), +7.5% | 1 / 1 / 0 | 1,576 / 1,505 / 1,553 |
| Turbo (2,280) | Normal | 1,273 (55.8% ±2.0) | 1,258 (55.2% ±2.0), -1.2% | 1,259 (55.2% ±2.0), -1.1% | 0 / 0 / 0 | 557 / 557 / 563 |
| Turbo (2,280) | Deep | 1,292 (56.7% ±2.0) | 1,282 (56.2% ±2.0), -0.8% | 1,279 (56.1% ±2.0), -1.0% | 0 / 0 / 0 | 844 / 855 / 862 |
| Slow (3,600) | Normal | 2,385 (66.2% ±1.5) | 2,484 (69.0% ±1.5), +4.2% | 2,486 (69.1% ±1.5), +4.2% | 0 / 0 / 0 | 995 / 997 / 1,012 |
| Slow (3,600) | Deep | 2,465 (68.5% ±1.5) | 2,562 (71.2% ±1.5), +3.9% | 2,557 (71.0% ±1.5), +3.7% | 1 / 0 / 0 | 2,346 / 2,261 / 2,326 |

- Turbo samples: 2 symbols = 1,200, 3 symbols = 1,800 (today 1,400 = 2.33 symbols). Slow: 7,680 and 11,520. Normal: 3,840 and 5,760. Fast: 2,400 and 3,600.
- **Wrong-message chances** rise with the extra decodes in the first batch at 3 symbols (Normal 3,157 → 3,492, Fast 2,940 → 3,484, Turbo 1,931 → 2,233; Slow 2,304 → 2,280), i.e. about 0.08 to 0.13 more expected wrong messages per run of 22,000 to 30,000 sent signals. On the fresh batch they barely move. The noise sets gave 0 wrong at every length in both batches.
- **Verdict (my call, from these counts):** window = 3 symbols (3 × samples per tone) at Normal (5,760), Fast (3,600) and Slow (11,520); Turbo stays at 1,400 (already 2.33 symbols; shorter and longer both measure the same or lower). No frame-end correction (no effect). Fresh-batch gains: Normal +19.3% Normal mode / +20.8% Deep, Fast +7.8% / +7.5%, Slow +4.2% / +3.7%, all on crowded sets. Not measured: real-traffic sets other than crowded, fast fading (10 Hz and up) on crowded bands, and the live test.
- **Built 2026-11-22 as `f1e6ca9` (Rob's go-ahead):** `src\decoder\decoder_tables.hpp` gets `kFilterSymbols` = 3 and a per-speed `filter_length` in `ModeProfile` (3 × samples per tone at Normal, Fast and Slow; `kFilterLength` = 1,400 kept for Turbo and for mode 8, which is untested); `build_subtraction_filter` in `src\decoder\legacy_decoder.cpp` uses `Mode::filter_length`. All 19 project tests pass. The built decoder gives exactly the test copy's counts on the fresh batch: Normal 2,100 / Deep 2,511, Fast 2,725 / 2,791, Turbo 1,273 / 1,292, Slow 2,486 / 2,557. Container `js8bld`, removed after.
- **Live VPS test switched to `f1e6ca9` at 00:23:18 UTC 2026-11-23, counts NOT reset (Rob's decision):** from this time the "Ours" counts mix `803477b` frames (since the 22:16 UTC reset on 2026-11-22) and `f1e6ca9` frames. Built in the local `js8live` container as `/opt/js8live_ours_f1e6ca9` (source `/src/ours_f1e6ca9` = `/src/ours_803477b` with the two `f1e6ca9` decoder files; that copy's two files were first checked equal to `803477b`); replaying clip `20261121-221015_Normal_1498Hz` gave the same 3 decodes as `803477b`. On the VPS: old program `bin/js8live_ours.bak-803477b`, page backup `index.html.bak-f1e6ca9`, page label "(803477b)" → "(f1e6ca9)" in 2 places, no reset line. After the restart the station K2RH (`sdr.k2rh.radio:8072`, 7,078.0 kHz) answered "Too busy now" every 25 s (0 times in the 12 minutes before the restart); its status page showed `users=3`, `ext_api=2`; audio at about 3,610 samples per second; 0 frames in the first 4 minutes. Rob reported it working again at about 00:47 UTC (12,024 samples per second); first 24 minutes after the switch, 97 frames counted (5 more gapped): original JS8Core 76, v3.0.3 (bug fixed) 70, ours 97; only ours 17, missed by ours and got by another 0.
- **The 10 newer VPS clips, replayed 2026-11-23** (clips saved when ours missed a frame the original or v3.0.3 got, 14:36 UTC 2026-11-22 to 00:55 UTC 2026-11-23; replayed at real speed with `scorecard\live\replayclip.py` in the local `js8live` container through `803477b` and `f1e6ca9`; check script `scorecard\live\.clipcheck.py`). The two builds give the same result on every clip. **7 of the 10 frames decode on replay although ours missed them live**: W3HFU Fast `KV5R: * ,` (14:36); Pop's Kiwi `KI4HDU: N0AAS HEARTBEAT SNR -06` (17:36), `KI4HDU: N0AAS HEARTBEAT SNR -08` and `KQ4DNM: KR4QMO HEARTBEAT SNR -12` (17:56); VE2RM `W3WON: AF4SH HW CPY?` (21:36); N1NTE-4 `HB9BMS: YO4TNV HEARTBEAT SNR -02` (23:27); K1HTV-4 `K2ROG: WD4KAV HEARTBEAT SNR +03` (00:55, missed live by `f1e6ca9` itself, got live by the original at q 0.583). Why live and replay differ is not known. **3 frames miss on replay too**, each got live only by v3.0.3: Pop's Kiwi Normal `+03 (27D` (16:18, v3.0.3 -14 dB, dt 0.52 s), W7PUA 14,078 kHz Normal `BTU` (20:36, -25 dB, q 0.65), N1NTE-4 Fast `NEAR DFW.` (23:17, -16 dB).
- **VPS processor load, measured 2026-11-23 01:23 to 01:25 UTC** (read-only probe over SSH, scratchpad `cpuprobe.py`: processor time of every live decoder program and of the whole machine every 0.1 s, 2 minutes = 8 Normal periods, station 65.60.164.132:8073 at 7,078 kHz): the VPS has 4 cores; the busiest 0.1 s on the machine used 2.00 cores; 0 of 1,192 samples above 2 cores. Per 15 s period: ours 0.29 to 0.57 processor-seconds, original 0.19 to 0.36, each v3.0.3 program under 0.1. Second run 01:26 to 01:28 UTC, station "0-30 mHz KiwiSDR & Wellbrook ALA1530LNP NA in West" at 7,078 kHz: busiest 0.1 s 2.10 cores, 1 of 1,192 samples above 2 cores, ours 0.30 to 0.73 processor-seconds per period. A 5-minute run was stopped early at Rob's word. **The live misses are not from an overloaded VPS** (on this station at this hour; a busier band was not measured).
- **Why 7 of the 10 decode on replay, found 2026-11-23** [S127]. Each clip was replayed at real speed through the build that ran live when the frame was missed (VPS `bin/`: `js8live_ours.bak-4f21eb5` until 18:56:34 UTC 2026-11-22, `.bak-4e9ecd2` until 22:16:11, `.bak-803477b` until 00:23:18 UTC 2026-11-23, then `f1e6ca9`; the container's `/opt/js8live_ours` has the same sha256 as the VPS `.bak-4f21eb5`), with every time stamp moved by a set number of ms (the engine places its periods by the first block's stamp, so a moved stamp moves the period start). Live and replay DT were compared on the same frames (live rows in the VPS `results/live.jsonl`). Results:

  | Clip (UTC, station, speed) | Frame | Live build | Live minus replay DT, other frames in the clip | Replay with the live build | `f1e6ca9` at 11 offsets, -50 to +200 ms in 25 ms steps | Cause |
  |---|---|---|---|---|---|---|
  | 14:36 W3HFU, Fast | `KV5R: * ,` | 4f21eb5 | +0.15 s | missed at 0, +100, +150 ms | 11 of 11 | read-length bug of 4f21eb5, fixed in 4e9ecd2 |
  | 17:36 Pop's Kiwi, Normal | `KI4HDU: N0AAS HEARTBEAT SNR -06` | 4f21eb5 | none to compare | missed at 0, +100, +150 ms | 11 of 11 | same |
  | 17:56 Pop's Kiwi, Normal | `KI4HDU: N0AAS HEARTBEAT SNR -08` | 4f21eb5 | +0.08 to +0.10 s | missed at 0, +100, +150 ms | 11 of 11 | same |
  | 17:56 Pop's Kiwi, Normal | `KQ4DNM: KR4QMO HEARTBEAT SNR -12` | 4f21eb5 | +0.08 to +0.10 s | missed at 0, +100, +150 ms | 11 of 11 | same |
  | 21:36 VE2RM, Normal | `W3WON: AF4SH HW CPY?` | 4e9ecd2 | +0.06 to +0.07 s | got at 0, +50, +75 ms; missed at +100 ms | 9 of 11 (missed at +25, +100) | borderline frame: decodes or not with a few tens of ms of period start; live miss not reproduced exactly |
  | 23:27 N1NTE-4 (sigmasdr.ddns.net), Normal | `HB9BMS: YO4TNV HEARTBEAT SNR -02` | 803477b | -0.94 s | got at 0, missed at -940 ms | 11 of 11; missed at -960, -940, -920 ms | live engine's period start 0.94 s off (below) |
  | 00:55 K1HTV-4, Normal | `K2ROG: WD4KAV HEARTBEAT SNR +03` | f1e6ca9 | 0.00 to +0.01 s | (done above) | 6 of 11 (missed at +25, +50, +100, +150, +175) | borderline frame; `VY1YV: WD4KAV HEARTBEAT SNR -22` sat 2 Hz away (1,497 Hz vs 1,499 Hz) in the same period |

  The original JS8Core on replay (0 and +100 ms) gives exactly its live result on the 17:36 and 17:56 clips (17:36: no decodes; 17:56: only `FOR QSO CQ CQ`), so a replay does reproduce live. **5 of the 7 were the replay using a newer build than live; they are not a live-only problem.** The 3 clips that miss on replay with every build: `+03 (27D` and `BTU` also miss with their live builds; `NEAR DFW.` (803477b) misses at 0 and decodes at -940 ms (its clip holds the 1.5 s audio gap, below).
  **Live period start off by 0.9 s on one station:** on N1NTE-4 (session from 22:47 UTC), ours minus v3.0.3 DT, median per 5 minutes, was +0.05 to +0.06 s up to 23:15, +0.24 s at 23:20, -0.75 s at 23:25, -0.92 s at 23:30, -0.84 s at 23:35; the original JS8Core moved the same (-0.92 s at 23:30). The change starts at the 23:17:40 clip's audio gap (one 1,743 ms step in the clip's stamps; the other 9 clips from 14:36 on step 87 to 110 ms). v3.0.3 is fed each period cut by the server's stamps, so it follows the stamps; both JS8Core programs place periods by sample count from their last alignment and re-align only when one block's stamp is more than 250 ms later than expected (`kTimestampToleranceMs`, `src\engine\engine.cpp:56`, check at :461), so stamp changes made in steps under 250 ms are never followed. Over all sessions, 138 of 4,714 frames decoded by both ours and v3.0.3 had DT more than 0.3 s apart: 133 in this session, 5 in session 42. Elsewhere the two agree within 0.2 s (ours minus v3.0.3, median per 30 minutes: +0.01 to +0.19 s, once -0.08 s on W7PUA, session 69). Not checked: which stamps after the gap were right (v3.0.3's DT on the same frames stayed near +0.2 s, as on other stations); how the server's `SampleClock` moved after the gap.
  Ruled out by reading or counting: duplicate filtering across periods (the decoded-frame list in `legacy_decode` is new for every decode, `legacy_decoder.cpp:1636`); a hinted decode taking the missed frame's place (no ours-only frame within 30 Hz of any missed frame in its period); the frame filed under another period (no match within 10 minutes, except real repeats: `W3WON: AF4SH HW CPY?` also at 21:35:15, got by all three; `NEAR DFW.` also at 23:20:10, got by all three).
- **How v3.0.3 keeps its period timing, and why our engine stayed 0.9 s off, researched 2026-11-23** [S128].
  - **v3.0.3 desktop** (tag `v3.0.3`, 4c592bd, `JS8_Mode/Detector.cpp`): one 60 s ring (`JS8_RING_BUFFER` = 1, `JS8_NTMAX` = 60 in `JS8_Include/commons.h`). On every audio write, `writeData` reads the PC clock (`DriftingDateTime::currentMSecsSinceEpoch`, the clock plus the user's time correction); when the second in the minute wraps to 0, the write position goes back to 0. So the ring is put back on the PC clock at the start of every UTC minute, and an audio dropout or a sample-count error can last at most until the next minute. `resetBufferPosition` (also called by `onDriftChanged` in `JS8_UI/mainwindow.cpp` when the time correction changes) moves the position to the clock's place in the minute and rotates the contents with it. The time of the data is taken as the time it is written, "assuming no latency" (comment in `secondInPeriod`).
  - **Our engine** (`src\engine\engine.cpp`, same rule as the original JS8Core since the initial commit 587e222): the ring is placed on UTC once (`align_ring`), at the first audio block, and again only when one block's stamp is more than 250 ms later than expected, when the sample rate changes, or when the app sets a time correction (`set_time_drift_ms`). No per-minute check. If one block's stamp is more than 250 ms **earlier** than expected, the engine stops using stamps for the rest of the session ("Capture timestamps lag audio sample timeline; using sample continuity", :451-459; the comment says this is for legacy Android stamps taken at callback delivery and for reference tests that submit audio faster than real time). From then on a later audio gap moves every period by the length of the lost audio until the program restarts. No project test uses `captured_at`.
  - **Reproduced on test audio** (`rn_flat` `S-06_0.wav` to `S-06_5.wav`, 6 Normal periods, 4 frames each, fed at real speed through `f1e6ca9`'s live program with made-up stamp faults; scratchpad `stamp_test.py`, 106 s, limit 125 s):

    | Feed | DT of the 4 frames, period 1 (truth 0.09, 0.15, 0.38, 0.63 s) | Periods 4 to 6 after the faults | Frames decoded, 6 periods |
    |---|---|---|---|
    | Clean stamps | 0.09, 0.15, 0.38, 0.62 | DT as in the truth list | 24 of 24 |
    | Gap: 1 s of audio lost at 37 s, stamps jump 1 s forward | same | DT as in the truth list (re-aligned) | 22 of 24 (2 lost in the gap's period) |
    | One stamp step 300 ms earlier at 20 s, no gap | same | DT as in the truth list | 24 of 24 |
    | The 300 ms earlier step at 20 s, then the 1 s gap at 37 s | same | every DT about 1.0 s too early (e.g. 0.61 → -0.39, 0.80 → -0.20), for the rest of the run | 20 of 24 (the gap's period not decoded at all) |

  - **On the live server** (VPS `journalctl -u js8live`, 23:10 to 23:45 UTC 2026-11-22, N1NTE-4): `SampleClock` restarted its time reference 9 times between 23:17:59 and 23:19:55 ("audio gap: time reference reset (audio stayed late 3 s)"), and once more at 23:35:00; many "audio arrived late ... then caught up" lines between. A restart sets the time from late blocks; when earlier-arriving blocks come in, the time moves back, which can be a step of more than 250 ms in one block. That fits the last row of the table, but it is not shown for this session: the live program sets no `on_log`, so the engine's switch is not visible, and the server keeps only 60 s of audio.
  - Who is affected: both JS8Core programs in the live test (original and ours, same rule), not v3.0.3 (fed whole periods cut by the server's stamps). In an app built on the engine: any capture whose stamps once run more than 250 ms behind, followed by any audio dropout, leaves every later period off until restart.
- **Live test fix: one steady time line for the JS8Core programs, built 2026-11-23 (Rob's go-ahead), live on the VPS from 02:33:46 UTC, counts not reset** [S129]. `scorecard\live\server.py` `audio_pump` (about 30 lines; old file kept as `server.py.bak-stamps` on the PC and the VPS, sha256 2e9afe36...fab9; new sha256 6453ad6e...2432): the original JS8Core and ours now get time stamps that never jump: each block's stamp is the session's first stamp plus the samples sent so far. Where the server's clock (`SampleClock`, unchanged) says audio was lost, the same length of silence is sent; where the clock moves back, that much audio is dropped (at most one 0.1 s block's worth per block); both only when the two time lines are more than `FEED_TOL_S` = 0.1 s apart (block-to-block wobble in the clips is ±13 ms). A loss over `FEED_JUMP_S` = 30 s is not filled: the stamps jump forward and the programs re-align, as before. The saved audio, the clips and v3.0.3's feed keep the clock's own stamps (unchanged). The `JS8_DUMP` copy now holds what the two programs get. New log lines: "decoder feed: ... ms of silence for lost audio", "... ms of audio dropped to stay on time", "... s of audio lost, decoders re-aligned".
  - **Offline check** (scratchpad `feed_test.py`: the real `audio_pump` with a fake clock, fake Kiwi and fake decoders; 90 s of audio, arrival delay 0.15 to 0.25 s; each block's true time known). Stamp error = stamp minus the true time of the block's first sample:

    | Made-up arrivals | Old: largest stamp step | Old: error after 44 s | New: largest stamp step | New: error after 44 s | New: log |
    |---|---|---|---|---|---|
    | No loss | -7 ms | +150 ms | 0 ms | +163 ms | none |
    | 2 s lost at 37 s | +2,090 ms | +150 to +154 ms | 0 ms | +240 ms | 2,077 ms of silence |
    | 2 s lost at 37 s, the next 4 s 1 s extra late, then a burst | +3,090 ms, then about 1 s back | +150 to +239 ms | 0 ms | +240 ms | 3,077 ms of silence, then 1,000 ms dropped |
    | 40 s lost at 37 s | +40,090 ms | +150 ms | +40,077 ms (re-align) | +240 ms | 40.1 s lost, re-aligned |

    In both versions the 3 s of audio held back after a loss (until `SampleClock` decides it was lost, `LATE_HOLD_S`) go out up to 1.84 s too early; that is the clock's rule, not changed.
  - **End to end:** the third row's arrivals on real test audio (`rn_flat` `S-06_0.wav` to `S-06_5.wav`, 24 frames), each feed replayed at real speed through `f1e6ca9`'s live program (scratchpad `replay_shift.py`, 124 s for both, limit 125 s each). Before the loss both read DT 0.16 s later than the truth list (the arrival delay). After it (periods 4 to 6, 12 frames): new feed 0.24 s later than the truth list on all 12 (`C WIND NW 21 K` 1.04 s, truth 0.80; `DL1ABC: EA4XYZ INFO?` 0.63 s, truth 0.39); old feed 1.24 s later on all 12 (`C WIND NW 21 K` 2.04 s). Decoded: new 21 of 24, old 20 of 24; period 3, which holds the loss, gives new 1 of 4 (`VA7ABC: JA1ABC`), old 0 of 4.
  - **Live, first 6 minutes** (02:33:46 to 02:40:06 UTC, KiwiSDR 65.60.164.132:8073, 7,078.0 kHz, Normal and other speeds): 56 frames counted: original JS8Core 45, ours 56, v3.0.3 (bug fixed) 44. DT minus v3.0.3's DT on the same frame: ours -0.02 to +0.03 s (44 frames, median 0.00), original -0.04 to +0.02 s (43 frames, median 0.00); before the change, per session, ours was +0.01 to +0.19 s later (median per 30 minutes). A real loss came in at once: at 02:34:49 "decoder feed: 15678 ms of silence for lost audio" (one `SampleClock` time reference reset), then at 02:35:02 "100 ms of audio dropped to stay on time". No error or traceback lines in the log.
- **Real-traffic test re-run for `f1e6ca9`, 2026-11-23** [S130]: ours only, Normal mode, all 48 sets of section 12, the same way as for `803477b` (section 13, [S109]); the original JS8Core and v3.0.3 decodes are the saved ones (their count lines are identical to the `803477b` run's). Whole messages received (every frame decoded), frames right, and wrong frames (decoded frames that were never sent):

  | Speed | Audio | Messages sent | Whole, `803477b` | Whole, `f1e6ca9` | Gain | Frames right, `803477b` → `f1e6ca9` | Gain | Wrong frames |
  |---|---|---:|---:|---:|---:|---:|---:|---:|
  | Normal | no fading | 22,400 | 64.0% (14,344) | 64.0% (14,344) | 0.00% | 40,318 → 40,319 | 0.00% | 1 → 1 |
  | Normal | 1 Hz fading | 22,400 | 52.8% (11,822) | 52.8% (11,823) | +0.01% | 34,644 → 34,647 | +0.01% | 1 → 1 |
  | Normal | busy band | 22,400 | 57.1% (12,796) | 59.8% (13,402) | +4.74% | 34,316 → 35,203 | +2.58% | 1 → 2 |
  | Normal | all | 67,200 | 58.0% (38,962) | 58.9% (39,569) | +1.56% | 109,278 → 110,169 | +0.82% | 3 → 4 |
  | Fast | no fading | 22,400 | 56.3% (12,621) | 56.4% (12,638) | +0.13% | 36,101 → 36,127 | +0.07% | 0 → 0 |
  | Fast | 1 Hz fading | 22,400 | 43.1% (9,649) | 43.1% (9,652) | +0.03% | 29,067 → 29,072 | +0.02% | 1 → 1 |
  | Fast | busy band | 22,400 | 49.5% (11,090) | 50.3% (11,266) | +1.59% | 30,148 → 30,495 | +1.15% | 0 → 0 |
  | Fast | all | 67,200 | 49.6% (33,360) | 49.9% (33,556) | +0.59% | 95,316 → 95,694 | +0.40% | 1 → 1 |
  | Turbo | all three | 67,200 | 35.6% (23,897) | 35.6% (23,897) | 0 | 71,197 → 71,197 | 0 | 1 → 1 |
  | Slow | no fading | 22,400 | 67.7% (15,155) | 67.6% (15,144) | -0.07% | 43,408 → 43,391 | -0.04% | 2 → 5 |
  | Slow | 1 Hz fading | 22,400 | 51.2% (11,460) | 51.2% (11,469) | +0.08% | 34,247 → 34,254 | +0.02% | 2 → 4 |
  | Slow | busy band | 22,400 | 64.0% (14,330) | 65.8% (14,745) | +2.90% | 38,403 → 39,197 | +2.07% | 3 → 6 |
  | Slow | all | 67,200 | 60.9% (40,945) | 61.5% (41,358) | +1.01% | 116,058 → 116,842 | +0.68% | 7 → 15 |
  | **All speeds** | **all** | **268,800** | **51.0% (137,164)** | **51.5% (138,380)** | **+0.89%** | **391,849 → 393,902** | **+0.52%** | **12 → 21** |

  - Against the others, all speeds: whole messages +27.3% against the original JS8Core (108,744), +23.0% against v3.0.3 (112,536); frames +23.0% and +19.8%. At the level where each speed decodes about half: Normal -18 dB 77.6% → 81.0%, Fast -15 dB 89.6% → 90.3%, Turbo -12 dB 86.0% (same), Slow -21 dB 59.3% → 60.0%.
  - Turbo gives exactly the same decodes on all 12 sets (its window was not changed), which also shows the run repeats exactly.
  - **Wrong frames 12 → 21** (21 of 393,923 decoded, 0.0053%, 95% range 0.0033% to 0.0081%; `803477b` 0.0031%, 0.0016% to 0.0053%). All 12 of `803477b`'s wrong frames are still there; 9 are new and none went away (by luck 1 time in 512). The 9 new ones: Slow `rs_crowd_c` S-06_28 (-6 dB), `rs_crowd_d` S-15_16 and S-15_26 (-15 dB), `rs_fade` S-12_65 (-12 dB), `rs_fade_d` S-12_121 (-12 dB), `rs_flat` S-09_155 (-9 dB), `rs_flat_dc` S-06_463 (-6 dB) and S-09_232 (-9 dB); Normal `rn_crowd_dc` S-06_24 (-6 dB). 8 of 9 are at Slow speed, and 4 come from files at -6 or -9 dB, where every sent frame decodes. Which pass accepted them: next bullet.
  - The test sets used to choose the window (section above) showed 0 or 1 wrong message per run; they hold 53,286 signals, too few to see a change of this size (9 more in 393,923 frames).
  - Time: the run shared the PC with another project's test container (`ft8score`, about 12 of 24 cores), so set times are not comparable with the `803477b` run. A first pass with the `803477b` limits skipped 8 sets over their limit; the decoder has no clock of its own (`steady_clock` only in the engine's callsign hints, off here), so those sets were run again with limits 1.3 times higher (all 34 remaining sets finished, 1,507 s, limit 2,467 s). Slowest per-file check before the run, 2 files per level, 16 at a time: `rs_crowd` 2.58 s per file (max 3.40 s), `rn_crowd` 0.63 s.
  - README results tables and `docs\decoder-vs-original.html` updated to these figures 2026-11-23.
- **The 9 new wrong frames, checked 2026-11-23** [S131]. Test copies of `f1e6ca9` and `803477b` (`legacy_decoder.cpp` patched to print one line per accepted decode: the outer subtraction pass 1 to 3, the decoder pass 1 to 11, hard errors, sync tones matched of 21, last-try ratio = discrepancy ÷ evidence (limit 0.065) and runner-up gap ÷ evidence (limit 0.0025)) were run on the 21 files holding a wrong frame; each decode was matched to its accept line by frequency (0.01 Hz) and time (0.005 s) in decode order (the Fast and Turbo files by frequency only). Both copies give the same decodes as the saved run.

  | Set | File | Wrong frame (`f1e6ca9`) | Hz, DT, reported SNR | Outer pass, decoder pass | Sync, ratio, gap | Real signal at the same place (decoded by both builds) |
  |---|---|---|---|---|---|---|
  | `rn_crowd_dc` | S-06_24 | `xru1tv7UANCZ` | 982.38, +1.03 s, -24 | 2, 8 | 13, 0.0586, 0.0038 | 982.44 Hz, +1.036 s, VU2XYZ ragchew `xku2LvtR3M9V` |
  | `rs_crowd_c` | S-06_28 | `vPK4-N6qUpwU` | 1,465.62, +0.03 s, -28 | 2, 8 | 12, 0.0565, 0.0048 | 1,466.04 Hz, +0.041 s, HL2XYZ ragchew `+GI1++++++++` |
  | `rs_crowd_d` | S-15_16 | `Uct8thiUIBy0` | 733.38, +0.72 s, -26 | 3, 11 | 11, 0.0443, 0.0042 | 732.20 Hz, +0.711 s, VA3OSO short `Uct1tgiUEFy0` (8 of 12 characters the same) |
  | `rs_crowd_d` | S-15_26 | `vaj203Msssss` | 653.62, +0.68 s, -26 | 3, 11 | 8, 0.0345, 0.0028 | 651.55 Hz, +0.674 s, BV2ABC relay `xrk324V+++++` |
  | `rs_fade` | S-12_65 | `xWt9tNEGGj+9` | 506.25, +0.14 s, -31 | 2, 8 | 9, 0.0553, 0.0047 | 504.84 Hz, +0.127 s, VA3OSO weather `Uct1t+GGOry0` |
  | `rs_fade_d` | S-12_121 | `HQM4rP049Xrn` | 1,911.00, +0.20 s, -27 | 2, 8 | 12, 0.0604, 0.0051 | 1,910.62 Hz, +0.207 s, ZS6ABC CQ `4QgLlQADPQrv` |
  | `rs_flat` | S-09_155 | `1DTvVgmvu4eH` | 1,875.00, +0.71 s, -28 | 2, 8 | 10, 0.0430, 0.0102 | 1,875.43 Hz, +0.710 s, DL/W1XYZ ragchew `aDUvPTmvOUeR` |
  | `rs_flat_dc` | S-06_463 | `AuMNefl4ujd8` | 1,459.88, -0.02 s, -19 | 2, 8 | 10, 0.0370, 0.0052 | 1,461.56 Hz, -0.027 s, VE3XYZ heartbeat `3u6Kefl4ujd8` (9 of 12 the same) |
  | `rs_flat_dc` | S-09_232 | `t6M07yBP1VH+` | 1,436.44, -0.19 s, -28 | 2, 8 | 13, 0.0607, 0.0076 | 1,436.42 Hz, -0.200 s, BV2ABC ragchew `J-dUwI9m1drl` (decoded first, outer pass 1, pass 1, 0 hard errors, sync 20) |

  - **All 9 are last-try results** (pass 8 on the plain reading: 7; pass 11 on the spread reading: 2), **all on the second or third time through the file**, after subtraction, and **each sits on a real signal that the same decoder had already decoded and removed**: within 2.1 Hz and 0.03 s of it. None of the 9 texts is a sent frame in any of the 48 sets. In every one of the 9 files `803477b` decodes the same real signal and nothing wrong there; both builds decode every real frame in 7 of the 9 files, and `f1e6ca9` decodes 3 more real frames than `803477b` in each of the other 2 (`rs_crowd_d` S-15_16: 45 → 48 of 57; S-15_26: 48 → 51 of 59).
  - **The 12 wrong frames both builds share are a different kind:** 11 of 12 on the first time through the file (`rt_flat_dc` S-15_321 on the second), in 9 of 12 the nearest real signal (within 1.5 Hz) was not decoded at all (a weak signal read wrong, not a leftover), in 2 there is no real signal within 9 Hz (`rn_fade_d` S-12_473: 9.8 Hz away; `rs_fade` S-06_61: 27 Hz), and in 1 (`rs_flat_dc` S-15_172) the real signal 0.4 Hz away was decoded, but in the same first time through.
  - **Reading (my call, from these 21):** with the longer window, removing a decoded signal leaves more of it behind (Slow 11,520 samples = 0.96 s, Normal 5,760 = 0.48 s), and the last try then turns that leftover into a frame that passes the CRC. 7 of the 9 files have drift or fading (`rn_crowd_dc`, `rs_crowd_d` twice, `rs_fade`, `rs_fade_d`, `rs_flat_dc` twice), where a longer window follows the signal's changes less closely; 2 have neither (`rs_flat` S-09_155 plain, `rs_crowd_c` S-06_28 clock off only). How much leftover each window leaves is not measured. The 9 passed the acceptance limits with ratio 0.0345 to 0.0607 (limit 0.065) and gap 0.0028 to 0.0102 (limit 0.0025); the 12 shared ones 0.0337 to 0.0645 and 0.0026 to 0.0087. How right last-try results compare is not measured.
  - The cost of refusing such results, and how other decoders treat a decode at the place of one already decoded: next bullet.
- **Refusing a last try on an already-decoded signal: researched, tested and built 2026-11-23** [S132] [S133].
  - **Other decoders, from their source:** none checks a new decode's position against earlier decodes; all drop repeats by message content only. WSJT-X `ft8_decode.f90` drops a decode whose message text was already decoded this period; `sync8.f90` drops a candidate within 4.0 Hz and 0.04 s of a stronger candidate found in the same search (before decoding, not against decodes); `ft8b.f90` rejects a decode with 10 or fewer of 21 sync tones matched and SNR below -25 dB, and subtracts each decode before that check. ft8_lib: a hash of the message content, no subtraction. JS8Call-improved v3.0.3 `JS8.cpp`: no last try at all (belief propagation only, fixed depth 2), repeats dropped by frame type and content; `soft_combiner.h` keys a weak signal by 1 Hz and 100 ms bins plus a 32-bit sign pattern and adds up readings across periods, but never blocks a decode. CE3TSK [S112] (item 34, report ranges; item 46, the same for FT4; its `chkfalse8` check) tests content against "phantom" decodes, mangled copies of a real signal, and keeps overlapping stations on the same frequency; JS8 free text has no such fixed fields.
  - **Count from the saved `f1e6ca9` decodes** (Normal mode, all 48 sets, test copy printing each accept; the same decodes as the saved run on all 48): right frames 393,902, of them 9,316 last-try (Normal 2,760, Fast 2,296, Turbo 1,886, Slow 2,374); wrong 21, all last-try. Rule "refuse a last-try result within ΔF Hz and ΔT s of a frame reported earlier in the period", counted on those decodes, repeats of an already-reported frame left out:

    | ΔF, ΔT | Right removed | Wrong removed |
    |---|---:|---:|
    | 1 Hz, 0.05 s | 0 | 5 |
    | 2 Hz, 0.05 s | 0 | 7 |
    | 2.5 Hz, 0.05 s | 0 | 8 |
    | 3 Hz, 0.05 s | 0 | 9 (the 9 new ones) |
    | 3 Hz, 0.1 s | 0 | 9 |
    | 5 Hz, 0.1 s | 2 | 9 |

    The 9 sat 0.0 to 2.62 Hz and at most 0.02 s from an earlier decode. 3 Hz and 0.05 s was chosen on these sets, so it was then checked on fresh ones.
  - **First test copy, refuse every near last try: loses right frames.** Built in a test copy (refused results go on to the next pass, as any failed pass does) and run on all 48 sets: Normal, Fast and Turbo unchanged apart from 1 wrong frame removed (`rn_crowd_dc` S-06_24); Slow wrong 15 → 7, but right frames 116,842 → 116,834 (13 lost, 5 gained, all in `rs_crowd_d` and `rs_crowd_dc`) and whole messages 41,358 → 41,352. Cause, from a log of each refusal in 6 of those files: all 22 refusals were the same frame decoded again at its own place in a later time through the file. In `f1e6ca9` that repeat is subtracted a second time, which removes more of the signal for the decodes after it; the count above left repeats out, so it could not show this.
  - **Second test copy, refuse only a different frame:** a last-try result is refused when a frame with different text was reported within 3 Hz and 0.05 s, and no frame with its own text was. Normal mode:

    | Sets | Right frames | Wrong frames | Whole messages |
    |---|---:|---:|---:|
    | Saved 48 sets (seed 2101), all speeds | 393,902 → 393,902 (0 lost, 0 gained) | 21 → 12 (exactly the 9 new ones removed, 0 added) | 138,380 → 138,380 |
    | Fresh 24 sets (seed 2102, Normal and Slow speed, all 12 kinds each), Normal mode | 226,539 → 226,539 | 14 → 8 (Normal speed 2 → 1, Slow 12 → 7) | 80,858 → 80,858 |
    | Same 24 fresh sets, Deep | 231,257 → 231,257 | 53 → 35 (Normal speed 16 → 10, Slow 37 → 25) | 82,639 → 82,639 |

    No right frame lost or gained and no wrong frame added in any of the three runs. The fresh sets were made in the test machine one at a time (same generator and message list as section 12, seed 2102), decoded rule off and on, then deleted; Fast and Turbo were left out of the fresh run because they had none of the 9 new wrong frames and the rule changed nothing there on the saved sets.
  - **Deep's wrong frames on real-style traffic, new:** on the 24 fresh sets Deep gives 53 wrong frames against Normal mode's 14 (3.8 times; 0.023% and 0.0062% of right frames), for +2.1% right frames (231,257 against 226,539). Section 4 measured Deep at about 1.5 times the wrong-message chance on noise and synthetic sets [S13]. With the rule Deep still has 35. Which passes accept them is not checked yet.
  - **Built 2026-11-23 as `6012b1e`** in `src\decoder\legacy_decoder.cpp`: `kLastTryNearHz` = 3.0, `kLastTryNearSeconds` = 0.05, `different_frame_near`, checked after the CRC on passes 8 to 11 only; the callsign-hint retry is not checked. 19 of 19 project tests pass. The built decoder on all 48 sets (Normal mode, 2,441 s with another project's container using most of the CPU; limit per set 2.5 times the usual, all 48 finished): the same decodes as the second test copy, right frames 393,902, wrong 12, whole messages 138,380. README and `docs\decoder-vs-original.html` updated to these figures 2026-11-23.
- **Subtraction window on live audio: 3 symbols kept, 2 symbols tested and not built (2026-11-23)** [S134].
  - **Why it was looked at:** of the 44 frames ours missed live between 22:16 UTC 2026-11-22 and 19:18 UTC 2026-11-23 that the original or v3.0.3 got, 13 decode offline with the 1,400-sample window (`4e9ecd2`, `803477b`) and not with 3 symbols (`f1e6ca9`, `6012b1e`). Most are heartbeat replies with another station 7 to 15 Hz away.
  - **All 51 saved clips** (10 from 2026-11-22, 41 from 2026-11-23), each frame's period decoded offline at 6 window lengths (Normal speed: 1,400 samples = 0.73 symbol):

    | | 1,400 samples | 1 symbol | 1.5 symbols | 2 symbols | 2.5 symbols | 3 symbols | Original | v3.0.3 |
    |---|---:|---:|---:|---:|---:|---:|---:|---:|
    | Missed frame decoded (of 51) | 44 | 42 | 42 | 41 | 36 | 30 | 36 | 32 |
    | All frames in the 47 periods | 196 | 194 | 197 | 196 | 190 | 183 | 172 | 165 |

    A clip is saved only when ours misses a frame, so the 41 newer clips lean against the 3-symbol window that was live when they were saved. The frames other than the missed ones change by about 1 between 1,400 samples and 3 symbols.
  - **Continuous live recording** (`/tmp/live_dump.bin`, 10 minutes, 2026-11-21, 39 Normal periods): 44 frames at 1,400 samples, 42 at 3 symbols. Too few to decide.
  - **How steady real signals are, symbol by symbol.** A test copy printed, for every subtracted signal, its strength and phase per symbol (signal times the reference, averaged over each symbol). Medians, strongest group (per-symbol signal-to-noise 30 to 100):

    | Audio | Level change at a tone change | Level change, same tone | Level spread between the 8 tones | Phase jump at a tone change (middle half of each symbol) | Middle half ÷ outer quarters |
    |---|---:|---:|---:|---:|---:|
    | Real clips and recording (264 signals in all) | 1.62 dB | 0.90 dB | 0.101 | 30.7° | 1.004 |
    | `rn_flat` (real-style, flat) | 0.88 dB | 0.84 dB | 0.023 | 20.5° | 0.999 |
    | `rn_crowd` (60 signals per file) | 1.69 dB | 1.04 dB | 0.044 | 21.4° | 0.998 |
    | Fresh `xc_q` (60 signals, two paths: 0.1 Hz spread, 2 ms delay; seed 2201) | 2.19 dB | 1.24 dB | 0.112 | 29.4° | 1.003 |

    Real signals carry a different level and phase on each tone, as two-path propagation gives (2 ms delay turns the 43.75 Hz span of the 8 tones into about 31° of phase). Middle ÷ outer near 1.00 everywhere: start-time error is ruled out. The two-path set matches the real figures, **and on it 3 symbols still beats 1,400 samples**: `xc_q` 3,552 → 3,755 frames in 100 files (+5.7%), `xc_m` (0.5 Hz, 1 ms) 3,050 → 3,251, `xc_f` (flat) 4,383 → 4,479. The ITU 4-signal sets (`itu_mm`, `itu_mv`, `itu_lm`, `ffade`, `itu_hm_s`, `rn_fade`) give the same frames at every length: their signals do not overlap.
  - **Frame-end correction** (WSJT-X `endcorrection`, put in a test copy): no change again. 3 symbols 30 of 51 missed frames with or without it; `xc_f` 4,479 / 4,479, `xc_q` 3,755 / 3,754.
  - **WSJT-X FT8 today** (`lib/ft8/subtractft8.f90`, master): `NFILT=4000` (2.08 symbols at 1,920 samples per symbol), cos² taps, the frame-end correction, and an optional start-time refinement that measures what is left at -90, 0 and +90 samples and subtracts at the best fit (no subtraction if no minimum is found).
  - **The live log settles the net effect.** VPS `results/live.jsonl`, rows merged per frame (each frame is logged again when a later decoder reports it), frames in a period with an audio gap left out. "Near" = another decoded frame within 20 Hz in the same period:

    | Window live | Hours | Near frames: others got, ours missed | Near frames: ours only | Frames alone: ours missed | Frames alone: ours only |
    |---|---:|---:|---:|---:|---:|
    | 1,400 samples (`4e9ecd2` 3.3 h, `803477b` 2.1 h) | 5.4 | 0 of 151 | 43 of 194 (22%) | 4 of 1,739 | 125 of 1,864 (6.7%) |
    | 3 symbols (`f1e6ca9` 18.9 h, `6012b1e` 1.1 h) | 20 | 12 of 370 (3.2%) | 205 of 575 (36%) | 33 of 4,898 | 411 of 5,309 (7.7%) |

    The 3-symbol window costs about 3 in 100 near frames others get and adds about 14 in 100 near frames only ours gets. Different hours carry different traffic; the original and v3.0.3 running beside ours on the same audio are the yardstick.
  - **2 symbols, tested** (test copy of `6012b1e` with the length settable, `JS8_FSYM=2.0`; Turbo not run, it keeps 1,400 samples). Saved real-style sets (seed 2101), Normal mode, against `6012b1e`:

    | Speed | Whole messages, 3 symbols | 2 symbols | Right frames lost / gained | Wrong frames 3 / 2 |
    |---|---:|---:|---:|---:|
    | Normal (12 sets) | 39,569 | 39,513 (-56) | 98 / 25 | 3 / 3 |
    | Fast (12 sets) | 33,556 | 33,508 (-48) | 118 / 17 | 1 / 1 |
    | Slow (12 sets) | 41,358 | 41,371 (+13) | 160 / 211 | 7 / 7 |

    Fresh crowded sets (seed 2301, made after the clip tests; flat and two-path 0.1 Hz / 2 ms at each speed; Slow two-path 233 of 288 files, the rest not made within its limit), Normal mode:

    | Speed | Whole messages, 3 symbols | 2 symbols | Wrong frames 3 / 2 |
    |---|---:|---:|---:|
    | Normal | 5,805 | 5,777 (-28, -0.5%) | 0 / 0 |
    | Fast | 4,740 | 4,736 (-4) | 1 / 1 |
    | Slow | 7,704 | 7,717 (+13) | 1 / 0 |

  - **Verdict (my call, from these counts):** keep 3 symbols. 2 symbols loses at Normal and Fast on both test batches and gains a little at Slow. Its gain on the clips cannot be measured without the clips' lean. A live run cannot settle a difference this small: the near-frame "ours only" count over 20 hours (205) varies by about ±14 by chance alone. The 13 missed frames are the price of the 3-symbol window's net gain. Not built; the live VPS stays on `6012b1e`.

### Lead 2 counted: the 300-candidate limit (2026-11-23) [S136]

- **How many candidates can fit at all.** After a candidate is picked, every other entry within `Mode::az` Hz of it is dropped (`find_candidates`, `src\decoder\legacy_decoder.cpp`), so picked candidates sit at least 2 frequency bins apart. In the 200 to 2,500 Hz search range (`nfa`, `nfb`), before the sync threshold:

  | Speed | Bin | `az` | Closest two picks | Most candidates that fit |
  |---|---:|---:|---:|---:|
  | Normal | 3.125 Hz | 4.0 Hz | 6.25 Hz | 369 |
  | Fast | 5 Hz | 8.0 Hz | 10 Hz | 231 |
  | Turbo | 10 Hz | 12.0 Hz | 20 Hz | 116 |
  | Slow | 1.5625 Hz | 2.0 Hz | 3.125 Hz | 737 |

  Fast and Turbo can never reach 300. Normal and Slow can.
- **Counted** (test copy of the current decoder, `6012b1e`, with each candidate search printing how many candidates it kept and how many the limit cut; Normal mode; one search per outer pass, up to 3 per file):

  | Audio | Speed | Files | Searches | Largest count | Median, first search | Searches at 300 |
  |---|---|---:|---:|---:|---:|---:|
  | `rn_crowd`, `_c`, `_d`, `_dc` (real-style busy band) | Normal | 1,152 | 2,595 | 153 | 67 to 69 | 0 |
  | `rn_fade`, `_c`, `_d` | Normal | 11,520 | 18,784 | 72 | 34 to 35 | 0 |
  | `rs_crowd`, `_c`, `_d`, `_dc` (real-style busy band) | Slow | 1,152 | 2,632 | 290 | 105 to 123 | 0 |
  | `ecrowd`, `ecrowd3`, `ecrowd_c`, `_d`, `_dc` (60 stations per file) | Slow | 210 | 593 | 104 | 77 to 83 | 0 |
  | Live: all 105 VPS clips (96 of frames ours missed, 9 of frames v3.0.3 missed), cut into 15 s windows (not on period boundaries) | Normal | 208 | 234 | 141 | 85 | 0 |
  | Live: the same clips, cut into 30 s windows | Slow | 94 | 94 | 205 | 137 | 0 |
  | Live: continuous recording, 10 minutes, 2026-11-21 | Normal | 39 | 39 | 95 | 20 | 0 |
  | Live: the same recording | Slow | 19 | 19 | 134 | 29 | 0 |

  No candidate was cut by the limit in any search.
- **Where high counts come from: strong signals.** `rs_crowd`, first search, 4 files per level (60 stations per file): -6 dB 239 to 290, -15 dB 134 to 144, -21 dB 82 to 86, -27 dB 26 to 36. One strong signal gives several candidates. The 60-station `ecrowd` sets are all weak signals and stay at 104 or less.
- Not run: `rn_fade_dc`, the 4 `rn_flat` sets, the 8 `rs_fade` and `rs_flat` sets (4 stations per file; `rn_fade` stays at 72), Deep (the first search is the same as Normal mode's).
- **Verdict:** the limit is never reached; the closest is 290 of 300 at Slow speed with 60 strong stations. Lead closed, nothing changed. A Slow band with more strong stations than that could reach it; the candidates cut would be the lowest-scoring ones.

### Why ours missed live frames: the 68 clips of `f1e6ca9` and `6012b1e` sorted by cause (2026-11-23) [S137]

- **The clips.** The VPS `results/clips` held 101 clips of frames ours missed live that the original or v3.0.3 got (the server saves one only then), plus 9 `v303miss_` clips of frames v3.0.3 missed (not used here; the 105 clips counted in "Lead 2 counted" above are 96 of ours and the first 9 of these). 68 of the 101 were missed by the two current builds (`f1e6ca9` from 00:23:18 UTC 2026-11-23, 41 clips; `6012b1e` from 19:15:45 UTC, 27 clips). The 33 from older builds were covered in [S127] and [S134].
- **Method.** Each frame's period cut from its clip by the clip's time stamps and decoded offline with the build that ran live, the original JS8Core and v3.0.3; then, for the frames ours decodes offline, the live decode rebuilt step by step (below). `f1e6ca9` and `6012b1e` give the same result on all 101.
- **Causes:**

  | Cause | Clips | How it was shown | Example (UTC, sender) |
  |---|---:|---|---|
  | The server's decoder feed jumped during the frame: 100 ms or more of silence put in, or audio dropped | 13 | decodes offline; a "decoder feed" line in the VPS log while the frame's audio arrived | 11:13:00 `VY1YV: N0KQX HEARTBEAT SNR -13` and two more frames in that period (silence put in 3.3 s and 8.7 s into it) |
  | The engine decodes before the period ends (Normal: 13.64 s into the 15 s period) | 10 | decodes offline; misses once the audio after the engine's decode point is zeroed (7 clips), or zeroed and the period started where the live engine put it, 0.04 to 0.08 s off (3 more, frames that decode or not with a few tens of ms) | 08:32:00 `IZ1KJG: PA3ATX HEARTBEAT SNR -12`, DT 1.18 s; 02:40:15 `KF0DRT: KE5OTG HEARTBEAT SNR -06`, DT 0.13 s |
  | The 3-symbol subtraction window, a stronger station 2 to 48 Hz away | 25 | misses offline; decodes with the 1,400-sample window (test copy of `6012b1e`, `JS8_FLEN=1400`) | 22:39:30 `KF0DRT: KD2UWR HEARTBEAT SNR +07`, a +4 dB station 30 Hz away |
  | Other decoder misses | 6 | misses offline with both windows; Deep gets 1 (08:35:15 `W5SDR: KD2UWR`) | 00:55:00 `K2ROG: WD4KAV HEARTBEAT SNR +03`, a +9 dB station 2 Hz away; nobody decodes it offline |
  | Not found | 14 | decodes offline, with the live period start and the zeroed tail, with the hint list ours had live, and after 30 earlier periods through the same decoder objects; decodes on replay at real speed through the live program in 13 of 14; the live result was not filed under another period | 21:12:00 `K4HWK: KI5ZLP HEARTBEAT SNR -19` (a +5 dB station 1 Hz away); in 4 of the 14 ours decoded live a stronger station 1 to 5.2 Hz away, in the other 10 nothing within 5.2 Hz |

- **The feed jumps, over the whole live log** (VPS `results/live.jsonl` since 02:33:46 UTC 2026-11-23, last row per frame, audio-gap periods left out; 788 corrections in the VPS log, 571 silence and 217 dropped; frames v3.0.3 got, since v3.0.3 is fed by the server's clock and not by this feed):

  | Speed | Frames with a correction during their audio | Ours got | Original got | Frames without | Ours got | Original got |
  |---|---:|---:|---:|---:|---:|---:|
  | Normal | 37 | 27 (73%) | 23 (62%) | 5,484 | 5,450 (99.4%) | 5,369 (97.9%) |
  | Fast | 6 | 3 (50%) | 3 (50%) | 866 | 863 (99.7%) | 846 (97.7%) |
  | Turbo | 1 | 0 | 0 | 150 | 150 | 146 |
  | Slow | 1 | 1 | 1 | 46 | 46 | 45 |

  The corrections are the live-test fix of [S129] (`scorecard\live\server.py` `audio_pump`): silence is put in or audio dropped whenever the server's clock and the samples sent are more than `FEED_TOL_S` = 0.1 s apart. Of the 788: 571 silence, 509 of them 1 s or longer, each right after a "time reference reset" (audio late 3 s), and 62 of 100 to 300 ms; 217 dropped, 199 of them 100 to 300 ms. In the 13 clips every correction inside the frame is 100 to 115 ms (the 0.1 s limit just passed), and the clips hold 98% to 100% of their period's audio. A jump of 0.1 s in the middle of a frame moves every later symbol by about 0.6 symbol at Normal speed. It costs ours and the original alike, not v3.0.3. Not changed.
- **The engine's early decode, over the whole live log** (same frames, Normal speed, by v3.0.3's DT): ours got 99.1% to 99.3% of frames starting before 0.5 s (4,842 of 4,877), 98.8% of DT 0.5 to 0.8 s (422 of 427), 97.9% of 0.8 to 1.2 s (139 of 142), 98.7% of 1.2 s or later (74 of 75); the original 98.1% to 98.4%, then 95.6%, 93.7%, 85.3%. The decode point is `required` in `src\engine\engine.cpp` (lines 1086 to 1087): 79 symbols plus the start delay plus 0.5 s, one attempt per period (`retry = period`); the decoder fills the rest of the period with zeros. Not changed.
- **The window, over the whole live log** ("near" = another decoded frame within 20 Hz in the same period): `f1e6ca9` (18.9 h) missed 12 of 347 near frames others got and got 196 only ours got; `6012b1e` (6.1 h) 9 of 275 and 128; `803477b` with 1,400 samples (2.1 h) 0 of 68 and 16. The 25 clips are the price of the 3-symbol window's gain [S134]; it stays.
- **Open:**
  - The 14 not found need the exact audio the live program got: the server's `JS8_DUMP` copy (`/tmp/live_dump.bin`) is not on and is set in the VPS service environment.
  - Decoder feed corrections inside a frame: moved to between periods in [S138], not yet live.
  - The engine's early decode: what JS8Call itself does at the period end has not been looked up.
  - A second decode of a strong station's neighbourhood with the 1,400-sample window, for the 25: idea only, not researched.

### The next 65 clips of `6012b1e` and `149b046` sorted by cause (2026-11-25) [S145]

- **The clips.** The VPS `results/clips` clips of frames ours missed live, saved after the 101 of [S137]: 65, from 01:58 UTC 2026-11-24 to 17:10 UTC 2026-11-25. 61 were missed by `6012b1e` (live until 15:14:52 UTC 2026-11-25), 4 by `149b046` (live since). All Normal speed but 3 Fast. Who got them live: original and v3.0.3 19, original only 18, v3.0.3 only 28. Copied to `scorecard\live\vps_clips\`.
- **Method.** The same as [S137]: each frame's period cut from its clip and decoded offline with the build that ran live, the original JS8Core and v3.0.3. Frames ours decodes offline: feed corrections in the VPS log during the frame, the audio after the engine's decode point zeroed, then also the period start moved by ours' live DT shift (median over the period's frames ours got both live and offline). Frames ours misses offline: the same build with the 1,400-sample window (`JS8_FLEN=1400`) and with Deep. The 12 left over: replayed at real speed through the live program (`bin/js8live_ours.bak-6012b1e`, `bin/js8live_ours` for `149b046`), and `live.jsonl` searched for the same frame filed under another period up to 120 s away (none).
- **Causes:**

  | Cause | `6012b1e` | `149b046` | How it was shown | Example (UTC, sender) |
  |---|---:|---:|---|---|
  | The server's decoder feed jumped during the frame | 8 | 0 | decodes offline and with the engine's decode point; a correction of 100 to 114 ms of silence in the VPS log 5.8 to 8.5 s into the period | 16:35:30 2026-11-24, one correction of 101 ms 6.5 s in: 3 frames starting then lost (2 Normal, 1 Fast) |
  | The engine decodes before the period ends | 7 | 0 | decodes offline, misses once the audio after the engine's decode point is zeroed | 14:59:45 2026-11-25 `K4KUS: KG4UHM HEARTBEAT SNR -03`, DT 0.78 s |
  | The same, with the period start where the live engine put it | 6 | 0 | decodes with the tail zeroed, misses with the start moved by ours' live DT shift (-0.08 to +0.08 s); 3 of the 6 decode at every 0.05 s step from -0.15 to +0.15 s and miss only at the live shift | 13:14:30 2026-11-24 `KJ4CTD: KB7ITU HEARTBEAT SNR -07` (decodes with the start 0 to +0.15 s off, live shift -0.04 s) |
  | The 3-symbol subtraction window, a stronger station 1 to 46 Hz away | 16 | 2 | misses offline; decodes with the 1,400-sample window | 15:34:00 2026-11-25 `DE WD...`, a station 7 Hz away |
  | Decodes only with Deep | 3 | 0 | misses offline with both windows, decodes with `--deep` | 23:24:30 2026-11-24 `M6AQW: @HB HEARTBEAT IO91`, nothing within 20 Hz |
  | Other decoder misses | 11 | 0 | misses offline with both windows and with Deep | 13:25:30 2026-11-24 `WD4U: N0NSR HEARTBEAT SNR +02`, a station 3 Hz away |
  | Not found | 10 | 2 | decodes offline with the tail zeroed and with the live start; the live program decodes 9 of the 12 on replay at real speed (both `149b046` ones among them); not filed under another period | 07:49:30 2026-11-24 `K7YXZ: KO4THO HEARTBEAT SNR -24`, misses on replay too |

- **What `149b046` changes for the 61 of `6012b1e`:** it decodes 3 of the 30 that `6012b1e` misses offline (two of the window cause, one of the other misses: 12:56:30 2026-11-24 `KQ4MCA: WD5EED HEARTBEAT SNR +14`, DT -1.35 s). The other 31 that `6012b1e` decodes offline, `149b046` decodes too.
- **Against [S137]** (68 clips): feed jumps 13 → 8, early decode 10 → 13, window 25 → 18, other misses 6 → 14 (3 of them Deep gets), not found 14 → 12. Every feed correction inside these frames was under 0.3 s, the size [S138] moves to between periods; [S138] is still not on the VPS (`server.py` there is the 2026-11-24 00:17 UTC copy).
- **Open:** the same as [S137]. The 12 not found still need the exact audio the live program got (`JS8_DUMP`, set in the VPS service environment).

### The next 37 clips of `149b046` and `3b929d4` sorted by cause, and all 203 decoded with `3b929d4` (2026-11-27) [S158]

- **The clips.** The VPS `results/clips` clips of frames ours missed live, saved after the 65 of [S145]: 37, from 18:23 UTC 2026-11-25 to 00:25 UTC 2026-11-27. 35 were missed by `149b046` (live until 22:38:18 UTC 2026-11-26), 2 by `3b929d4` (live since; both in the 00:25:45 UTC 2026-11-27 period). All Normal speed but 2 Fast. Who got them live: original and v3.0.3 8, original only 15, v3.0.3 only 14. All 203 clips are now in `scorecard\live\vps_clips\`.
- **Method.** The same as [S145], with that run's scripts (builds and paths changed). The cut reproduces [S145]: on its 65 clips the build that ran live decodes 33 offline and `149b046` 36, as there.
- **Causes:**

  | Cause | `149b046` | `3b929d4` | How it was shown | Example (UTC, sender) |
  |---|---:|---:|---|---|
  | The server's decoder feed jumped during the frame | 2 | 0 | decodes offline and with the tail zeroed; one correction of 100 ms of dropped audio inside the frame in the VPS log | 12:20:30 2026-11-26 `N3MEL: KD2UWR HEARTBEAT SNR +05`, 100 ms dropped 3.9 s in (the other: 20:20:00 2026-11-25, Fast, 4.2 s in) |
  | The engine decodes before the period ends | 0 | 2 | decodes offline, misses once the audio after the engine's decode point is zeroed | 00:25:45 2026-11-27 `K1SQ: @HB HEARTBEAT EM74` (DT 0.54 s) and `KN4USN: @ALLCALL CQ EM45` (DT 0.30 s), the same period |
  | The same, with the period start where the live engine put it | 2 | 0 | decodes with the tail zeroed, misses with the start moved by ours' live DT shift (+0.02 and +0.06 s) | 09:53:15 2026-11-26 `WB7TSQ: K0ION HEARTBEAT SNR +03` (shift +0.02 s) |
  | The 3-symbol subtraction window, a stronger station 2 to 36 Hz away | 16 | 0 | misses offline; decodes with the 1,400-sample window | 20:35:00 2026-11-26 `VY1YV: KD2UWR HEARTBEAT SNR -14`, a station 2 Hz away |
  | Decodes only with Deep | 1 | 0 | misses offline with both windows, decodes with `--deep` | 18:44:30 2026-11-25 `K4HWK: WR9R HEARTBEAT SNR -09`, -3 dB, nearest other frame 98 Hz away |
  | Other decoder misses | 10 | 0 | misses offline with both windows and with Deep | 21:45:15 2026-11-25 `WD4U: KD9MZP HEARTBEAT SNR +02`, -3 dB, nearest other frame 101 Hz away |
  | Not found | 4 | 0 | decodes offline with the tail zeroed and with the live start; not filed under another period up to 120 s away; the live program (`/opt/js8live_ours_149b046`) decodes 3 of the 4 on replay at real speed | 20:57:15 2026-11-25 `KI4HDU: KI5WTH HEARTBEAT SNR -13`, misses on replay too |

  1 of the 4 not found (03:23:45 2026-11-26 `NT5DF: KQ4NKF HEARTBEAT SNR -23`) had no other frame from ours in its period, so its live start could not be measured; it misses at 4 of the 7 start steps from -0.15 to +0.15 s and decodes on replay.
- **Against [S145]** (65 clips): feed jumps 8 → 2, early decode 13 → 4, window 18 → 16, Deep only 3 → 1, other misses 11 → 10, not found 12 → 4.
- **All 203 clips with `3b929d4`** (each missed frame's period decoded offline; "live build" = the build that ran when the frame was missed, where a test program of it exists here; the 29 clips of `4f21eb5` have none):

  | Clips | Count | Live build | `149b046` | `3b929d4` | Original | v3.0.3 |
  |---|---:|---:|---:|---:|---:|---:|
  | [S137] | 101 | 40 of 72 | 64 | 65 | 68 | 57 |
  | [S145] | 65 | 33 of 65 | 36 | 40 | 45 | 31 |
  | This section | 37 | 10 of 37 | 10 | 11 | 19 | 13 |
  | All | 203 | 83 of 174 | 110 | 116 | 132 | 101 |

- **`3b929d4` against `149b046` on the missed frames:** 6 gained, 0 lost, the same with the audio after the engine's decode point zeroed. The 6: 18:13:00 2026-11-23 `WB5BNV: N0KQX HEARTBEAT SNR +14`; 13:24:30 2026-11-24 `KJ4CTD: N4TH HEARTBEAT SNR +05` and `KU4B: N4TH HEARTBEAT SNR +03`; 15:06:10 2026-11-24 `KC7OU: WW8O HEARTBEAT SNR +09` (Fast); 23:01:15 2026-11-24 `K9BTR: K8DDV HEARTBEAT SNR -14`; 23:39:45 2026-11-25 `VE4SS: K8DDV HEARTBEAT SNR -06`. Three of them were other decoder misses in [S145] (13:24:30 twice, 15:06:10), one a window miss there (23:01:15), and 23:39:45 is one of the 10 other misses above.
- **All frames in the 184 periods the clips hold** (each period once): `149b046` 923, `3b929d4` 936, 13 gained, 0 lost; with the tail zeroed 921 → 934, 13 gained, 0 lost.
- **Found in passing:** 20:34:00 2026-11-26 `VY1YV: KF4LXS HEARTBEAT SNR -25` (a window miss) decodes with both builds only when the audio after the engine's decode point is zeroed, not from the full period. Not traced.
- **Open:** the same as [S145]. The 4 not found need the exact audio the live program got (`JS8_DUMP`); the feed fix [S138] is still not on the VPS; the engine's decode point is now the cause of both `3b929d4` misses.

### Feed corrections moved between periods (2026-11-23) [S138]

- **What changed** (`scorecard\live\server.py` `audio_pump`, not yet on the VPS): a feed correction under `FEED_NOW_S` = 0.3 s waits until the decoders' time line is 29.65 to 29.81 s into the 30 s cycle (`QUIET_FROM_S`, `QUIET_TO_S`), then is made whole at one point. Corrections of 0.3 s or more (lost audio, mostly right after a time reference reset) are made at once, as before. A drop once started is finished at the same point.
- **Why that moment.** Every live frame since 02:33:46 UTC 2026-11-23 (VPS `results/live.jsonl`, last row per frame: 7,869 frames, Normal 6,582, Fast 1,045, Turbo 166, Slow 76) placed on the time line from its period start plus start delay plus DT to the end of its 79 symbols plus DT (DT from the first of ours, the original, v3.0.3 that got it), and the frames over each 10 ms point of the 30 s cycle counted. The least covered stretch is 29.65 to 29.81 s: 54 frames (0.7%), 53 Normal and 1 Fast. The periods of all four speeds (6, 10, 15, 30 s) fit the 30 s cycle, so one moment serves all.
- **Sizes it covers** (the 788 corrections of [S137]): 260 of 100 to 299 ms now wait (62 silence, 198 dropped); 528 of 300 ms or more stay at once (509 silence of 1 s or more, 19 dropped of 300 ms to 3.3 s). Every correction inside the frames of the 13 clips of [S137] was 100 to 115 ms.
- **Offline test** (fake clock, made-up Kiwi arrivals, each sample carrying its block number; old = the VPS `server.py`, new = the changed one):

  | Case | Old: correction at (s into the 30 s cycle) | New |
  |---|---|---|
  | Network delay 0.30 s, from 40 s on 0.10 s (the clock moves back 0.2 s) | 100 ms dropped at 10.40, 100 ms at 10.60 | 200 ms dropped at 29.70 |
  | Network delay 0.10 s, from 40 s on 0.30 s (the clock moves on 60 s later) | 197 ms silence at 9.90 | 197 ms silence at 29.70 |
  | 2 s of audio lost, the next 4 s 1 s late (time reference reset) | 3,015 ms silence at 10.15, 1,000 ms dropped at 14.17 | the same silence; the drop at 14.37 |
  | No change | none | none |

  After each correction the stamps match the old ones (the same error ranges, to 1 ms).
- **Side effects.** While a correction waits (up to 30 s) the two JS8Core programs' time line is up to 0.3 s off the clock, and their DT with it. While audio waits to be dropped, frames sit up to 0.3 s later on their time line, so a late frame loses more of its tail to the engine's early decode [S137]. Frames on the air at 29.65 to 29.81 s still take the correction.
- **Open:** the live effect, measured only once the changed `server.py` runs on the VPS (uploading it restarts the live test).
- **On the VPS since 03:53:37 UTC 2026-11-27** (`~/js8live/server.py`, sha256 3d4432ef…, the same as the PC copy; the old one kept as `server.py.bak-quiet`, sha256 a6fa3e2c…; no count reset). The station came back at 03:53:45 (8 s without audio), audio rate 11,990.7 samples/s, first frames filed at 03:55:13. Before the change, the 96 corrections under 0.3 s logged from 16:00 UTC 2026-11-25 fell all over the 30 s cycle (by log time: 22, 12, 23, 16, 15 and 8 in each 5 s from 0 s). In the first 27 minutes after the change: one time reference reset at 04:14:13 with 6,267 ms of silence made at once, as before, then 100 ms of audio dropped, logged at 04:14:30.02, 0.02 s into the cycle by log time and 17 s after the reset (before the change such a drop came within a second of the reset). The log gives the time the audio arrived, not its place on the decoders' time line; the delay between the two was not measured. Its effect on missed frames needs more live hours.

### Live scoreboard before the count reset; counts reset for `3b929d4` with the feed fix (2026-11-27) [S159]

- **Scoreboard at 14:56:08 UTC 2026-11-27** (Rob's request), the page's figures (https://floople.ca/js8core-testing/) as the server's `api/state` gave them, saved on the VPS as `results/scoreboard-before-reset-20261127.json`. Counts from the reset at 22:16:11 UTC 2026-11-22. Five builds of ours ran in that time (`803477b`, `f1e6ca9`, `6012b1e`, `149b046`, `3b929d4`), on several stations. Frames from a period with an audio gap count for no decoder.

  | Speed | Original JS8Core | JS8Call-improved v3.0.3 (bug fixed) | js8core-plus | Gain vs original | Gain vs JS8Call-improved v3.0.3 (bug fixed) |
  |---|---:|---:|---:|---:|---:|
  | Slow | 277 | 242 | 336 | +21.3% | +38.8% |
  | Normal | 20,138 | 19,734 | 23,302 | +15.7% | +18.1% |
  | Fast | 2,696 | 2,551 | 3,091 | +14.7% | +21.2% |
  | Turbo | 202 | 197 | 219 | +8.4% | +11.2% |
  | All | 23,313 | 22,724 | 26,948 | +15.6% | +18.6% |

  - js8core-plus decoded, JS8Call-improved v3.0.3 (bug fixed) missed: 4,348 (16.1%). The other way: 124 (0.5%): Slow 0, Normal 111, Fast 12, Turbo 1.
  - js8core-plus decoded, original missed: 3,733 (13.8%). The other way: 98 (0.4%): Slow 0, Normal 97, Fast 1, Turbo 0.
  - Percentages of the frames either of the two decoded (27,072 and 27,046). 27,124 frames were decoded by at least one of the three.
- **The same counts split by the build ours ran**, from `results/live.jsonl` read seconds before (same rules; a frame goes to the build running at its first decode). "Frames" = frames at least one of the three decoded. The builds ran on different stations, at different hours, in different band conditions, so the rows do not rank the builds.

  | Ours | Hours | Frames | Ours got | Original got | v3.0.3 (bug fixed) got | Ours, not original | Original, not ours | Ours, not v3.0.3 | v3.0.3, not ours |
  |---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
  | `803477b` | 2.1 | 959 | 957 (99.8%) | 855 (89.2%) | 828 (86.3%) | 102 | 0 | 131 | 2 |
  | `f1e6ca9` | 18.9 | 5,588 | 5,547 (99.3%) | 4,892 (87.5%) | 4,731 (84.7%) | 674 | 19 | 849 | 33 |
  | `6012b1e` | 44.0 | 10,483 | 10,395 (99.2%) | 9,080 (86.6%) | 8,877 (84.7%) | 1,366 | 51 | 1,579 | 61 |
  | `149b046` | 31.4 | 7,685 | 7,646 (99.5%) | 6,475 (84.3%) | 6,339 (82.5%) | 1,197 | 26 | 1,331 | 24 |
  | `3b929d4` | 16.3 | 2,408 | 2,402 (99.8%) | 2,010 (83.5%) | 1,948 (80.9%) | 394 | 2 | 458 | 4 |
  | All | 112.7 | 27,123 | 26,947 (99.4%) | 23,312 (85.9%) | 22,723 (83.8%) | 3,733 | 98 | 4,348 | 124 |

- **Reset.** At 14:56:08 UTC a `reset` line went into `results/live.jsonl` ("Ours switched to 3b929d4 (local-noise retry, 22:38 UTC 2026-11-26) and the feed fix went in (03:53 UTC 2026-11-27); counts start at zero (Rob, 2026-11-27)") and the server was restarted. It came back at 14:56:15 with 0 frames counted, on the same station (W3HFU, Westminster MD, 7078.0 kHz). The earlier lines stay in the file. From here the page counts `3b929d4` with the feed fix [S138] only.
- **Replaced 24 minutes later** (Rob, 2026-11-27): at 15:20:25 UTC JS8Core main joined as a fourth decoder and the counts were reset again (next section).

### JS8Core main added to the live test as a fourth decoder; page in one column (2026-11-27) [S160]

- **Why.** Rob asked for the newest JS8Core beside its release. JS8Core's only release is v0.1.0 (`cba17f3`, 16 Nov 2026, the "original" column so far). Its main branch was at `c4c6f53` (26 Nov 2026), not a release, still calling itself 0.1.0. Since the release, main has gained:
  - pilot tracking
  - the HB/CQ callsign fix
  - the smaller dictionary
  - our #7, #8 and #9 with the team's follow-ups
  - seven decoding extras, on by default: deep sync, the noncoherent second pass, coherent likelihoods, adaptive interference cancellation, LDPC rescue with aided re-demodulation, adaptive whitening, quadratic phase. The extras share a 250 ms time limit per decode (`optional_decode_budget_ms`).
- **Built.** In the `js8live` machine: `/src/main_c4c6f53` (`git archive c4c6f53`), library `/tmp/b_main` (Release, its own defaults, 26 s), program `/opt/js8live_main_c4c6f53` from the same `scorecard\live\js8live.cpp` as the other two JS8Core columns (2 s). `js8live.cpp` built unchanged: main's `engine.hpp` only adds to the release's. A saved clip (`20261127-002545_Normal_1598Hz`) replayed at real speed gave the same decode from main and the release.
- **Server** (`scorecard\live\server.py`): decoder `main` (`bin/js8live_main`); counts, pairs, progress and passes run over all four. A clip is saved when ours misses a frame any of the other three got.
- **Page** (`scorecard\live\index.html`):
  - one column at every width: scoreboard, waterfall, transmit period, decodes, then the missed-frame chart, colours and decoder notes
  - scoreboard: four counts and three gains (vs release, vs main, vs JS8Call-improved v3.0.3*); at 640 px or less it splits into a "Frames decoded" table and a "js8core-plus gain" table
  - names: "JS8Core release (v0.1.0)", "JS8Core main (c4c6f53)", in amber
  - checked at 1920, 1366, 768 and 375 px, on a test copy in `js8live` and on the VPS. At 375 px the "3000 Hz" label under the waterfall still sticks out 4 px, as before.
- **On the VPS since 15:20:25 UTC 2026-11-27:**
  - backups `server.py.bak-4dec`, `index.html.bak-4dec`
  - a `reset` line in `results/live.jsonl`
  - decoders back at 15:20:32
  - first 6 frames got by all four
  - audio 11,988.9 samples/s
  - load 0.39
- **Next:** JS8Call v2.2.0 (Jordan Sherer's own Fortran decoder, 26 Jun 2020) as a fifth decoder.

### JS8Call v2.2.0 added to the live test as a fifth decoder; processor use meters (2026-11-27) [S161]

- **Scoreboard before the reset** (since 15:20:25 UTC, saved on the VPS as `results/scoreboard-before-reset-20261127-v220.json`, read 16:02 UTC):

  | Speed | JS8Core release | JS8Core main | JS8Call-improved v3.0.3* | js8core-plus | Any |
  |---|---|---|---|---|---|
  | Normal | 228 | 237 | 233 | 260 | 263 |
  | Fast | 20 | 21 | 20 | 23 | 23 |
  | All | 248 | 258 | 253 | 283 | 286 |

  Pairs (frames either decoder of the pair got): vs release 247 both, 36 ours only, 1 release only; vs main 256, 27, 2; vs v3.0.3* 250, 33, 3.
- **Processor use meters** (page section "Processor use", right of "Current transmit period"; below it at 900 px or less). `server.py` reads each decoder's processor time from `/proc/<pid>/stat` every 0.5 s (`cpu_watch`): share of one processor (100 = one fully busy; the four v3.0.3 programs added together, the same for v2.2.0) and the whole machine's share of its 4 processors from `/proc/stat`; `api/state` field `cpu` (`now`, `peak1`, `peak30`). The page bar shows the last half second, a tick holds the highest for 3 s, the numbers are now / highest in 30 s.
  - The VPS: AMD EPYC Milan (KVM), 4 virtual processors (2 cores × 2 threads), `cpu MHz` 2596, 3.7 GiB (3,926,108 kB), Ubuntu 24.04.5.
  - Each JS8Core program (release, main, ours) does nearly all its work in one thread (`/proc/<pid>/task`: ours 91 of 97 s in one thread), so one decoder uses one processor at a time. v3.0.3 and v2.2.0 are four programs each, one per speed.
  - A 30 s sample at 0.5 s steps (15:32:44-15:33:13 UTC) before the meters: highest ours 100%, main 78%, release 50%, v3.0.3 66% (four programs added). The JS8Core programs work through the whole period (early decodes), with the biggest burst at the period end.
- **v2.2.0 decoder.** Source: tag `v2.2.0` of https://github.com/JS8Call-improved/JS8Call-improved (`99018054`). Built in the `js8live` machine (Ubuntu 24.04, gfortran 13.3.0 installed there):
  - `build_v220.sh`: every file of its `wsjt_FSRCS`, `wsjt_CSRCS` and `wsjt_CXXSRCS` lists into `/tmp/b220/libv220.a`, with its Linux Release flags (`-O2 -fbounds-check -funroll-all-loops -fno-f2c -fno-second-underscore`) plus `-fallow-argument-mismatch` (gfortran 13 refuses the 2020 code's mixed argument types without it); no OpenMP (its decoder has none).
  - Live program `scorecard\live\js8live_v220.cpp` → `/opt/js8live_v220` (VPS `bin/js8live_v220`): same input and output as the v3.0.3 one (one finished period per block, JSON lines). It fills `dec_data` and calls `multimode_decoder` as the v2.2.0 desktop does (`mainwindow.cpp`): depth 3 (4 passes, subtraction, BP + OSD), two pass on, aggressive 0, nTrials 6, tolerance 20 Hz, FFTW patience 1 (`-w 1`). Band 200-2500 Hz like every other column (the desktop default is 0-5000 Hz). Audio up to the desktop's decode point only: 79 symbols + (0.5 s + start delay) = Normal 13.64 s, Fast 8.6 s, Turbo 4.55 s, Slow 26.28 s. The Fortran decode lines (fd 1) go through a pipe to a reader thread; the frame is message characters 1-12 and the type is character 22 (`char(48 + i3bit)`). v2.2.0 gives no quality figure (`q` null).
- **Checked against v2.2.0's own program.** Reference: its `js8` (lib/jt9.f90, wav mode) built from the same library, test copy with the desktop's `lft8apon=.false.` and `napwid=50` (wav mode uses `.true.` and 75), run as `js8 -8 -b <A|B|C|E> -d 3 -L 200 -H 2500` on a wav of the samples the desktop would have had. On all 203 saved live clips (`scorecard\live\vps_clips\`, Normal, Fast, Turbo): the same frames, frequencies, SNRs and DTs, 1,051 decodes each, 0 different (197 s). Slow: 8 windows of 30 s, 0 decodes from both. 20 periods in one process gave the same decodes as one process per period.
- **Server and page:** decoder `v220` beside `v303` (`PERIOD_BINS`: both fed the same finished periods by `v303_feeder`, read by `v303_reader`); scoreboard five counts and four gains; decode list a fifth block; "JS8Call v2.2.0" in purple; colours legend "all five" / "other four"; decoder note. Checked at 1920, 1366, 768 and 375 px on a test copy in `js8live`, then on the VPS.
- **On the VPS since 16:02:24 UTC 2026-11-27:** backups `server.py.bak-v220`, `index.html.bak-v220` (meters: `*.bak-cpu`); a `reset` line in `results/live.jsonl`; after 75 s all five decoded the same 4 Normal frames, v2.2.0 26 passes, highest in 30 s v2.2.0 50%, ours 54%, whole machine 33%, load 0.46. v2.2.0's SNRs read about 6 dB higher than the others' (its own SNR formula).

### Lead 3 tested: a second start time per frequency, and a pass on the leftover audio (2026-11-24) [S140]

- **What was tested.** Test copies of the current decoder (`6012b1e`); nothing in `src\` changed. Each change has its own switch; with both off the output equals `6012b1e`.
  - **Second start time** (`JS8_TWO=1`): `find_candidates` keeps one start time per frequency bin, the best-scoring one over ±`Mode::search_radius` steps. The test copy also keeps the bin's best local peak at least 1 symbol (4 steps) from it. Those are picked after the ordinary candidates, with the same sync minimum (1.5) and the same 300 limit, and are dropped where a picked candidate within `az` Hz already starts within 1 symbol.
  - **Leftover pass** (`JS8_LEFT=0.8`): a 4th outer pass after the 3 ordinary ones, on the audio left after subtraction, taking only candidates scoring from 0.8 × 1.5 = 1.2 up to under 1.5, no subtraction (like pass 3).
  - **Leftover-pass filter** (`JS8_LEFTLT=0`, added after the first results): inside the leftover pass the last try (inner passes 8 to 11, ordered statistics) is skipped.
- **Results, all 48 real-traffic sets, Normal mode** (268,800 messages; today `6012b1e`: 393,902 right frames, 138,380 whole messages, 12 wrong frames):

  | Version | Whole messages | Gain | Right frames gained | Right frames lost | Wrong frames |
  |---|---:|---:|---:|---:|---:|
  | Second start time | 139,498 | +1,118 (+0.81%) | +1,780 | 13 | 13 |
  | Leftover pass | 139,450 | +1,070 (+0.77%) | +3,353 | 0 | 36 |
  | Leftover pass with filter | 139,256 | +876 (+0.63%) | +2,561 | 0 | 12 |
  | Both | 140,869 | +2,489 (+1.80%) | +5,938 | 13 | 41 |
  | **Both, leftover pass with filter** | **140,624** | **+2,244 (+1.62%)** | **+4,951** | **13** | **13** |

  "Both, with filter" by speed, whole messages: Normal +204 (+0.52%), Fast +883 (+2.63%), Turbo +1,034 (+4.33%), Slow +123 (+0.30%); all speeds 51.5% → 52.3% of 268,800. The one new wrong frame comes from the second start time: `rt_flat_dc\S-15_354.wav` (Turbo, -15 dB).
- **Why the second start time gains: the best start time is wrong on fading frames.** The four Fast fading sets (`rf_fade`, `_c`, `_d`, `_dc`) gained 467 frames. A test copy printed every candidate's start time; all 467 decoded from a second start time, and none has another frame within 25 Hz in its file:

  | | Best start time (today's candidate) | Second start time |
  |---|---|---|
  | Off from the true start time, median | 2.58 s | 0.007 s |
  | Smallest / largest | 0.29 s / under 5 s | 0 / 0.029 s |
  | Scores (best / second, median) | 2.66 | 2.21 |

  The wrong start time scored only 1.14 times the right one (median). 224 wrong start times were later than the true one, 243 earlier. The gains are strong frames: -6 dB 38 of the 40 frames today misses, -9 dB 57 of 62, -12 dB 128 of 230, -15 dB 196 of 1,972. At Fast speed fading gained +467 frames, fade-free +91, crowded +58. **Not checked:** what in the fade puts the wrong start time on top.
- **Where the leftover pass's wrong frames come from.** Every leftover-pass decode on the 2,517 files it changed was logged (outer and inner pass, sync tones, bit errors, SNR). All 24 new wrong frames come from the last try, at -30 to -60 dB, with 25 to 46 of 60 bits wrong; the 3 checked by frequency (570, 1,065 and 2,448 Hz) sit where nothing was sent. Rules compared on the leftover pass's 3,353 new right and 24 wrong frames:

  | Rule | Right removed | Wrong removed |
  |---|---:|---:|
  | **No last try in the leftover pass** | 792 | **24** |
  | Last try only with 12 or more of 21 sync tones | 180 | 22 |
  | WSJT-X's rule (10 or fewer sync tones and SNR below -25 dB) [S25] | 329 | 13 |
  | SNR below -30 dB | 1,559 | 23 |
  | More than 20 bits wrong | 2,107 | 24 |

  The filter has no tuned number. JS8Call-improved v3.0.3 has no last try at all [S132]. Its effect was worked out from the logs (the leftover pass does not subtract, so dropping a decode changes nothing else), then built as `JS8_LEFTLT=0`: the build matched the worked-out result on 400 of 400 files checked.
- **Noise-only and older crowded sets** (`noise4`, `bnoise`, `cnoise`, `enoise`; `crowd60`, `bcrowd2`, `bcrowd3`, `ccrowd2`, `ccrowd3`, `ecrowd3`; their speed each; none used to choose these settings). Chances = results reaching the CRC check that fail it; each such result has about a 1 in 4,096 chance of becoming a wrong frame:

  | Version | Right frames (crowded sets) | Wrong frames | Chances |
  |---|---:|---:|---:|
  | Today | 52,391 | 1 | 6,438 |
  | Second start time | 53,047 (+1.3%) | 1 | 6,582 (+2.2%) |
  | Both | 55,145 (+5.3%) | 1 | 8,555 (+32.9%) |
  | **Both, with filter** | **54,744 (+4.5%)** | **1** | **6,584 (+2.3%)** |

  The one wrong frame is the same in every version (`crowd60\S-20_8.wav`). No noise-only file decoded anything in any version. On the noise-only sets the leftover pass's last try made 615 of its 616 chances.
- **Decode time**, one decode at a time, the three versions alternating file by file, no other test load on the PC:

  | Set (files) | Today, s per file | Second start time | Both, with filter |
  |---|---:|---:|---:|
  | `rn_flat` (20) | 0.120 | +10% | +68% |
  | `rn_crowd` (20) | 0.481 | +3% | +19% |
  | `rf_fade` (20) | 0.080 | +4% | +57% |
  | `rt_crowd` (20) | 0.079 | +3% | +37% |
  | `rs_flat` (8) | 0.187 | +7% | +84% |
  | `noise4` (20) | 0.055 | +2% | +129% |
  | `bcrowd3` (20) | 0.350 | +0% | +13% |

  The leftover pass costs most of the time: a 4th candidate search, plus decode attempts on weak candidates. The largest time is still under half a second per file.
- **Found on the way, not checked:** the same wrong leftover-pass frame came out of `S-12_316.wav` in 6 Normal-speed sets and out of `S-12_211.wav` in 8 Slow-speed sets (fading, fade-free and crowded versions alike). The versions of a set may share their background noise, in which case those sets are less independent than counted.
- **Not tested:** fresh sets with new seeds; live audio. Deep mode: see the next bullet.
- **Built 2026-11-24** (Rob's decision: both, with the filter) in `src\decoder\legacy_decoder.cpp` (`kSecondStartMinSteps`, `kLeftoverSyncShare`), committed as `6bc3bb0`. 19 of 19 project tests pass. All 48 real-traffic sets, Normal mode: 398,854 right frames, 140,624 whole messages, 13 wrong frames, the same as the test copy on 47 sets; on `rf_crowd` the build has 1 right frame more (`S-18_18.wav`: a frame sent 3 times in the file, decoded in the leftover pass once by belief propagation and once by the last try; the worked-out "with filter" figures dropped it, the build keeps it).
- **Deep mode, built, 2026-11-24:** the build against today's decoder (`6012b1e`), both in Deep mode, on all 48 real-traffic sets (counted with `scorecard\.deep_count.py deepbase deepbuilt`; results `scorecard\real_out\<set>.deepbase.tsv` and `.deepbuilt.tsv`):

  | Speed | Right frames, today | Built (gain) | Whole messages, today | Built (gain) | Wrong, today → built |
  |---|---:|---:|---:|---:|---:|
  | Normal | 111,866 | 112,445 (+579, +0.52%) | 40,104 | 40,346 (+242, +0.60%) | 7 → 7 |
  | Fast | 96,280 | 98,249 (+1,969, +2.05%) | 33,776 | 34,745 (+969, +2.87%) | 4 → 4 |
  | Turbo | 71,679 | 74,226 (+2,547, +3.55%) | 24,033 | 25,157 (+1,124, +4.68%) | 0 → 1 |
  | Slow | 119,953 | 120,312 (+359, +0.30%) | 42,487 | 42,639 (+152, +0.36%) | 11 → 13 |
  | **All** | **399,778** | **405,232 (+5,454, +1.36%)** | **140,400** | **142,887 (+2,487, +1.77%)** | **22 → 25** |

  3 new wrong frames, 0 gone: `rs_flat_d\S-15_223.wav`, `rs_flat_dc\S-12_387.wav`, `rt_flat_dc\S-15_354.wav` (the last is also the new wrong frame in Normal mode). Which pass made them: not checked. 22 right frames lost. Time for the 48 sets: 2,094 s → 4,285 s (+105%; Normal speed +129%, Fast +63%, Turbo +47%, Slow +115%), 20 decoders running at once in the test machine (`scorecard\.real_dec.py`); the time per period on air was not checked.

### Lead 8 counted: frames overlapped by a frame of another speed (2026-11-24) [S141]

The question: a noise level per stretch of the frame [S120] can only help where part of a frame has more noise than the rest. On a JS8 band that is mostly a frame of another speed sitting on part of ours. How many of the frames ours misses have one?

**The lab sets cannot answer it.** Each of the 48 real-traffic sets is one speed (`scorecard\real_gen.cpp`, `speed=`), and every frame in a file starts within 0.8 s of the others. No frame there is overlapped by a frame of another speed.

**Live log, counted.** VPS `results/live.jsonl`, 2026-11-21 16:10 to 2026-11-25 00:14 UTC, 20,723 frames, the server's own rule (last line per frame, audio-gap periods left out, a miss counts only when both decoders checked that period). A frame runs 79 symbols from period start + start delay + DT, and covers its 8 tones from the reported frequency up (tone 0 is the reported frequency, `real_gen.cpp` line 313). Overlap = any shared time and any shared tone with a frame of another speed from the same receiver.

| Frames | Count | Overlapped by another speed | Interferer as strong or stronger | Interferer covers part of the frame only |
|---|---:|---:|---:|---:|
| Ours decoded | 19,015 | 581 (3.06%) | 320 | 484 |
| Ours missed, the original decoded | 72 | 4 (5.56%) | 3 | 4 |
| Ours missed, only v3.0.3 decoded | 70 | 5 (7.14%) | 4 | 4 |

By speed, ours decoded: Normal 309 of 16,392 overlapped (1.89%), Fast 252 of 2,180 (11.56%), Slow 18 of 229 (7.86%), Turbo 2 of 214 (0.93%). The 9 overlapped misses: 6 Normal speed, 3 Fast.

- **Most it could gain on what is seen live: 9 frames in 3.3 days**, out of 19,157 counted (0.05%). Ours already decodes 581 frames that have such an overlap.
- Since the last reset alone (2026-11-22 22:16 UTC): 69 missed against the original, 4 overlapped; 57 missed against v3.0.3, 5 overlapped.
- Not seen: frames no decoder got. Those cannot be counted from the live log.
- The source's own result: with few interferers the single noise level per block is better [S120]. The live band shows 3% of frames overlapped at all.
- **Closed:** no test copy. Not worth the build for at most 9 frames.

### Lead 6 counted: does a wrong frame read as likely text? (2026-11-24) [S142]

The count treats a wrong frame like 72 random bits with random type bits, and checks the 38 known wrong frames as well. Each frame was turned into text the way the live test shows it (`scorecard\live\js8live.cpp` `frame_text`: fast data, data, heartbeat, compound, directed unpackers, in JS8Call-improved's order), with its 3 type bits. Three checks, each counted:

- **F, readable:** some unpacker reads the frame. When none does, the frame is shown as its 12 raw characters (`HhOpo-K2SxLO`).
- **C, callsigns:** in heartbeat, compound and directed frames, each station field is a callsign (1 or 2 prefix characters, a digit, 1 to 4 letters, at most one `/` part of up to 4 characters) or a group name (`@GHOSTNET`); `CALL>` is the relay mark.
- **T, text score:** chat frames (data, fast data) scored by a 3-letter model built from half of the 2,652 distinct real chat texts; the limit keeps 99% of the other half.

| Frames | Count | Fail F | Fail C (after F) | Fail T (after F, C) | Pass all |
|---|---:|---:|---:|---:|---:|
| Real, live, 2+ decoders with v3.0.3 among them | 16,977 | 0 | 44 (0.26%) | 44 (0.26%) | 16,889 (99.48%) |
| Real, live, original and ours only | 1,523 | 0 | 6 (0.39%) | 11 (0.72%) | 1,506 (98.88%) |
| Right frames, test sets `rn_crowd`, `rf_crowd`, `rt_crowd` | 23,004 | 0 | not counted | not counted | |
| Random frames | 200,000 | 67,055 (33.53%) | 37,244 (18.62%) | 1,417 (0.71%) | 94,284 (47.14%) |
| Wrong frames of the built decoder (`6bc3bb0`), 48 sets, Normal mode | 13 | 4 | 2 | 0 | 7 |
| The same, Deep mode | 25 | 13 | 3 | 0 | 9 |

- **The text score does not work.** Random chat frames fail it as often as real ones (data 1.7% against 1.7%, fast data 1.7% against 0.5%). JS8's Huffman code gives short codes to common letters and the fast-data dictionary gives whole words, so random bits come out as letter-frequency text and real words (`A N T FUNDS T MINERALSO +`, `HULSNESM Y T NR`). The real texts it fails are short: `0`, `3`, `?`, `:-)`.
- **The readable check works on these counts.** 0 of 18,500 live frames and 0 of 23,004 right test-set frames fail it; 17 of the 38 wrong frames do. Random frames by type bits: fast-data type 53.6% unreadable, other types 13.5% (the 13% of section 4 [S30] was counted without type bits, so the fast-data unpacker was never tried).
- **The callsign check costs real frames.** The 44 real frames it fails were decoded by all three decoders or by v3.0.3 with one other; v3.0.3 has no last try, so they were on air. Most are compound heartbeat replies with odd station fields (`LE6/XCWT4 HEARTBEAT SNR -11`, `43MW474: @HB HEARTBEAT QF55`, `IC7300MK2`); why they unpack that way was not checked. Random heartbeat and compound frames fail it 90.3%, directed 28.6%.
- **Live wrong frames are too few to see:** 0 of 2,097 ours-only live frames are unreadable; at the lab rate (13 wrong in 398,867 frames) 20,723 live frames hold under 1 wrong frame.
- **Not measured:** whether later passes find the right frame once a wrong one is refused (measured after, see "Tested 2026-11-25" below: once in 38); how many of the 44 real frames failing C came from the last try (the live log does not say which pass decoded a frame).
- **Result:** the text check this lead named is closed. The readable check is a new lead: refuse a frame no unpacker reads, at every pass, 13 → 9 wrong frames in Normal mode and 25 → 12 in Deep on the 48 sets, 0 real frames lost in these counts. Not built.

**Tested 2026-11-25 [S143].** A test copy of `6bc3bb0` with the readable check at both CRC accept points of `attempt_decode` (passes 1 to 11, and callsign hints) was run on the 48 sets, Normal and Deep, against `6bc3bb0`'s own runs:

| Mode, speed | `6bc3bb0` right frames / messages / wrong | Readable check right frames (gain) / messages (gain) / wrong |
|---|---:|---:|
| Normal mode, all 48 sets | 398,854 / 140,624 / 13 | 398,854 (+0) / 140,624 (+0) / 9 |
| Normal mode, Normal speed | 110,607 / 39,773 / 3 | 110,607 (+0) / 39,773 (+0) / 2 |
| Normal mode, Fast | 97,506 / 34,439 / 1 | 97,506 (+0) / 34,439 (+0) / 1 |
| Normal mode, Turbo | 73,571 / 24,931 / 2 | 73,571 (+0) / 24,931 (+0) / 1 |
| Normal mode, Slow | 117,170 / 41,481 / 7 | 117,170 (+0) / 41,481 (+0) / 5 |
| Deep mode, all 48 sets | 405,232 / 142,887 / 25 | 405,233 (+1) / 142,888 (+1) / 12 |
| Deep mode, Normal speed | 112,445 / 40,346 / 7 | 112,445 (+0) / 40,346 (+0) / 4 |
| Deep mode, Fast | 98,249 / 34,745 / 4 | 98,250 (+1) / 34,746 (+1) / 2 |
| Deep mode, Turbo | 74,226 / 25,157 / 1 | 74,226 (+0) / 25,157 (+0) / 1 |
| Deep mode, Slow | 120,312 / 42,639 / 13 | 120,312 (+0) / 42,639 (+0) / 5 |

- Right frames lost: 0 in both modes. New wrong frames: 0 in both modes. Wrong frames as the count predicted: 13 → 9 and 25 → 12.
- The one gained frame: `rf_crowd_c\S-15_29.wav`, Deep. `6bc3bb0` decoded the wrong frame `HhOpo-K2SxLO` there; with it refused, the decoder went on and decoded the sent frame `HhOnh-K7S+Lu`. That is the only case in 38 wrong frames where a later pass found the right frame.
- Time not compared: the `ft8score` container was running on the PC during these runs, and the Deep run needed a 60 s per-file limit in `scorecard\.real_dec.py` (`FILE_S`) where 20 s had been enough.

**Built 2026-11-25 [S144].** `src\decoder\legacy_decoder.cpp`: `frame_readable` beside `kLastTryNearSeconds`, called after `decoder::crc_ok` in the passes and in the callsign-hint check; always on, no setting. 19 of 19 project tests pass. The built decoder gives the test copy's frames exactly on every file where the check changed a result (Normal 4 of 4 files, Deep 13 of 13, `rf_crowd_c\S-15_29.wav` among them) and on the whole sets `rn_crowd` and `rt_crowd` in both modes (8,918, 5,847, 9,048 and 5,910 lines). The other 46 sets were not run again with the built decoder.

### Read and not useful [S119]


- JP1LRT's article on WSJT-X 3.1 improved: settings and timing only; its "Reduce False Decodes" switch is named, not described.

### Leads, in the order I would test them

Times are my estimates from earlier runs of similar size, not measured.

1. **Subtraction window length per speed, and the frame-end correction.** Largest measured effect in the sources (9 of 100 messages from the window alone, on FT8); ours differs from WSJT-X on both points and has never been measured. Test copy with the length settable: 4 lengths × crowded and ordinary sets × 4 speeds, both modes. About 45 minutes. Costs no decode time. **Tested 2026-11-22 (see "Lead 1 tested" above): 3 symbols at Normal, Fast and Slow; on fresh crowded sets +19.3% / +7.8% / +4.2% (Normal mode); frame-end correction no effect; Turbo unchanged.**
2. **Count how often the 300-candidate limit is reached** on the crowded sets and the real-traffic sets. About 10 minutes. If never: closed. **Counted 2026-11-23: never reached; largest 290 (Slow speed, 60 stations at -6 dB), live audio 205; Fast and Turbo cannot reach it. Closed (see "Lead 2 counted" above).**
3. **A second start time per frequency, and a pass on the leftover audio at a lower sync threshold.** About 1 hour for both as test copies. The leftover pass adds last-try attempts, so wrong-message chances are counted as in section 4. **Tested 2026-11-24 (see "Lead 3 tested" above): both together, with no last try inside the leftover pass, +1.62% whole messages on the 48 real-traffic sets, wrong frames 12 → 13; Deep mode +1.77%, wrong 22 → 25; built, committed `6bc3bb0`.**
4. ~~**Per-bit starting belief from real traffic.** First a count over the live results file (about 15 minutes), then a test copy if the bits are far from 0.5 (about 1 hour). Downside to measure: it pulls weak decodes toward common frames. Published gain when every message bit is 90% predictable: 0.5 to 2.1 dB; a wrong likelihood costs about 0.1 dB [S124].~~ **Counted 2026-11-22: 3.3 predictable bits of 72 per Normal-speed frame (1.8 to 3.7 held out), no bit beyond 84/16; not worth a test (see "Lead 4 counted" above).**
5. **Next frame of a message at the same frequency and start time, no sync check** (section 13, suggestion 2, part 3, now with a measured FT4 result behind it). Needs engine work like the heartbeat-reply steps.
6. **Text check on doubtful last-try results.** First measure: how many random frames decode to likely text, against real frames. About 30 minutes for the count. **Counted 2026-11-24 (see "Lead 6 counted" above): random chat frames score like real ones, closed. Found instead: refusing frames no unpacker reads removes 17 of 38 wrong frames, 0 real lost. Tested 2026-11-25 in a test copy: same result, 0 right frames lost, Deep +1 right frame. Built into `src` 2026-11-25, not committed.**
7. Drift search for Slow speed (WSPR's method or LogLab's): larger build; after 1 to 4.
8. **A noise level per stretch of the frame** (added after reading [S120]): readings scaled by a noise level measured over a few symbols, not once per frame. First a count: on the real-traffic sets, how many missed frames overlap a frame of another speed for part of their length. About 20 minutes for the count. The 4 dB in the source is for a channel with many short interferers; with steady noise the source's own result is a small loss. **Counted 2026-11-24 on the live log (see "Lead 8 counted" above): 9 of 142 frames ours missed are overlapped by a frame of another speed, in 3.3 days; the lab sets hold no such frames. Closed.** **Reopened 2026-11-26: tested on frames no decoder gets, section 17.**

## 15. Lab results against the live test (2026-11-23) [S135]

Rob's question: why do the live numbers not match the lab results for v3.0.3, the original and ours? Counted from the live results file with the server's own rule, so the totals equal the page's.

**Answer.** The gain sits in weak signals near each speed's limit. The lab spreads its frames evenly over 4 speeds and 8 levels, so half of them sit at or past each speed's limit. The live band is 85% Normal speed and 62% strong signals, where all three decoders get nearly everything. At Normal speed alone, lab and live are close: +12.3% against the original in the lab, +13.4% live.

**Count window.** From the counts reset at 22:16:11 UTC 2026-11-22 to about 23:50 UTC 2026-11-23. 7 receivers, all at 7.078 MHz; 81% of the frames from W3HFU Westminster MD (7,098 of 8,763 in a count a few minutes later). Ours ran `f1e6ca9` until 19:15:45 UTC 2026-11-23, then `6012b1e`, so the window mixes both builds. Original JS8Core `cba17f3`, and v3.0.3 with the JS8Call-improved overlap fix (691bdb4), throughout. A live frame is one that at least one decoder decoded; frames in a period with an audio gap are left out.

**By speed**

| Speed | Live frames (share) | Lab, ours vs original | Live, ours vs original | Lab, ours vs v3.0.3 | Live, ours vs v3.0.3 (fixed) |
|---|---:|---:|---:|---:|---:|
| Normal | 7,390 (84.7%) | +12.3% | +13.4% | +10.9% | +15.8% |
| Fast | 1,080 (12.4%) | +26.4% | +9.7% | +25.0% | +19.1% |
| Turbo | 169 (1.9%) | +50.9% | +6.3% | +32.9% | +9.1% |
| Slow | 88 (1.0%) | +17.6% | +20.5% | +17.5% | +44.3% |
| **All** | **8,727** | **+23.0%** | **+12.9%** | **+19.8%** | **+16.3%** |

- Frames decoded live, original / v3.0.3 (fixed) / ours: Normal 6,468 / 6,337 / 7,336; Fast 978 / 901 / 1,073; Turbo 158 / 154 / 168; Slow 73 / 61 / 88; all 7,677 / 7,453 / 8,665.
- Lab per-speed gains are my estimates: the per-level shares of `docs\decoder-vs-original.html` ("Real-traffic test: by signal level", `6012b1e`) added up per speed, every level counting the same (each level holds the same number of frames). Check: the same sums over all four speeds give +22.9% and +19.7%, against the published +23.0% and +19.8%. The lab "All" row is the published frame gain.
- The lab sends the same 700 messages at every speed, 25% each. Live, Turbo and Fast, where the lab gains are largest, are 14.3% of frames.

**By signal level, all speeds.** Level is the SNR js8core-plus reported; for a frame it missed, the original's, else v3.0.3's.

| Level | Frames | Original JS8Core | v3.0.3 (fixed) | Ours | Ours vs original | Ours vs v3.0.3 (fixed) |
|---|---:|---:|---:|---:|---:|---:|
| -15 dB or stronger | 5,384 | 5,149 | 5,037 | 5,364 | +4.2% | +6.5% |
| -16 to -18 | 982 | 886 | 855 | 968 | +9.3% | +13.2% |
| -19 to -21 | 973 | 835 | 799 | 962 | +15.2% | +20.4% |
| -22 to -24 | 829 | 599 | 564 | 819 | +36.7% | +45.2% |
| -25 to -27 | 475 | 180 | 175 | 469 | +160.6% | +168.0% |
| -28 and weaker | 84 | 28 | 23 | 83 | +196.4% | +260.9% |
| **All** | **8,727** | **7,677** | **7,453** | **8,665** | **+12.9%** | **+16.3%** |

- Strong frames (-15 dB or stronger) by speed: Normal 4,575 of 7,390 (61.9%), Fast 656 of 1,080 (60.7%), Turbo 117 of 169 (69.2%).
- The live levels cannot be lined up with the lab's levels dB for dB. Live Turbo frames reported at -19 to -21 dB: 21, all decoded by the original (v3.0.3 18, ours 21); in the lab nobody decodes Turbo at -18 dB (0.0% / 0.0% / 0.2%). Live Normal at -25 to -27 dB: ours 386 of 392; lab Normal at -24 dB: 0.0% for all three. Why the reported SNR on live audio sits several dB below the lab's set level: not checked.

**Not explained yet**

- **The original beats v3.0.3 live** (7,677 against 7,453, at every speed) but loses to it in the lab (320,213 against 328,902 frames). Known setup differences: live, both JS8Core programs run with callsign hints on (`server.py` `DECODER_ENV`), the lab runs all three with hints off; live v3.0.3 carries the overlap fix and decodes each period after it ends. Two parts found, cause of the second not found: "Why v3.0.3 (fixed) decodes less than the original live" below [S139].
- **Live Fast and Turbo gains are far below the lab's** (Fast +9.7% against +26.4%, Turbo +6.3% against +50.9%, both against the original). Turbo has 169 live frames, so its figure can still move. Cause: not checked.
- The lab audio was made with our fork's own message builder (open item, section 12); its effect on these comparisons is not known.

### Why v3.0.3 (fixed) decodes less than the original live (2026-11-24) [S139]

Rob's question: why is v3.0.3 so bad live? Counted from the live results file at about 00:00 UTC 2026-11-24 with the server's own rule, a few minutes after the tables above, so the strong-frame count is 5,417 here against 5,384 above. v3.0.3 decodes 2.9% fewer frames than the original live (7,453 against 7,677). Two parts found.

**Part 1: crowded frames hurt both older decoders.** All levels, by what else was at the same speed in the same period:

| Frames | Count | Original JS8Core | v3.0.3 (fixed) | Ours |
|---|---:|---:|---:|---:|
| Stronger frame under 20 Hz away | 454 | 42.3% (192) | 36.8% (167) | 96.0% (436) |
| Stronger frame 20 to 50 Hz away | 391 | 71.4% (279) | 65.0% (254) | 95.7% (374) |
| Weaker or equal frame within 50 Hz | 909 | 88.4% (804) | 88.8% (807) | 100.0% (909) |
| No other frame within 50 Hz | 7,045 | 91.8% (6,465) | 89.2% (6,286) | 99.6% (7,018) |

**Why ours decodes crowded frames better: partly known.**

- The 3-symbol subtraction window (`f1e6ca9`) is one part. Live, ours decoded 196 near frames (another frame within 20 Hz in the same period) that the original and v3.0.3 missed with `f1e6ca9` (18.9 h) and 128 with `6012b1e` (6.1 h), against 16 with the 1,400-sample window (`803477b`, 2.1 h). The hours differ, so the counts are not a clean comparison. The same window costs 25 missed frames [S137].
- Not measured: what the other changes between the original and `6012b1e` add on crowded frames (24 decoder commits, among them the time-fit fix `4f21eb5`, the last tries and the spread reading).
- To find it: (1) count the frames with a stronger frame under 20 Hz in the lab results already saved (`scorecard\real_out_f1e6ca9\`, each set's `truth.tsv`), about 15 minutes, no new decoding; (2) run the 16 crowded real-traffic sets through about 6 builds, one after each main change, about 1 to 1.5 hours.

**Part 2: v3.0.3's own weakness, strong Fast frames on a frequency used the period before.** Strong frames (-15 dB or stronger) with no other frame within 50 Hz, by what was on the same frequency the period before:

| Speed, period before | Frames | Original JS8Core | v3.0.3 (fixed) | Ours | v3.0.3 missed |
|---|---:|---:|---:|---:|---:|
| Fast, nothing there | 428 | 95.3% | 94.6% | 99.5% | 23 |
| Fast, a frame there | 226 | 100.0% | 74.8% | 100.0% | 57 |
| Fast, a frame there that v3.0.3 decoded | 170 | 100.0% | 88.2% | 100.0% | 20 |
| Fast, a frame there that v3.0.3 also missed | 56 | 100.0% | 33.9% | 100.0% | 37 |
| Normal, nothing there | 2,207 | 98.7% | 98.3% | 99.8% | 37 |
| Normal, a frame there | 1,260 | 99.7% | 98.0% | 100.0% | 25 |
| Normal, a frame there that v3.0.3 also missed | 34 | 100.0% | 58.8% | 100.0% | 14 |

- Example: 04:07:40 to 04:10:00 UTC 2026-11-23, one chat at 1,974.5 Hz, 15 Fast frames at -3 to -10 dB. v3.0.3 missed two runs of 6 in a row; the original and ours decoded all 15.
- Turbo (109 frames after a frame on the same frequency, v3.0.3 95.4%) and Slow (16 frames, 81.2%) are too few to read.

**Ruled out**

- Timing: the median DT difference between v3.0.3 and ours stayed at 0.10 s or less in every 10-minute block of the night.
- The audio buffer: the live v3.0.3 program clears it every period, the same as the lab.
- The soft combiner (`JS8_Mode/soft_combiner.h`: an undecoded attempt is kept and added to the next match at the same frequency, 100 ms DT bin and LLR signature, for 2 transmit periods). Lab Fast audio `rf_flat` run through v3.0.3 in true period order, combiner on and off (`JS8_SOFT_COMBINING=0`), of 1,901 frames:

| Level | Combiner on | Combiner off | Wrong |
|---|---:|---:|---:|
| -15 dB | 1,732 (91.1%) | 1,700 (89.4%) | 0 |
| -12 dB | 1,897 (99.8%) | 1,897 (99.8%) | 0 |
| -6 dB | 1,901 (100.0%) | 1,901 (100.0%) | 0 |

The combiner helps at -15 dB and makes no difference at -12 and -6 dB, so it does not explain strong frames missed.

**Not known: the cause of part 2.** Since 00:17 UTC 2026-11-24 the live server also saves a clip when the original decodes a frame, v3.0.3 misses it and ours decodes it, starting 30 s before the frame's period (`v303miss_` files in `results/clips`); 23 saved from 00:19 to 01:46 UTC. Next step: replay them through v3.0.3.

## 16. Upstream pull requests: their automatic checks (2026-11-25) [S147]

JS8Core's developers asked for the improvements as pull requests from this fork. Every pull request to `JS8Call-improved/JS8Core` runs two checks on 9 recordings (`A_1_4.wav`, `A_2_1.wav`, `A_2_3.wav`, `A_2_5.wav`, `A_2_6.wav`, `A_2_9.wav`, `A_3_3.wav`, `E_1_1.wav`, `E_2_1.wav`, from punk-kaos/JS8Call-improved `media/tests` at `f1021126`; the same files are in `scorecard\wav0\`):

- `.github/workflows/ci.yml` runs `js8core-wav-decode-test` on them; `tools/wav_decode_test.cpp` (`kReference`) fails when a file's decode count differs from the desktop count (A_1_4 4, A_2_1 0, A_2_3 3, A_2_5 4, A_2_6 4, A_2_9 8, A_3_3 3, E_1_1 1, E_2_1 1).
- `.github/workflows/desktop-interoperability.yml` compares every decoded frame with the desktop JS8Call-improved decoder at `0130e04` (`tools/reference/compare_wav_results.py`, 3 Hz, 0.15 s, 6 dB); a frame the desktop missed counts as "EXTRA JS8CORE", a failure.

So any decoder that decodes more than desktop `0130e04` on these files fails both checks. Run here with their code (`feaec6f`) and ours (`149b046`); the desktop side is `scorecard\bin\dec-desk`, built from the same `0130e04`:

| Decoder | Count check | Desktop comparison |
|---|---|---|
| Theirs `feaec6f` (tracking off, and `--tracking both`) | pass, all 9 files | pass: 28 of 28 frames match, 0 extra |
| Ours `149b046` | fail on 4 files: A_1_4 5 (4 expected), A_2_1 1 (0), A_2_5 5 (4), A_2_9 10 (8) | fail: 28 of 28 desktop frames match, 5 extra |

The 5 extra frames, and which other decoder also gets them:

| File | Frame | Hz, time offset, SNR | v3.0.3 (released) | Original `cba17f3` |
|---|---|---|---|---|
| A_1_4 | `SJWkJnSNwzqH` | 805.75 Hz, 0.210 s, -10 dB | yes | no |
| A_2_5 | `SJWkJnSNwzqH` (A_2_5 holds the same decodes as A_1_4) | 805.75 Hz, 0.210 s, -10 dB | yes | no |
| A_2_1 | `vTA7BWh1Y7++` | 556.75 Hz, 0.145 s, -19 dB | no | no |
| A_2_9 | `QB+p3UuGBfqK` | 591.75 Hz, 0.300 s, -17 dB | no | no |
| A_2_9 | `Vovy1UuGBfqQ` | 803.12 Hz, 0.540 s, -5 dB | no | no |

- `SJWkJnSNwzqH` is decoded by the released v3.0.3 too, so the check's own reference (`0130e04`, development code) misses a frame the release gets.
- Whether the other 3 are real frames is not known: these recordings have no list of what was sent. The two A_2_9 frames contain `uGBfq` at the same place as all 8 frames the desktop decodes in that file.
- Not run: the timing fixes alone on their code (that branch is not built yet).

### First pull request built: the timing fixes on their code (2026-11-25) [S148]

Local branch `timing-fixes` (folder `scorecard\pr1-timing`, a git worktree; not pushed): `feaec6f` plus commit `80bd1a0` (the start-time fix and second time fit of `4f21eb5` and the whole-frame read of `4e9ecd2`, fitted by hand into their `attempt_decode`; 45 lines added, 6 changed in `src\decoder\legacy_decoder.cpp`) and `7a31bbd` (`docs\timing-fixes-validation.md`). Pull request text: `scorecard\pr1-pr-text.md`.

- **Their checks:** CTest 35 of 35, Debug and Release; tracking checks no changed results. Count check and desktop comparison fail on 1 extra frame, `QB+p3UuGBfqK` in `A_2_9.wav` (also one of the 5 extras of `149b046`).
- **48 real-traffic sets, tracking disabled:** right frames 320,213 → 355,372 (+11.0%), whole messages 108,744 → 124,208 (+14.2%) of 268,800, wrong frames 0 → 0. Normal +3.0%, Fast +15.0%, Turbo +35.7%, Slow +4.1%. 36,983 frames gained, 1,824 lost (Slow 988). `feaec6f` with tracking disabled decodes exactly the original's 320,213.
- **Tracking on (`--tracking both`), 12 `_dc` sets:** +12.4% right frames, +15.9% whole messages, 0 wrong; tracking itself adds +2.5% to `feaec6f`, +0.6% to the branch.
- **Processor time per file:** +4% to +22% (crowded Fast largest, 0.212 → 0.259 s); instruction counts +3% to +18%.
- **Their test program decodes only modes A and E;** Fast and Turbo were measured with a copy given modes B and C (`scorecard\.pr1_patch_bc.py`, not in the branch; the other scripts are `scorecard\.pr1_*`). With `--tracking both` it decodes each file twice.
- **Run times:** 48 sets 21 min (`feaec6f`) and 35 min (branch), 20 decodes at once; with tracking on, one Slow crowded file took over 20 s with 20 at once against 3.5 s alone.

### Second pull request built: the last try on their code (2026-11-25) [S149]

Local branch `last-try` (folder `scorecard\pr2-lasttry`, a git worktree; not pushed), based on `feaec6f` itself, not on `timing-fixes`, so it carries only its own change. Commit `9397c52`: `ordered_statistics_decode` and `refine_reliabilities` (without the tone-score demapping, which belongs to a later pull request) copied into their `ldpc.cpp`; pass 6 in `attempt_decode` = the fork's pass 8 (order 2 plus filtered 3 flips, ordered by 3 damped rounds at 0.6, sync ≥ 9, discrepancy ≤ 6.5%, runner-up gap 0.25%), with the readable-frame check (`149b046`) and the position rule (`6012b1e`). No 2-tone, 3-tone or spread last try, no Deep. Pass 5's rescue now `continue`s instead of `break`ing when its budget is spent, so pass 6 still runs. Validation: `docs\last-try-decode-validation.md` in the branch (commit `85685c3`); pull request text `scorecard\pr2-pr-text.md`.

- **The readable-frame check at every pass loses frames on audio with unreadable right frames.** On the older random-text sets (7% to 14% of their frames unreadable), with the check at every pass as in the fork: Slow crowded 841 → 724 right frames (279 lost, 196 of them readable), Fast crowded 242 → 222. A refused frame is not subtracted, and the frames under it are then lost. With the check off: 0 lost (Fast 347, Slow 1,090). With the check on last-try answers only: 0 lost on all four crowded sets (Normal 116 → 192, Fast 242 → 310, Turbo 95 → 146, Slow 841 → 1,007). The branch checks last-try answers only. Real-style traffic has no unreadable right frames, so the 48-set and tracking results were the same both ways. **The fork's `149b046` has this loss on random-text audio;** on real traffic it does not show (0 of 18,500 live frames unreadable, S142).
- **Their checks:** CTest 35 of 35, Debug and Release; tracking checks no changed results. Count check and desktop comparison fail on 1 extra frame, `SJWkJnSNwzqH` in `A_1_4.wav` (`A_2_5.wav` is the same file, same MD5, so it counts twice). It reads as `KD8SKZ: KN4CRD HEARTBEAT SNR -14`, like three other answers to KN4CRD in that recording; v3.0.3 decodes it (S147).
- **48 real-traffic sets, tracking disabled:** right frames 320,213 → 344,136 (+7.5%), whole messages 108,744 → 118,153 (+8.7%), wrong frames 0 → 2 (`pz5x3LDlSJm0` rn_crowd_dc, data "O "; `NXo3T0mxjvDX` rs_fade, compound "LYY/OJN/IJK"). Normal +5.6%, Fast +8.3%, Turbo +16.0%, Slow +4.6%. 23,934 gained, 11 lost.
- **Tracking on, 12 `_dc` sets:** +7.3% right frames, +8.6% whole messages, wrong 0 → 1 (`pz5x3LDlSJm0`); tracking adds +1.1% to the branch.
- **Processor cost (instruction counts):** crowded Normal 1.31×, Fast 1.16×, Turbo 1.19×, Slow 1.16×, 4 stations 1.01×, noise 1.00×. Processor seconds were disturbed by other test machines running at the same time (`js8split`, `ft8score`, up to 19 of 24 cores).
- **Run limits missed:** the 48-set rerun after the readable-check change was cut by its 25-minute chain limit after 29 sets, then a 19-set redo by its 12.7-minute limit after 5; the remaining 14 were redone separately. Under the other machines' load, sets took about twice their unloaded time.

### Pull request #6 split in two (2026-11-25) [S150]

The JS8Core maintainer replied on #6: the whole PR conflicts with work being ported from desktop JS8, but he wants the "coarse timing bias correction" (start-time fix) and the "second fine timing search" (second time fit) as their own PRs. Rob's decision: two new PRs, close #6 after. The whole-frame read was left out (desktop JS8Call-improved v3.0.3 already reads to 2,812 samples).

- **Branches** (on `feaec6f`, upstream `main` unchanged): `coarse-timing-bias` (`e4c40b4` + doc `bc3cfd4`, `docs/coarse-timing-bias-validation.md`), `second-fine-timing` (`febbf2b` + doc `0924693`, `docs/second-fine-timing-validation.md`); worktrees `scorecard\pr3-bias`, `scorecard\pr4-retime`; both pushed to the fork. The two diffs together equal `80bd1a0` minus its read-length lines.
- **Their checks, both branches:** CTest 35 of 35 Debug and Release, count check and tracking checks pass, desktop comparison 28 of 28 with **no extra frame**: the extra `QB+p3UuGBfqK` (`A_2_9.wav`) in #6 came from the read-length change. Also passes with both fixes together.
- **48 real-traffic sets, tracking disabled** (right frames / whole messages, wrong frames 0 in every build):

| Build | Right frames | Whole messages | Normal | Fast | Turbo | Slow |
|---|---|---|---|---|---|---|
| `feaec6f` | 320,213 | 108,744 | 98,057 | 75,672 | 47,191 | 99,293 |
| Coarse timing bias | 343,431 (+7.25%) | 119,470 (+9.86%) | +1.55% | +11.98% | +19.28% | +3.56% |
| Second fine timing | 338,482 (+5.71%) | 117,263 (+7.83%) | +1.68% | +9.00% | +13.40% | +3.51% |
| Both | 344,522 (+7.59%) | 119,912 (+10.27%) | +1.78% | +12.26% | +19.64% | +4.05% |
| #6 (both + whole-frame read) | 355,372 (+10.98%) | 124,208 (+14.22%) | | | | |

- **The two fixes overlap:** the second search on top of the bias correction adds 1,091 frames (+0.32%); the bias correction on top of the second search adds 6,040 (+1.78%). Check: Slow in "both" decodes 103,317 frames, exactly #6's Slow (Slow never had the read change).
- **Lost / gained against `feaec6f`:** bias 2,250 / 25,468; second search 1,520 / 19,789; both 2,245 / 26,554.
- **Tracking on, 12 `_dc` sets:** bias 74,449 → 80,184 (+7.70%), messages +10.30%; second search → 78,844 (+5.90%), messages +7.91%; wrong 0.
- **Processor time per file, tracking off** (ratio to `feaec6f`): bias crowded Normal 1.05, Fast 1.21, Turbo 1.06, Slow 1.16, 4 stations 1.01, noise 0.99; second search 1.08, 1.15, 1.09, 1.17, 1.01, 0.99. Instruction ratios within 0.04 of these. Other test machines (`js8pr2`, `ft8score`, `easyjs8-build`) ran at the same time; `feaec6f` crowded Normal measured 0.225 s here against 0.217 s in the #6 run.
- **PR texts:** `scorecard\pr3-pr-text.md`, `scorecard\pr4-pr-text.md`. Opened 2026-11-26 from Chrome as VA3OSO: #7 (coarse timing bias, https://github.com/JS8Call-improved/JS8Core/pull/7) and #8 (second fine timing search, https://github.com/JS8Call-improved/JS8Core/pull/8, text points to #7); both mergeable, their two workflows `action_required` (maintainer approval). Rob posts every comment himself, including the one closing #6.

### #7, #8 and #9 merged; damping and the spread reading tried on their code (2026-11-26) [S151]

- **Merged by punk-kaos, no review comments:** #7 01:24 UTC (`bd1f164`), #8 01:47 (`67f6563`), #9 01:49 (`ed829fc`). His follow-ups on the last try: `52a8044` bugfix and test, `ae41d59` decode budget in the last try, `fb90e99` last-try results not subtracted, `ae3d979` frame types compared in the nearby-frame guard, `f5ddf26` shared hard-error limits, `621d6de` WAV tests count verified last-try recoveries (`tools/reference/expected_core_only.tsv`, `--expected-core-only`).
- **`621d6de` on the 48 sets:** 364,425 right frames, 127,011 whole messages, 6 wrong.
- **Damping (`2428ff6`) on `621d6de`:** +0.00% on the 48 sets, no change on the 10 Hz sets. Dropped.
- **Spread reading (`5ad9bbc`) on `621d6de`**, as pass 6 = belief propagation on the spread reading, pass 7 = their last try, pass 8 = last try on the spread reading: 10 Hz Normal 1 → 678 of 2,400 frames, Fast 146 → 400 of 800, Turbo unchanged, 30 Hz 0, 0 wrong (also with tracking). 48 sets 364,425 → 366,658 (+0.61%), all from the Slow drift sets, 0 lost, wrong 6 → 7. Tracking `_dc` +1.20%, wrong 4 → 4. Processor 0.99× to 1.03×. Without pass 8: 10 Hz Normal 360, Fast 362.

### Fifth pull request built: the spread reading on their code (2026-11-26) [S152]

Branch `spread-reading` (worktree `scorecard\pr5-spread`). Their main moved twice while it was built: `6b30813` (noncoherent soft reading in pass 2, `s_k = |Z|² S/(N+S)/N`: the spread reading's centre term) and `a2c01d2` (deep sync on by default; the deep path runs passes 1 to 4 only).

- **Their two commits on the 48 sets:** `621d6de` 364,425 → `a2c01d2` 363,876 right frames (−549, −0.15%), wrong 6 → 6.
- **On `a2c01d2`** (commits `0ea3144` + doc `f52a27a`, pushed to the fork, then replaced):
  - Fast-fading sets, tracking off: Normal 10 Hz tuning sets (`itu_hm_s`, `itu_ld_s`) 0 → 222 of 800; fresh (`_f`, `_g`) 1 → 456 of 1,600; Fast 146 → 401; Turbo 589 → 589; 30 Hz 0 → 0; 0 wrong everywhere, also with `--tracking both` (Fast 150 → 417) and `--deep-sync` (Fast 146 → 403); noise 0 wrong.
  - 48 sets: 363,876 → 366,427 (+0.70%), messages +0.53%, Slow +2.38%; 2,551 gained (Slow 2,550 on the six drift sets, Normal 1 on `rn_flat_c`), 0 lost; wrong 6 → 7, the same new frame as on `621d6de` (`674e6d65716c61444e37736e`, `rs_flat_d/S-18_250.wav`), **from pass 8** (checked: a build with pass 8 skipped decodes only the right frame there).
  - Tracking `_dc`: 84,995 → 86,121 (+1.32%), Slow +5.26%, 1,126 gained, 0 lost, wrong 4 → 4.
  - Processor time 0.84× to 1.00× (instructions 0.96× to 1.00×); on `621d6de` it was 0.99× to 1.03×. Why it is lower here is not known.
  - Their checks: CTest 38 of 38 Debug and Release, counts, tracking checks, package smoke test, desktop comparison with `--deep-sync` and `--expected-core-only` (28/28 + 2/2): pass.
- **Their main moved again before the PR was opened:** `4577632`, `2d18cac`, `01c96b5`, `5071418` (coherent likelihood retry in pass 2, on by default in the test program; adaptive interference cancellation, on by default in the engine, `--adaptive-sic` in the test program and in their desktop comparison). The branch conflicted. It was rebuilt on `5071418` with the same change (`patch_spread3.py`) and re-measured.
- **On `5071418`** (commits `03e35fe` + doc `2ac8146`, force-pushed to the fork over `f52a27a`): fading sets the same for the branch (Normal 1 → 678, Fast 148 → 401, Turbo 590 → 590, 0 wrong, also with `--tracking both`, `--deep-sync`, `--adaptive-sic`). 48 sets 365,213 → 367,686 (+0.68%), messages 127,371 → 128,033 (+0.52%), wrong 6 → 7 (same frame, pass 8 checked again); 2,474 gained, **1 lost**: `rs_fade_dc/S-12_428.wav` `78726b59494f662b2b2b2b2b` at 1027.5 Hz. Pass 6 finds a new right frame at 1487 Hz there; after it is subtracted the 1027.5 Hz frame fails. With pass 6 not subtracted all 4 frames decode; on the 12 Slow sets that build gains 2,466 and loses 0 (subtracting: 2,473 / 1). Kept subtracting; the PR offers to switch. Tracking `_dc` 85,218 → 86,317 (+1.29%), 1,100 gained, 1 lost, wrong 4 → 4. Processor 0.91× to 1.01×, instructions 1.00×. Their checks: CTest 39/39, counts, coherent likelihood WAV test, tracking checks, package smoke, desktop comparison with `--adaptive-sic --deep-sync` and `--expected-core-only` (28/28 + 2/2): pass. The first CI run hit its 594 s limit after the Release `--wrap` step; the rest was run separately and passed. `5071418` itself vs `a2c01d2` on the 48 sets: 363,876 → 365,213.
- **Opened 2026-11-26 from Chrome as #10:** https://github.com/JS8Call-improved/JS8Core/pull/10. No conflicts; their 3 workflows started without approval this time.

### PR #10 rebuilt after review (2026-11-26/27) [S155]

punk-kaos, 2026-11-26 22:23 UTC: the branch conflicts with his newer decoder commits, spread-decoded frames should not be subtracted, the new BP pass bypasses the optional-work budget, the spread threshold fires on weak evidence, no reproducible regression test. All five checked against the code: true. Rebuilt on `c4c6f53` (his `a20331a` LDPC rescue + aided re-demodulation, `bcea46c` adaptive whitening, `c4c6f53` quadratic phase retry) as commits `62a855c` (code) + `9b798b5` (doc), force-pushed over `2ac8146`; PR title and description replaced (built-in browser; Chrome not connected).

- **Shape:** a report-only retry after adaptive whitening, his pattern: `optional_allowed()` checks, own `RetryBudget::spread` (64 per decode), switch `DecodeParams`/`EngineConfig::spread_reading`, results through `suitable_last_try` (readable, no different frame near), never subtracted. BP first, then OSD with the last try's limits (untracked only). Gates: neighbour share ≥ 0.2, centre signal `t0` ≥ 4, spread-reading Costas ≥ 9 of 21 (no ordinary Costas minimum beyond the existing 7).
- **Picking the limits** (test copies `patch_tune.py`, `patch_tune2.py`, `patch_t3.py`, scripts `tries.py`, `t0dist.py`, `cpuprobe.py`):
  - Tuning sets 800 frames: gates off 187, ordinary Costas ≥ 9 153, spread Costas ≥ 9 175, both 153. Signal minimum 0 to 4 changes nothing there.
  - Noise (`noise4`, `bnoise`, `cnoise`, `enoise`): 17 tries with no signal minimum, all `t0` < 4, 0 decoded; at 4 none. `rs_flat_d` successes with `t0` < 4: 13 of 2,017.
  - Budget on `rs_crowd_d`: `c4c6f53` 7,226; budget 16 7,452, 32 7,593, 64 7,617, unlimited 7,618; 31-33 s each. Successes there reach try 102 in one decode; `rs_flat_d` at most 14 tries per decode.
  - The fading sets have random frame text; `suitable_last_try` refuses unreadable ones: tuning sets 175 with it, 269 without (old version 222). Subtracting or not: no difference there.
- **Results vs `c4c6f53`:** fading Normal 10 Hz 1 → 534 of 2,400 (tuning 0 → 175, test 1 → 359), Fast 148 → 306, Turbo 590 → 590, 30 Hz 0, 0 wrong (also `--tracking both`, `--deep-sync`, `--adaptive-sic`; 4,800 noise chances). 48 sets 366,769 → 368,798 (+0.55%), messages +0.45%, 2,029 gained (Slow drift sets only), **0 lost**, wrong 6 → 7: the same frame `674e6d65716c61444e37736e`, now from the OSD step on the spread reading (sent frame at 1470.09 Hz, ours at 1470.25 Hz). Without the OSD step: no new wrong frame, Slow drift gain 383, Normal 10 Hz test 146, Fast 265; kept. Tracking `_dc` 85,858 → 86,781 (+1.08%), 923 gained, 0 lost, wrong 4 → 4. Instructions 0.93× to 1.00× tracking off, 1.00× to 1.07× tracking on.
- **Regression test** `tools/spread_reading_test.cpp`: seeded in-code Normal frame, 32-path Gaussian Doppler 10 Hz, seed 1 at amplitude 1000 (seed 1 decodes only with the retry at 700, 1000 and 1500); checks decode, budget denial, switch off, noise, unfaded frame without budget. Their checks: CTest 41/41 Debug and Release, counts, coherent likelihood, tracking checks, package smoke, desktop comparison PASS (30 expected records).
- **Measurement problems:** a container `ft8score` (other work on this PC) used about 11 cores from about 23:52 UTC; the 48-set run of this branch hit its 27.5 min limit with 14 sets left and the tracking runs hit 9.9 min. Those sets were rerun after the load stopped; wall times from that run are not compared. The first CI run hit its 11 min limit after the Debug half; Release was run separately and passed.
- **punk-kaos 22:53 UTC** on Rob's reply: "Sounds good, I'll keep an eye out for it."

### Fork checks: allowed extra frames (2026-11-27) [S157]

Every push to the fork's `main` since 2026-11-26 01:15 UTC failed both GitHub workflows: build and CTest passed, then the count check (`expected reference 8 decodes, received 10`) and the desktop comparison (`FAIL: 12 desktop interoperability mismatches`, 28/28 desktop records matched) failed on 7 frames the pinned desktop decoder (`0130e04`) does not decode. Fix as upstream's `621d6de`: its `compare_wav_results.py` (ours was identical to upstream's before it), `tools/reference/expected_core_only.tsv` with our 7 records, `--expected-core-only` in `desktop-interoperability.yml`, and the counts in `tools/wav_decode_test.cpp` (A_1_4 5, A_2_1 1, A_2_5 5, A_2_6 6, A_2_9 10).

Each extra frame was checked before it went on the list. Check: fit time and frequency on the 21 Costas symbols only, then count the 58 data symbols where the frame's tone is the strongest of the 8 (chance about 7). Control: a different real frame placed at the same spot (frames to the same station share bits, so a control with the same last characters scores 12 to 19).

| File | Frame | Reads | Pass that accepted it | Data symbols matching | Control | Other decoders |
|---|---|---|---|---|---|---|
| A_1_4, A_2_5 (same file) | `SJWkJnSNwzqH` | KD8SKZ: KN4CRD HEARTBEAT SNR -14 | 7 | 47/58 | | v3.0.3 decodes it |
| A_2_1 | `vTA7BWh1Y7++` | data frame | 1 | 43/58 | 7 | none |
| A_2_6 | `VkN60el+CDqM` | K8CJM: AC9BA HEARTBEAT SNR -09 | 1 | 55/58 with `T1Bpdel+CDqG` removed | 14 | none |
| A_2_6 | `T1Bpdel+CDqG` | NR5G: AC9BA HEARTBEAT SNR -15 | 8 (last try, local-noise retry) | 38/58 with `VkN60el+CDqM` removed | 12 | none |
| A_2_9 | `QB+p3UuGBfqK` | AC9BA: K0EIA HEARTBEAT SNR -11 | 1 | 30/58 (on the 41 symbols that differ from the control: 22) | 11 | none |
| A_2_9 | `Vovy1UuGBfqQ` | W9DRR: K0EIA HEARTBEAT SNR -05 | 7 (sync 15) | 34/58 with `VkNoM-uGBfqK` (+1 dB, 2.5 Hz and 0.38 s away) removed; 18/58 on the raw recording | 15, 19 | none |

- The two A_2_6 frames sit at 799.0 Hz, 0.085 s apart; on the 36 symbols where they differ each frame's own tone is strongest 20 and 21 times, the other's 8 and 5: two signals.
- `Vovy1UuGBfqQ` read weakly on the raw recording because the strong frame beside it fills those bins; the decoder accepted it on the audio left after that frame was subtracted. Its reported SNR (-5 dB) is too high for its match count.
- **Found on the way:** JS8Call-improved v3.0.3 decodes 2 frames in A_2_6 that js8core-plus does not: `VkB4eel+CDqS` (K3CHB: AC9BA HEARTBEAT SNR -03, 600.5 Hz) and `VlKXp8l+CDqI` (N3RTB: AC9BA HEARTBEAT SNR -13, 601.5 Hz). Not looked into.
- Local run, Release and Debug: CTest 19/19, count check exit 0, desktop comparison `PASS: 9 WAV files and all 35 expected records matched` (28/28 desktop, 7/7 expected). Debug CTest took over 200 s (decoder round trip 114 s, callsign hints 72 s).
- **2026-11-27, an 8th record:** the answered-station hint decodes `SIsrh8l+CDqU` (KC1GTU: AC9BA HEARTBEAT SNR -01) in A_2_6; checked and added, A_2_6 count 7 (section 18).

### PR #10 second review: order, OSD limits, tracked paths, test noise (2026-11-27/28) [S163]

punk-kaos, 2026-11-27 22:54 UTC: (1) the retry runs before the LDPC rescue, aided re-demodulation and quadratic phase retry, so it can take frames those would get and keep the rescue's frames out of subtraction; (2) the OSD limits should be set for the spread reading itself, given the wrong frame; (3) tracked and deep sync attempts get no `RetryBudget`, so the retry never runs there, against what the doc said; (4) the test uses `std::normal_distribution`, which differs between standard libraries. All four checked against the code: true (calls at `legacy_decoder.cpp` 1565 and 1671 pass no budget; upstream's own `engine_tracking_test.cpp` notes the same distribution problem and tries 8 seeds).

- **(1) Order:** the retry now runs last, through a small `last_retries` step that every failing exit of the established retries already passed through (quadratic retry, then the spread reading). Aided re-demodulation overwrites the tone magnitudes; a copy taken just before it is put back for the spread reading. Same retry run last, old OSD limits: 48 sets 2,015 gained (was 2,029), 0 lost, the same wrong frame.
- **(2) OSD limits:** test copy `patch_osdlog.py` logged every OSD answer before its limits (45,079 spread, 311,546 last try) on the 48 sets and `noise4`, `bnoise`, `cnoise`, `enoise`. Chance = an answer within the limits with acceptable hard errors that is not the sent frame (each about 1 in 4,096 of a wrong frame, section 4 [S30]). Last try at 0.065 / 0.0025: 33,508 right, 41,323 chances, 1.23 per right frame, 8 wrong seen. Spread step at the same limits: 5,444 right, 9,166 chances, 1.68, 2 wrong. Rule (Rob's go-ahead 2026-11-27): most right frames with chances per right frame no higher than the last try's, picked on even-numbered files (grid discrepancy 0.020-0.100 by 0.005, gap 0-0.02 by 0.00125), checked on odd ones. Picked 0.085 / 0.00375: even 2,475 right, 2,590 chances (1.05); odd 2,619, 2,412 (0.92); all 5,094, 5,002 (0.98), 0 wrong. Script `calib.py`, output `calib1.txt`.
- **(3) Tracked and deep sync:** docs fixed, not code: none of his budgeted retries (rescue, aided re-demodulation, whitening, quadratic) runs there either. Doc and README now say ordinary attempts only; the `--tracking both` and `--deep-sync` gains come from the ordinary attempts in those runs.
- **(4) Test:** uniform values from one raw `mt19937` word, Gaussian by Box-Muller; no standard distributions. Seed re-picked by the old rule (lowest of 1-20 decoding only with the retry at 700, 1000 and 1500): seed 2 (9 of 20 qualify).
- **Results vs `c4c6f53`** (final code; frames on the 6 Slow drift sets and 4 fading test sets identical to the measured build after the diff was shrunk): 48 sets 366,769 → 368,657 (+0.51%), messages 127,871 → 128,424 (+0.43%), 1,888 gained (`rs_flat_d` 437, `rs_flat_dc` 414, `rs_crowd_d` 364, `rs_crowd_dc` 342, `rs_fade_dc` 170, `rs_fade_d` 161), **0 lost, wrong 6 → 6** (the old wrong frame is refused). Against the retry run last with old limits: 175 frames fewer, 48 more. Fading Normal 10 Hz tuning 0 → 167, test 1 → 345, Fast 148 → 304, Turbo 590, 30 Hz 0, 0 wrong (also `--tracking both`: Fast 152 → 308; `--deep-sync`: Fast 149 → 305; `--adaptive-sic` same). Tracking `_dc` 85,858 → 86,728 (+1.01%), 870 gained, 0 lost, wrong 4 → 4. Instructions 1.00× on all six CPU sets, tracking off and on; processor time 0.96-1.03×. Their checks: CTest 41/41 Debug and Release, counts, coherent likelihood, tracking checks, package smoke, desktop comparison PASS (30 records).
- **Times (24-core PC, no outside load):** 48 sets 21.5 min per build; tracking `_dc` sets 8.9 min per build; fading sets 3.2 min; CPU 5.2 min; CI Debug CTest 336 s, whole CI over 11 min (first run hit its limit before the last three Release checks; they were run separately and passed).
- **Upstream rule, found before pushing:** upstream main moved to `3f3ee6c` (PR #11, Chris-AC9KH `bdeb416`, merged by punk-kaos 2026-11-27 23:57 UTC): `.claude/settings.json` + `.claude/hooks/block-git-push.sh` deny Claude Code `git commit`, `git push` and edits to `.claude/` in clones of their repo. The branch (based on `c4c6f53`) does not contain it and merges with `3f3ee6c` without conflict. Commits `40111eb` (code) + `78dc601` (doc) were made locally before this was seen; nothing pushed, PR description not changed; left to Rob.
- **Re-checked 2026-11-28 03:00 UTC, then pushed:** upstream main `26124f0` (PR #12, punk-kaos `b0d2ce4`: `wav_decode_test` runs tracking, tracked SIC, adaptive SIC and deep sync by default; decoder unchanged). The rule files are still there. No new comments on #10. The branch merges with `26124f0` without conflict (no file touched by both). Their CI on the merge: build 0 warnings, CTest 41/41 Debug and Release, counts, coherent likelihood, tracking checks, package smoke, desktop comparison PASS (30 records); Debug CTest now 367 s (was 337 s, the new defaults run more paths), so the 15-minute limit stopped the run in the Release checks and those were run separately (all passed). Rob chose to have Claude push: `git push fork spread-reading` 9b798b5..78dc601 at 03:48 UTC; PR description replaced from `scorecard\pr5-pr-text.md` (one added line: the checks also pass merged onto `26124f0`). Their workflows started on 78dc601 without approval. Scripts and output: session scratchpad `merge3\` (`ci.sh`, `rel.sh`, `ci2.out`, `rel.out`).
- Scripts and results: `scorecard\pr5-review2-2026-11-27\` (`setup.sh`, `chain1.sh`, `chain2.sh`, `check4.sh`, `ci.sh`, `ci_rest.sh`, `osdrun.py`, `calib.py`, `patch_osdlog.py`); frames `scorecard\real_out\*.c4up.tsv`, `*.rv2.tsv` (old limits, with OSD log `*.osd.tsv`), `*.rv3.tsv` (final), `*.c4upT.tsv`, `*.rv3T.tsv`.

### PR #10 third review: stage after tracking, whole frames, budget, remakeable audio (2026-11-29) [S178]

punk-kaos, 2026-11-29 18:22 UTC (comment 7260430028): (1) spread recovery runs before the symbol-tracking stage and keeps tracked SIC from those signals; (2) Costas symbols past the ordinary window are read as zero, as if measured; (3) up to 64 optional tries per submode use the budget before tracking and deep sync; (4) the validation audio and its generator are not in the PR, so the results cannot be checked. All four checked against the code: true. Rob: "give them what they want", audio on a GitHub release (VPS only as fallback).

- **(1)-(3) Code:** the reading moved out of `attempt_decode`'s retry chain into its own `spread_stage`, called from `decode_with_control` after deep sync (submodes I, E, C, B, A), on the candidates the last ordinary pass left. Whole-frame demodulation (`symbol_limit` = start + `payload_samples` when inside the received audio); the reading runs only when all 79 symbols are in. 64 tries per submode per period. Report-only; frames deep sync or earlier paths decoded are skipped. `RetryBudget` back to its 4 fields.
- **(4) Audio:** generators made portable (`portable_gen.py`: raw `mt19937` words, uniform from one word, Gaussian by Box-Muller) and put in `tools/validation/` with `sets.txt` (67 sets with seeds), `make_sets.sh`, `sets.sha256`, `score.py`, README; CMake targets `js8core-real-gen`, `js8core-synth-gen`. All 67 sets remade into `scorecard\v2sets\` (45 GB, 24 min, 4 at a time). Five sets (`rt_flat`, `_c`, `_d`, `_dc`, `rt_fade`) were cut short by a stopped first run and wrongly kept; found by short `truth.tsv`, remade, re-hashed, re-decoded; one remade a second time: same hash. 79 zips (`scorecard\v2zips\`, Slow real sets in two parts, each under 2 GiB), every file, size and CRC checked.
- **OSD limits re-picked:** on the new audio with the stage, 0.085 / 0.00375 gave 1.179 chances per right frame against the last try's 1.176: rule failed. Same rule and grid on the stage's own logged answers (23,222 spread, 311,012 last try): 0.060 / 0.00375; even 868 right, 999 chances (1.151), odd 843, 969 (1.149), all 1,711 right (the same right answers as 0.085), 1,968 chances, 0.48 wrong expected, 2 seen.
- **Results vs `c4c6f53`, new audio:** 48 sets 366,446 → 367,759 (+0.36%), messages 127,818 → 128,141 (+0.25%), 1,313 gained (`rs_flat_d` 311, `rs_flat_dc` 275, `rs_fade_dc` 195, `rs_crowd_dc` 189, `rs_fade_d` 176, `rs_crowd_d` 167), 0 lost, **wrong 4 → 6** (`rs_flat_d` `S-15_390.wav` `79446a4c78464875762d7a38`, `rs_fade_dc` `S-12_388.wav` `362b71554256364339723834`, both from the stage's OSD step, discrepancy 0.023 and 0.040, runner-up gap 0.0039 and 0.0041). At discrepancy 0.060 a gap of at least 0.0045 refuses both: 1,531 right OSD answers (-10.5%), 1,238 chances (0.809 per right), 0 wrong seen; 0.005: 1,410, 864 (0.613), 0. Not chosen: the rule does not pick it; left to Rob. Fading Normal 10 Hz tuning 0 → 208, test 1 → 368, Fast 171 → 378, Turbo 559, 30 Hz 0, 0 wrong, also with `--tracking both` (Fast 173 → 380), `--deep-sync` (171 → 378), `--adaptive-sic`; noise 1,300 files 0 decodes. Tracking `_dc` 85,728 → 86,315 (+0.68%), 587 gained, 0 lost, wrong 1 → 2 (the `rs_fade_dc` frame). Budget test (`budget_test.cpp`, 250 ms deadline, production defaults, 430 crowded files, twice): right 11,330 / 11,324 off, 11,331 / 11,330 on, 0 wrong; off-only frames 6 per run against 10 and 4 between two off runs. Instructions 1.01-1.02× on crowded sets, 1.05× `rn_flat`, 1.12× noise (26 → 29 ms per period): the stage is not free, as the earlier retry was (1.00×). Regression test seed scan with the stage: seed 2 lowest, 9 of 20.
- **Their CI:** `tools/wav_tracking_test.py` expects mode `B` to be refused; the branch adds modes B and C to `js8core-wav-decode-test`. Changed the refused mode in that check to `X`.
- Scripts and results: `scorecard\pr5-review3-2026-11-29\` (`setup.sh`, `rebuild.sh`, `rebuild2.sh`, `make_all.sh`, `fix5.sh`, `chain3.sh`, `chain4.sh`, `calib3.py`, `patch_osdlog3.py`, `budget_test.cpp`, `budget.sh`, `seed_scan.cpp`, `ci4.sh`, `zip_one.py`, `zip_all.sh`, `zip_check.py`; outputs `chain4.out`, `fix5.out`, `count4.txt`, `sum4.txt`, `gl4.txt`, `calib4.txt`, `calib5.txt`, `fade4.txt`, `budget_sum4.txt`, `cpusum4.txt`, `ci4-*.out`); frames `scorecard\v2sets\real_out\`.

## 17. Frames no decoder gets, researched on live audio (2026-11-26) [S153] [S154]

The question (Rob, 2026-11-26): are there frames on the air that none of the three live decoders gets, and can ours get them? The live log cannot show them, so the clip audio was searched.

**Audio.** The VPS `results/clips` audio up to 14:00 UTC 2026-11-26: 708 clips (522 saved when v3.0.3 missed a frame, 186 when ours did), cut into every whole Normal period with at least 99% of its audio, each period once: 1,045 periods, 4.4 hours, receiver W3HFU on 7.078 MHz. Decoded offline with `149b046` (test program), the original JS8Core and JS8Call-improved v3.0.3. The clip time stamps were checked around three of the frames below: no jumps.

**Where to look: strong sync that decodes in no pass.** A diagnostic copy of `149b046` prints, per candidate in the first outer pass (before any subtraction), the fit's sync matches (of 21) and whether any pass decoded it. Noise alone almost never fits 17 or more of 21 sync tones.

| Outer pass 1, 17+ sync matches | Count |
|---|---:|
| Decoded | 1,600 |
| Failed, no decoder got a frame within 3 Hz and 0.3 s | 92 |
| Failed, a decoder got a frame within 3 Hz and 0.3 s | 48 |

**What the 92 are** (per symbol: strongest tone, second tone and noise = median of the other 7 tones; medians over the 21 sync and the 58 data symbols):

| Group | Count | Strongest / noise, sync | Strongest / noise, data | Second / noise, data |
|---|---:|---:|---:|---:|
| Decoded, all | 1,600 | 20.3 dB | 20.7 dB | 5.6 dB |
| Decoded, sync in the failures' range (8.7 to 18.5 dB) | 661 | 14.1 dB | 13.8 dB | 5.2 dB |
| Failed, no decoder near | 92 | 11.6 dB | 10.0 dB | 5.3 dB |

- **Most are weak frames at the edge.** The share that fails climbs from 2% (data 14 dB or more over the noise) to 86% (under 8 dB): 64 of the 92 have data under 12 dB.
- **Not fading:** a 9-symbol stretch 10 dB or more under the frame's median signal in 2% of the failures, 10% of the decoded frames. **Not a noise burst over the whole band:** 11% in both.
- **Not two stations on the same frequency and time:** the second-strongest data tone is no higher in the failures (5.3 dB) than in decoded frames (5.2 dB).
- **Not FT8** (Rob asked): a copy of the decoder searching with FT8's sync pattern (3 1 4 0 6 5 2) finds 12 strong FT8 signals (14+ of 21) in 12 of the 1,045 periods, none within 50 Hz of a strong failure; JS8's pattern gives 2,438.
- **Part of a frame covered by another signal no decoder got.** Example: 20:10:15 UTC 2026-11-24, 600.0 Hz, data tones 22 dB over the noise, no decoder gets it. In its first half the second tone and the noise are both raised; from about symbol 50 (8.7 s in) both drop and the frame is clean. Its message half read straight from the tones passes the CRC: `KQ4DNM: KE2DMC HEARTBEAT SNR -12`. The bits of the 92 fail 43 of 87 parity checks (median) at the first reading, as noise does (42); decoded frames 24.
- **Message half alone.** The 87 message bits read straight from the tones, no error correction, pass the CRC for 14 frames no decoder got; 11 read as heartbeat replies between real callsigns (`KU4B: KD2UWR HEARTBEAT SNR -08`, `W0WLY: KD2UWR HEARTBEAT SNR +03`), 1 as chat (`YOU USED ARQ? `), 2 as nonsense and 1 with an odd callsign. Accepting on the CRC alone was not tried: 1,330 failed attempts give about 0.3 chance passes, and the readable plus callsign checks [S142] let 47% of random frames through.

**Research** [S153]:

- **JS8Call-improved v3.0.3 already has a noise level per symbol** (`JS8_Mode/whitening_processor.h`, GPL: idea only): each reading is divided by sqrt(tone noise × symbol noise), symbol noise = median of the 7 tones other than the strongest in that symbol, tone noise = median of that tone over the frame where it is not the strongest; an optional erasure below a threshold. It still misses all 92. Its other addition, `soft_combiner.h`, adds the readings of a failed frame to an earlier failed frame at the same frequency (1 Hz), time (0.1 s) and 32-bit pattern: it helps exact repeats only.
- Torrieri, Cheng and Valenti 2008 [S120]: a noise level per stretch of 4 to 10 symbols, 4 dB with many short interferers, a small loss with steady noise. ft8mon [S115]: noise per symbol averaged over ±7 symbols.
- Erasure tests for coded MFSK under partial-band interference (Viterbi's ratio threshold test; Baum and Pursley; Yang and Hanzo's output threshold test): known from search summaries only. The Southampton and Illinois copies refuse automated reading (403); not read.

**Tested: a local noise level** [S154] (test copy of `149b046`; switched off it equals `149b046` on all 1,045 periods, 2,714 frames). Each reading is divided by the local noise level before the usual scaling. "Always" = every candidate. "Retry" = readings as now first; the local-noise reading only for a candidate that failed every pass. "Test time" = summed decode time of the 1,045 periods run 16 at a time, against `149b046`'s 315 to 335 s on the same machine: rough.

| Rule, 1,045 live periods | Frames gained | of them no decoder got | Frames lost | Test time |
|---|---:|---:|---:|---:|
| v3.0.3's rule, always | 27 | 18 | 6 | |
| Symbol noise over ±7 symbols, always | 19 | 14 | 7 | |
| ±3 symbols, always | 25 | 19 | 8 | |
| ±1 symbol, always | 42 | 33 | 12 | |
| Own symbol only, always | 33 | 26 | 19 | |
| v3.0.3's rule, retry | 27 | 18 | 0 | |
| ±1 symbol, retry | 43 | 33 | 0 | 459 s |
| Own symbol only, retry | 33 | 25 | 0 | |
| ±1 symbol, retry with no last try | 8 | 3 | 0 | |
| ±1 symbol, retry only at 14+ of 21 sync matches | 30 | 23 | 0 | 310 s |
| ±1 symbol, retry only at 16+ of 21 sync matches | 19 | 14 | 0 | 306 s |
| ±1 symbol, retry at 14+, own rescue allowance (below) | 30 | 23 | 0 | 349 s |

- **±1 symbol, retry, on the 48 real-traffic sets** (Normal readings, against `149b046`): right frames 398,854 → 399,390 (+536, +0.13%), whole messages 140,624 → 140,840 (+216), wrong frames 9 → 12, **12 right frames lost** (9 of them on crowded sets). The 3 new wrong frames all come from the last try (pass 8) in the retry, from candidates with 9, 12 and 15 of 21 sync matches. Live, the retry's decodes by sync matches: belief propagation 13 (11 to 18 matches), last try 47 (4 with 9 matches, 1 with 10, the rest 11 to 21).
- **Retry only at 14+ sync matches:** right frames +311, wrong 9 → 10 (the 15-match frame `Op-QjkiVSLyu`, `rn_fade_d/S-18_381.wav`), 4 right frames lost. Cause of 3 of the 4: the decoder allows 32 rescue tries (pass 5) per period, shared by every candidate (`rescue_budget`); the retry used them up, and a later candidate got none (`rn_crowd_d/S-21_11.wav`: `149b046` 1 frame, the retry 0). With the retry given its own copy of the allowance, 3 of the 4 come back.
- **Retry at 14+, own rescue allowance, 48 sets:** right frames 398,854 → **399,167 (+313, +0.08%)**, whole messages 140,624 → **140,764 (+140, +0.10%)**; Fast 34,439 → 34,479, Normal 39,773 → 39,805, Slow 41,481 → 41,503, Turbo 24,931 → 24,977. Wrong frames 9 → 10 (the same frame). **2 right frames lost**, each in a file where the retry found a new right frame: `rt_crowd_dc/S-15_57.wav` gains `616b7949…` at 2,145 Hz and loses `4a2d6455…` at 844 Hz; `rn_crowd_dc/S-18_6.wav` 49 → 50 frames and loses `55632b4c…`. Why the second frame then fails is not traced.
- **Decode time, crowded sets** (6 files per level, 48 per set, one program on one processor core, one run each): Normal `rn_crowd` 27.4 → 29.1 s (+6%), Fast `rf_crowd` 11.9 → 12.4 s (+4%), Slow `rs_crowd` 57.8 → 56.5 s (−2%), Turbo `rt_crowd` 3.2 → 3.6 s (+13%). One run each, so a few percent either way is within run-to-run spread (not measured here).
- The 23 live frames no decoder got (all from the last row of the table): 17 heartbeat replies and 1 SNR report between real callsigns (`K5GKH: KJ5PSA HEARTBEAT SNR +08`, `KU4B: N4TH HEARTBEAT SNR +03`, `KD3CAQ: KG4UHM HEARTBEAT SNR -05`), `YOU USED ARQ? `, `ACK *DE* N0Y`, `KD9FDX: @HB HEARTBEAT EN51`, and 2 short chat frames (`2`, `MPH ENE`).
- **Built into `src`** (2026-11-26, Rob: gate 14, Normal only if Deep gets worse; not committed): `src\decoder\legacy_decoder.cpp`, `kLocalNoiseMinSync = 14`, `kLocalNoiseReach = 1`, the retry after Deep's smoothed-fit retry, its own copy of `rescue_budget`. Built with no warnings; `ctest` 19 of 19 passed. On the 1,045 live periods it gives the same frames as the test copy (30 gained, the same 23 texts, 0 lost). On the 48 sets in Normal it equals the test copy's numbers above exactly (right 399,167, whole messages 140,764, wrong 10, the same 2 lost).
- **Deep mode, 48 sets** (`--deep`, against `149b046` in Deep): right frames 405,233 → **405,457 (+224, +0.06%)**, whole messages 142,888 → **143,014 (+126, +0.09%)**; Fast 34,746 → 34,773, Normal 40,346 → 40,377, Slow 42,639 → 42,658, Turbo 25,157 → 25,206. **Wrong frames 12 → 12, the same 12.** So Deep is not worse by the agreed test (more wrong frames), and the retry stays on in Deep. **8 right frames lost** (232 gained), all on crowded sets: `rn_crowd_d/S-18_17`, `rn_crowd_dc/S-18_27` (2), `rs_crowd_d/S-21_24`, `rs_crowd_dc/S-06_14`, `rs_crowd_dc/S-06_31`, `rt_crowd_d/S-12_94`, `rt_crowd_dc/S-15_57`.
- **Why those 8 are lost** (diagnostic copy with a switch to turn the retry off, printing each candidate's outer pass, inner pass and sync matches): with the retry off, every one of the 8 is a late decode, found only in outer pass 2, 3 or 4 after other frames were subtracted, 6 of them by inner pass 7 or 11. In `rn_crowd_d/S-18_17.wav` the retry decodes the frame at 1,888.5 Hz in outer pass 1 (fit 0.44 s); without it the same frame decodes in outer pass 2 (0.45 s). That frame is subtracted 0.01 s differently, and the frame at 2,316 Hz (15 sync matches, decoded by inner pass 7 in outer pass 3) then fails. The rescue allowance is the same in both runs (2, 0, 0), so it is not the cause. 1 of the 7 files' retry decodes is a frame already decoded (`rs_crowd_dc/S-06_14`, 838.6 Hz), subtracted a second time. Not traced further: why a subtraction 428 Hz away changes the 2,316 Hz decode.
- **Committed `3b929d4`, pushed to the fork; live VPS on `3b929d4` since 22:38:18 UTC 2026-11-26** (no count reset). Before the upload, the live clip `v303miss_20261124-042800_Normal_1289Hz` replayed through the live program gives `YOU USED ARQ? ` with `3b929d4` and not with `149b046`; the other 2 frames are the same. First 2 minutes live: 43 frames from ours, ours 6.0% of one CPU (5.9% with `149b046`).
- **With callsign hints on, the retry costs much more** [S156]. The hint tries (own call N0OWN plus 16 heard calls, none in the audio, as in [S146]) run at the end of every decode attempt, and the retry is a second attempt, so a failed strong-sync frame pays for every hint try twice. Both builds on the same test machine, same 5 files per crowded set, hints on, processor seconds: Normal `crowd60` 19.3 → 32.4 (+68%), Fast `bcrowd` 8.7 → 15.8 (+82%), Turbo `ccrowd` 3.7 → 6.8 (+83%), Slow `ecrowd` 13.9 → 20.4 (+47%); instruction counts rise by the same shares (+71%, +82%, +84%, +47%). Frames decoded: the same in both builds (135, 112, 65, 212). With hints off the crowded-set time changed −2% to +13% (above). Easy JS8 and the live test run with hints on.
- **Crowded Fast set, all 80 files, one file per program start:** `149b046` 1,262 right, `3b929d4` 1,272 right (10 gained, 0 lost, 0 wrong), the same with hints off and on. A processor-use run with 5 files per start counted 323 right on the first 15 files for `3b929d4` with hints, against 339 for `149b046` in the 2026-11-25 run [S146]; `149b046` run again on this test machine also gives 323 on those files, so the 16 are a difference between the two runs (build or files), not a loss. The 2026-11-25 run is therefore not used as the time baseline here.
- **The costs table in the README and `docs\lab-tests.md` still shows `149b046`** (measured [S146]); whether the retry should skip the hint tries is open.
- **Not tested:** the engine's own timing (`js8live`); a gate between 14 and 16.

## 18. Answered-station hint learned inside the period, tested and built (2026-11-27) [S162]

Rob's question (2026-11-27): how can ours decode more frames than it does now, without too many wrong frames. The frames ours still fails on live audio are mostly weak heartbeat replies (section 17). Section 13 tested a hint for them with the answered stations given to the decoder in advance [S106]; here the decoder learns them itself, inside one period. Tested as a test copy first; built into `src\` the same day (end of this section).

**Labels.** Heartbeat reply = `K3FHP: K8IMT HEARTBEAT SNR -15`. Answered station = K8IMT, the second callsign. Chance = a hint result that reaches the CRC check and fails it; each one is a 1 in 4,096 chance of a wrong frame (section 4).

**What the test copy does** (`scorecard\.patch_ahint.py` on `3b929d4`, switch `JS8_AH=1`):

- Every decoded directed frame with the command HEARTBEAT SNR gives its answered station.
- After the ordinary passes, each candidate that failed with 9 or more of 21 sync matches is tried once more on the audio left after subtraction, with the hint only (no passes 1 to 11): "anyone to `<answered station>`, HEARTBEAT SNR". The hint fixes the frame type, the answered station, the command and the flags (41 of 87 bits); the sender, the SNR and the CRC bits are decoded from the audio.
- A result must keep the hint, pass the CRC, be readable [S142], stay within the 0.12 evidence limit (`kHintMaxDiscrepancy`), and not sit within 3 Hz and 0.05 s of a different frame already reported.
- **Safe variant:** belief propagation only, on the 1-tone and the 3-tone reading (`JS8_AH_OSD=0 JS8_AH_BPB=1`). **Full variant:** belief propagation on the 1-tone reading plus the last try on both readings, as today's callsign hints run.
- Switched off, the copy gives `3b929d4`'s output (set mix401 below, 400 files, the same decodes).

**Live audio.** The VPS `results/clips` at 17:40 UTC 2026-11-27: 962 clips (744 saved when v3.0.3 missed a frame, 218 when ours did; 910 from W3HFU), cut into every whole Normal period with at least 99% of its audio, each period once: 1,441 periods, 6.0 hours, 20:47 UTC 2026-11-21 to 17:39 UTC 2026-11-27. Test program, callsign hints off. Frames = different frames per period.

| Decoder, 1,441 live periods | Frames | Gained | Lost | Hint results at the CRC check | Chances | Expected wrong frames |
|---|---:|---:|---:|---:|---:|---:|
| `3b929d4` | 3,664 | | | | | |
| Belief propagation, 1-tone reading only | 3,747 | +83 (+2.3%) | 0 | 209 | 0 | 0 |
| **Safe variant** | 3,774 | **+110 (+3.0%)** | 0 | 245 | 0 | 0 |
| Belief propagation plus the last try on the 1-tone reading | 3,829 | +165 (+4.5%) | 0 | 913 | 473 | 0.12 |
| **Full variant** | 3,871 | **+207 (+5.6%)** | 0 | 1,271 | 776 | 0.19 |
| `3b929d4`, Deep | 3,728 | | | | | |
| Deep, safe variant | 3,828 | +100 (+2.7%) | 0 | 237 | 0 | 0 |
| Deep, full variant | 3,912 | +184 (+4.9%) | 0 | 1,143 | 698 | 0.17 |

- Normal mode with the safe variant (3,774) decodes more of these periods than Deep without the hint (3,728).
- A hint round ran in 621 of the 1,441 periods: 1 answered station in 536, 2 in 73, 3 in 11, 4 in 1; 3,605 failed candidates tried, at most 17 in one period.
- **Every gained frame is a heartbeat reply. Are they real?** A hint result made of chance bits has a random sender. Checked for each gained frame: the same frame decoded in that period by a decoder in the live test (`results/live.jsonl`), or its sender a callsign in live-log frames that 2 or more decoders decoded.

  | Gained frames | Safe variant (110) | Full variant (207) |
  |---|---:|---:|
  | Same frame decoded live by another decoder | 16 | 22 |
  | Same frame decoded live by ours only (the live program runs with the heard-station hints on) | 35 | 54 |
  | Sender is a known callsign | 59 | 129 |
  | Sender not known | 0 | 2 |

  The 2 not known are both `KE8WRF` at 1,141 Hz: `KE8WRF: KG4UHM HEARTBEAT SNR -19` (12:06:00 UTC 2026-11-24, -33 dB) and `KE8WRF: N0NSR HEARTBEAT SNR -10` (13:25:30 UTC, -38 dB). The same callsign on the same frequency twice is not chance (my reading): a station too weak for any decoder in the live test.
- **Safe variant's 110 by reported level:** 65 at -22 dB or weaker, 19 from -16 to -21 dB, 26 at -15 dB or stronger. Examples: `KB3HWM: KJ5PSA HEARTBEAT SNR +04` (23:59:45 UTC 2026-11-21, 1,497.9 Hz, -21 dB, no decoder got it live); `KJ4CTD: KD2UWR HEARTBEAT SNR -18` (14:41:00 UTC 2026-11-23, 465.1 Hz, -16 dB, the original and v3.0.3 got it live).

**Wrong-frame controls.**

- **Made-up stations on the live audio** (`JS8_AH_FAKE=20`): each learned station is replaced by 20 made-up callsigns nobody answered, so every accepted hint result is a frame that was never sent. Same 621 rounds and 3,605 candidates. Full variant: 3,291 results reached the CRC check, 3 passed (3,288 chances / 4,096 = 0.8 expected), 2 were accepted: `MT6XYU: WS3SLD HEARTBEAT SNR +02` (period 15:02:45 UTC 2026-11-24, 1,664.6 Hz, -27 dB) and `U02RYX: NB9MKG HEARTBEAT SNR +19`. Safe variant: 0 results reached the CRC check.
- With the true station the full variant has more chances per station (776) than with a made-up one (3,288 / 20 = 164). The extra ones are likely near misses on real replies to that station; not checked.
- **Lab control** `ctl501` (seed 501, 1,250 files, -20 to -24 dB: one strong reply to station A at -10 dB and three weak replies to another station B): 0 wrong frames in every run. The weak replies to B rose 953 → 1,122 (safe) → 1,255 (full) of 3,750, because one decoded weak reply names B for the other two.
- **Noise only** (`noise4`, 400 files): no reply is decoded, so no hint round runs; 0 decodes.
- **The 48 real-traffic sets hold no heartbeat reply** (`scorecard\real_gen.cpp`: its replies are SNR, ACK, HEARING?, GRID?, 73, RR, QSL?, INFO?, STATUS?, SNR?), so the hint never runs on them. The first 9 sets (`rn_crowd`, `rn_fade` with their `_c`, `_d`, `_dc`, and `rn_flat`) came out byte-identical to the saved `3b929d4` decodes, 0 hint rounds; the run was stopped there.
- **Safe variant over every run in this section** (live Normal and Deep, mix401, mix402, the three other speeds, ctl501): 927 results reached the CRC check, 1 failed it (Slow lab set).

**Lab sets by level** (new generator mode `hbmix`, `scorecard\.patch_ahgen.py`: per file one strong reply to station A at -10 dB, two weak replies to A, one weak reply to another station B, every sender a random callsign on no list; 50 files per level). Weak replies to A decoded of 100 per level, set mix401 (seed 401) / mix402 (seed 402):

| Level | `3b929d4` | Safe variant | Full variant |
|---|---:|---:|---:|
| -19 dB | 100 / 100 | 100 / 100 | 100 / 100 |
| -20 dB | 87 / 84 | 94 / 91 | 98 / 99 |
| -21 dB | 38 / 31 | 64 / 54 | 90 / 79 |
| -22 dB | 3 / 5 | 24 / 24 | 40 / 44 |
| -23 dB | 1 / 0 | 4 / 3 | 5 / 9 |
| -24 dB | 0 / 0 | 1 / 0 | 1 / 1 |
| -25, -26 dB | 0 / 0 | 0 / 0 | 0 / 0 |
| All, of 800 | 229 / 220 | 287 (+25%) / 272 (+24%) | 334 (+46%) / 332 (+51%) |

- Weak replies to B (no strong reply names B): 115 and 111 of 400 in every run. Strong replies 400 of 400. Wrong frames 0.
- **Other speeds** (seed 411, 400 files each; weak replies to A of 800, `3b929d4` → safe → full): Fast (-13 to -20 dB) 609 → 657 → 701; Turbo (-10 to -17 dB) 591 → 640 → 672; Slow (-21 to -28 dB) 314 → 360 → 403. Replies to B unchanged (310, 288, 160 of 400). Wrong frames 0.

**Time.** Summed decode time of the 1,441 live periods, 16 at a time, three runs each: `3b929d4` 443, 440, 436 s; safe variant 456, 439, 441 s; full variant 439, 441, 431 s. No difference beyond the run-to-run spread. Deep, one run each: 1,021 → 1,037 → 1,054 s.

**Not tested:**

- Callsign hints on (own call plus heard stations, as Easy JS8 and the live test run). The hint round uses only the stations learned in the period.
- The live engine's own timing (`js8live`).
- An answered station learned from its heartbeat in an earlier period (56% of on-air replies in [S92]).
- Replies with compound callsigns (only plain directed frames are learned from and hinted).
- Fading, drift and crowded lab audio.
- Periods the live test saved no clip for. A clip is saved only when a decoder missed a frame, so these 1,441 periods are not a fair sample of the band; the gain over all periods can differ.

**Result.**

- **Safe variant: fits Normal mode.** +3.0% frames on live audio, 0 lost, 0 chances on live audio, 1 chance in 927 results over every run, no measurable time.
- **Full variant: fits Deep only**, by the rule of 2026-11-19 (steps that measurably raise wrong frames run only with Deep): +4.9% on top of Deep, 0 lost, about 0.17 expected wrong frames per 6 hours of this audio, 1 per about 1,080 frames gained. A wrong one reads like a real reply: the answered station in it is real, the sender is not.

**Built 2026-11-27** (Rob: "build it, safe in Normal, full in Deep"), committed `d049bdf`, pushed to the fork:

- `src\decoder\legacy_decoder.cpp`: `kHeartbeatSnrCommand`, `learn_answered_station`, `answered_hints_`, the hint round at the end of the period decode; the safe variant when Deep is off, the full variant when Deep is on; every speed. No setting and no engine change.
- Built with no warnings; `ctest` 19 of 19 passed, Release and Debug.
- **The built decoder gives the test copy's decodes exactly** (same frames, levels, frequencies and times): the 1,441 live periods in Normal mode (3,778 records, the safe variant's) and in Deep (3,916, the full variant's); mix401, mix402, ctl501; the Fast, Turbo and Slow sets; `noise4` 0 decodes.
- Four of the 48 real-traffic sets (`rn_crowd`, `rf_crowd`, `rt_crowd`, `rs_crowd`): byte-identical to the saved `3b929d4` decodes.
- **One more frame on the fork's fixture `A_2_6.wav`** (6 → 7): `SIsrh8l+CDqU`, `KC1GTU: AC9BA HEARTBEAT SNR -01`, 839.6 Hz, -15 dB, another reply to the station the file's other replies answer. Checked as in [S157]: 16 of 21 Costas and 28 of 58 data symbols match the recording, against 10 and 11 for two other real replies to AC9BA placed at the same spot (chance about 7). The pinned desktop decoder does not decode it. Added to `tools\reference\expected_core_only.tsv` (now 8 records) and the count in `tools\wav_decode_test.cpp` (A_2_6 7). Both fork checks run locally, Release and Debug: count check exit 0, desktop comparison `PASS: 9 WAV files and all 36 expected records matched` (28/28 desktop, 8/8 expected).
- **Live VPS on `d049bdf` since 18:46:32 UTC 2026-11-27** (Rob: "update the VPS"), no count reset: the scoreboard's counts since 16:02:24 UTC now mix `3b929d4` and `d049bdf`. At the switch: JS8Core release 909, JS8Core main 953, v3.0.3 (bug fixed) 899, JS8Call v2.2.0 955, js8core-plus 1,002, any decoder 1,014. Old program kept as `bin/js8live_ours.bak-3b929d4`, page as `index.html.bak-d049bdf` (label change only; the PC copy `scorecard\live\index.html` is the same). Live program built in `js8live` (`/src/ours_d049bdf`, `/opt/js8live_ours_d049bdf`, no warnings).
- **Before the upload, two saved clips replayed at real speed through the old and the new live program** (callsign hints on, the engine's own timing): `20261123-122615_Normal_891Hz` old 5 decodes, new 6, the extra one `KQ4MCA: KB7ITU HEARTBEAT SNR -12` (202.1 Hz, -26 dB), a reply to the station the period's other replies answer; `20261121-235945_Normal_667Hz` 11 and 11, the same frames. None lost.
- Not done: README and lab pages, the costs table.

## 19. Fourth look: live misses, ours against JS8Core main, new reading (2026-11-28) [S164] [S165] [S166]

Rob's request (2026-11-28): keep looking for new ways to improve the decoder: new research, and the frames ours missed in tests. This section is reading and counting only; the one test that came out of it is at the end.

### Live frames ours missed, 16:02:24 UTC 2026-11-27 to 04:35 UTC 2026-11-28 [S164]

**Labels.** Counted frame = a frame at least one decoder decoded, not in an audio-gap period, in a period ours was checked for (the page's rule). Ours = `3b929d4` until 18:46:32 UTC, `d049bdf` after. JS8Core main = upstream `c4c6f53` with every addition on (the engine's defaults).

| Decoder | Frames of 2,839 |
|---|---:|
| JS8Core release `cba17f3` | 2,487 |
| JS8Core main `c4c6f53` | 2,649 |
| JS8Call-improved v3.0.3 (bug fixed) | 2,442 |
| JS8Call v2.2.0 | 2,648 |
| Ours | 2,801 |

Against JS8Core main: both 2,632, ours only 169, main only 17.

The 38 frames ours missed, sorted by me from the live log:

| Group | Frames | Example (sender, time UTC, frequency, level) |
|---|---:|---|
| Only JS8Call v2.2.0 decoded it; the text reads as nonsense | 15 | `Fd30OwFqhHnw` (20:27:30, Slow, 822 Hz, -26 dB, time offset -2.3 s); `OO_DENY E 3 ]I A` (23:16:12, Turbo, 1,660 Hz, -24 dB) |
| Only JS8Core main decoded it; no other decoded frame within 60 Hz | 12 | `SUBSPACE MODE.` (KX3DX's frequency, 00:19:45 28 Nov, 1,993.8 Hz, -15 dB) |
| A stronger frame within 52 Hz in the same period | 7 | `KB4KGB: KD2UWR HEARTBEAT SNR -13` (17:17:15, 947.4 Hz, -23 dB; a frame 41 Hz away, 24 dB stronger) |
| Station clock 2.5 s late; only v3.0.3 got it | 2 | `K4KUS: KE2DMC HEARTBEAT SNR +09` (22:10:15, 645.9 Hz, +6 dB) |
| Other | 2 | `NV8P: KI6WDY HEARTBEAT SNR -18` (18:24:15, 498.5 Hz, -10 dB, v3.0.3 only, before the switch to `d049bdf`); `WA3YWU: PY6TL HEARTBEAT SNR -11` (22:17:00, 988 Hz, -17 dB, v2.2.0 only) |

- **The 15 nonsense frames** are likely wrong frames of v2.2.0 (not proven). Time offsets up to ±2.4 s, 7 of them at -24 to -26 dB. All 4 Slow frames and the one Turbo frame of the 12.5 hours are among them. They count in the page's "any decoder" total and as a miss for every other decoder.
- **The 12 main-only frames** come from 5 stations, -15 to -25 dB:

  | Station or frequency | Frames | Times UTC |
  |---|---:|---|
  | W4MSI/P, 1,200 Hz | 4 | 17:09:15, 17:22:45, 17:29:15, 17:40:45 (27 Nov) |
  | KX3DX's frequency, 1,994 Hz | 4 | 00:19:00, 00:19:45, 00:20:00, 00:26:20 Fast (28 Nov) |
  | KF5NRU, 1,999.5 Hz | 2 | 04:14:45, 04:16:45 |
  | W8VYM, 1,189.8 Hz | 1 | 01:19:15 (`, GA BTU`, -25 dB) |
  | WW8O, 1,950 Hz | 1 | 18:20:50 Fast (`WX? EM88MR 2`, -19 dB) |

- W4MSI/P sent 26 frames 17:08 to 17:41 UTC at -16 to -23 dB. Decoded: JS8Core main 24, ours 22, JS8Call v2.2.0 20, JS8Core release 14, v3.0.3 (bug fixed) 7. Ours alone got 2 (`W4MSI/P: WW8O  ` 17:08:15, `W4MSI/P: WW8O RR` 17:15:45). A steady -20 dB station is decoded by all five as a rule (my reading of the live log), so this station's signal is hard for every decoder; why is not known.
- 12 of the 38 are from before the switch to `d049bdf`.

### Lab: ours against JS8Core main, saved decodes [S165]

The 48 real-traffic sets (section 12), Normal mode. Ours = `3b929d4` (`real_out\<set>.c3b929d4.tsv`); JS8Core main = `c4c6f53` as its own wav test program runs it, which switches adaptive interference cancellation and deep sync off (`real_out\<set>.c4up.tsv`, [S163]).

| Of 718,880 frames sent | Right frames |
|---|---:|
| Ours | 399,167 |
| JS8Core main | 366,769 |
| Only main | 1,194 |
| Only ours | 33,592 |

- 584 of the 1,194 are on the six Slow sets with drift (`rs_fade_d` 157, `rs_fade_dc` 173, `rs_flat_d` 74, `rs_flat_dc` 102, `rs_crowd_d` 38, `rs_crowd_dc` 40). The other 610 are 2 to 43 per set. At Normal speed main-only frames are 153 at -21 dB and 94 at -18 dB.
- **Drift costs ours most at Slow** (six sets with drift against the same six without):

  | Speed | Without drift | With drift | Change |
  |---|---:|---:|---:|
  | Slow | 66,694 | 50,526 | -24.2% |
  | Normal | 55,871 | 54,830 | -1.9% |
  | Fast | 48,906 | 48,675 | -0.5% |
  | Turbo | 36,843 | 36,822 | -0.1% |

  Ours misses 1,220 of 22,244 Slow frames even at -6 dB. The live band had no real Slow frame in the 12.5 hours above.

### New reading [S166]

- **WSJT-X 3.0.0** (general release 6 April 2026): parallel FT8 decoding "and other changes that yield improved decoding speed and performance"; no figure given.
- **WSJT-X "a8" decoding** (`lib/ft8/ft8_a8d.f90`, GPL, idea only): only within 10 Hz of the receive frequency and only when the other station's callsign and grid are known. It builds 206 complete messages for that contact, compares each as a whole waveform with the audio (time search ±200 samples at 200 Hz), and keeps the best match if it passes three limits (hard errors at most 54, match score at least -159, peak at least 0.71). No LDPC decode and no CRC check. For JS8 it fits only frames whose whole content is known ahead, such as repeated heartbeats and CQs (63% of on-air heartbeats and CQs were repeats [S92]). Not tested.
- **WSJT-X Q65 drift search** (`lib/qra/q65/q65.f90` lines 486 to 542): the sync search tries a set of straight-line drifts and keeps the best. FT8 has no drift following; G4WJS (2018) puts the limit for FT8 at about half a tone spacing of drift per transmission. This is the published way to the Slow drift loss above (lead 7 of section 14).
- **Erasure tests** (Viterbi's ratio threshold, Yang and Hanzo): the search summaries describe hard-decision Reed-Solomon decoding only; nothing found for a soft-decision LDPC decoder. Papers not read in full.
- **Last try:** no new method beyond those in sections 4 and 14; Li and Yu (arXiv 2509.25580) need a trained network.
- PyFT8 and wsjtr: nothing new. CE3TSK's site returned no document list.
- Not read: upstream's validation documents (`docs/soft-likelihood-validation.md`, `coherent-costas-validation.md`, `symbol-tracking-validation.md` on main).

### Which of main's additions decodes the 12 main-only frames (tested 2026-11-28) [S167]

Rob (2026-11-28): "note it, then run the 12 clip check". The 12 saved clips were replayed at real speed through a test copy of the live program built on JS8Core main `c4c6f53`, with each addition switched by `EngineConfig` (12 clips at once, one setting at a time, PC test machine `js8live`). Found = the frame the live JS8Core main decoded, same text, within 3 Hz.

| Setting | Frames found of 12 |
|---|---:|
| Everything on (main as it runs live) | 12 |
| Optional budget 0 (also turns off main's last try and symbol tracking) | 0 |
| The seven additions off, budget kept | 0 |
| One addition off: deep sync | 11 |
| One addition off: coherent likelihoods (`2d18cac`) | 10 |
| One addition off: adaptive whitening (`bcea46c`) | 8 |
| One addition off: adaptive interference cancellation, LDPC rescue, aided re-demodulation, quadratic phase | 12 each |
| Only adaptive whitening on | 10 |
| Only coherent likelihoods on | 8 |
| Only deep sync, adaptive interference cancellation, LDPC rescue, aided re-demodulation or quadratic phase on | 0 each |
| Ours `d049bdf` (the live program, same replay) | 0 |

- **Adaptive whitening gets 10 of the 12 alone; coherent likelihoods 8; the two together 11.** 7 clips decode with either one.
- Adaptive whitening only, not coherent: `UR WILLING TO SHARE.`, `FOR NOW. 73 AND ` (W4MSI/P), `SUBSPACE MODE.` (1,994 Hz).
- Coherent only, not whitening: `HAVE TO LOOK AGAIN.` (Fast, 1,994 Hz).
- `, GA BTU` (W8VYM, -25 dB) needs deep sync, coherent likelihoods and adaptive whitening together: it is lost when any one of the three is off, and no single one gets it.
- **What adaptive whitening does** (`bcea46c`, read): when one of the 8 tones carries more than 2.5 times the noise of another, or noise bursts hit some symbols, the bits are scored against each tone's own noise level and burst-hit symbols get less weight; belief propagation on that, CRC kept, after the ordinary passes and the last try, at most 4 tries per period. Ours' local-noise retry (section 17) divides by the noise of nearby symbols only; it has no noise level per tone.
- **What coherent likelihoods do** (`2d18cac`, read): when pass 2 fails, the phase of the received sync tones is fitted and the data bits are scored with that phase known; CRC kept.

**Not tested:** these two methods in ours; their wrong-frame chances; their effect on the 48 real-traffic sets and the lab sets; their processor time (main runs them inside a 250 ms allowance per period); the other 5 frames only main got live (they sit next to a stronger frame).

### Research on four ideas for ours (2026-11-28) [S168] [S169] [S170]

Rob (2026-11-28): research each idea properly before building it into ours; other decoders are ideas only, never tested. Reading, plus one count on the live log. Nothing in this subsection is built or tested in ours.

**1. A noise level per tone (per-pitch noise).** [S168]
- With interference on one or a few of the 8 tones, the plain energy reading is not effective; dividing each tone by its own noise level comes close to the best possible reading (Torrieri 2008, about 4 dB with many interferers; Li 2018: for 8-tone signals a jammed tone does more harm than noise, and the best combining needs the noise level per stretch).
- A 2026 arXiv paper on narrow-band interference: a plain reading on interfered bins gives a few very large, wrong bit scores that stall the LDPC decoder; the fix is to weight each bin's scores by its noise.
- Souryal et al. 2005 (read in full): in plain noise the self-normalizing readings are 0.5 to 1 dB worse than the plain one; in bursty noise the robust one is 4 dB or more better. So: a retry only, after the ordinary passes fail.
- Lee et al. 1984 (partly read, archive.org scan): the same three receiver kinds (automatic gain, self-normalizing, clipper) for 8-tone signals under partial-band jamming.
- WSJT-X FT8 has a fourth reading that divides each symbol by its own strongest tone (`ft8b.f90`, `bmetd`, `cm=bm/den`). Ours has no per-symbol normalized reading.
- Ours already tested v3.0.3's rule (reading divided by the square root of tone noise times symbol noise) as a retry in section 17: +27 frames, 0 lost, on 1,045 live periods; the ±1-symbol retry was built instead. JS8Core main's version adds less weight on burst-hit symbols and gets 10 of the 12 main-only frames alone [S167].

**2. Phase-matched reading.** [S169]
- JS8's tones are phase-continuous at the transmitter (`src\tx\modulator.cpp:169`), so the phase can be followed across symbols.
- Cheng (dissertation): reading one symbol at a time without phase loses most for closely spaced tones; reading 4 symbols together recovers about 5 dB there. JS8's tones are fully separated (orthogonal), where the loss is small; search summaries put the coded gain for 8 separated tones at 0.5 dB or less.
- WB2FKO (TAPR 2019): FT8's phase can stop holding after about 1 s on HF, about 6 Normal symbols.
- LogLab #68: frequency fitted to hundredths of a Hz from the sync phase plus a 4-symbol reading, 2,786 → 2,903 of 3,600. LogLab #71: drift collapses the phase methods and fading raises near-miss wrong codewords 20 to 500 times; their fix is a drift fit and a check that the phase stays consistent.
- Section 10's ceiling check: 0.1 Hz frequency steps gave ours nothing, so frequency precision alone is not the loss.

**3. Whole-message matching.** [S169]
- WSJT-X's guide: the a-priori decodes raise sensitivity "by up to 4 dB" at the cost of a slightly higher rate of false decodes; low-confidence decodes are marked "?" and not sent to PSK Reporter. a8 is FT8 only, inside a contact.
- mfsk-core #468 measured its port against WSJT-X 3.2.0-rc1 on simulated files (20 per level): a8 decoded 14 of 20 at -24 dB and 7 at -25 dB, where plain decoding gets almost none below -22 dB; 0 of 20 on noise. The a7 version (next message of a pair heard one period earlier, 206 candidates, accepted when the best match is 1.3 times closer than the runner-up): 0 → 17 of 20 at -23 dB.
- JTDX (CE3TSK write-up): its hint decodes (messages the contact is expected to send, matched without the LDPC decoder) with a four-period memory gave +6% decodes on air for one or two stale hint decodes an hour; FT4 +4.7% messages, nothing lost.
- For JS8: fits directed replies whose shape is known once the pair is heard: SNR reports, RR, heartbeat replies. 2 of the 12 main-only frames are this kind (`KF5NRU: KK6DZB SNR -18`, `KF5NRU: KK6DZB RR`). Ours' answered-station hint (section 18) fixes the callsigns only. Every candidate is a whole message, so the 12-bit CRC no longer guards against wrong frames: acceptance rests on the match strength, and noise-only checks are needed.

**4. Drift search.** [S169] [S170]
- WSJT-X Q65 (`q65.f90`, read): the sync search tries a set of straight-line drifts, centred on the middle symbol, and keeps the best; its deepest stage then straightens the symbol spectra by that drift and decodes again, at the contact frequency only. The Doppler-rate paper (summary only) does the same: try a set of rates, keep the best.
- JTDX: no drift following, only small frequency tweaks in the fine sync.
- Real drift on the live log (counted): frames of one station in consecutive periods within 2 Hz of each other, chains of 4 or more, straight-line fit of the reported frequency. Normal 766 chains: 169 over 0.5 Hz per minute, 47 over 1, 10 over 2, none over 5 (worst -4.8 Hz per minute, K0NEO, about 1 Hz across a 12.6 s frame, a sixth of a tone step). Fast 93 chains, worst 4.8; Turbo 13, worst 0.6; Slow 6, worst 0.5 (0.2 Hz across a Slow frame).
- The lab drift sets drift up to 0.25 Hz per second (15 Hz per minute), three times the worst live station. Main's quadratic phase (`c4c6f53`) got none of the 12 frames alone [S167].
- Limits: one receiver, 40 m, the live log only, and only stations that decoded; a station drifting too much to decode is not in the count.
- Recorded rig drift is thermal: an IC-7000 fan moved it about 25 Hz in a few seconds at 144 MHz; a Hermes-Lite 1 lost 60% to 70% of FT8 decodes while drifting between transmissions (forum reports, not measured here).

**Also found, already covered in ours:** JTDX's re-reads with tiny shifts and added noise (85 → 98 messages on a busy band) were tested in section 10 and not built; JTDX's retry of failed frames on noise-added audio found nothing, in line with that. Ours keeps heard stations for hints for several minutes (`src\engine\callsign_hints.hpp`).

**Order chosen:** a noise level per tone first (Rob, 2026-11-28: "build per-pitch noise first"), then whole-message matching, then phase-matched reading with a phase check; drift search parked.

### Noise level per tone, built and tested (2026-11-28) [S171]

Rob (2026-11-28): "note it, then build per-pitch noise first". Built in `src\decoder\legacy_decoder.cpp` (`kToneNoiseSpread`, `kToneNoiseTries`, the tone-noise round). Ours' own code; the idea from JS8Core's adaptive whitening (`bcea46c`, MIT), whose diff was read, not run.

**What it does.** After the ordinary passes, every candidate that failed with 9 or more of its 21 sync tones matching (the same list the answered-station hint round uses) is tried once more on the audio the passes left, with no subtraction:
- Noise per tone: the median power of that tone over the whole frame, the known sync tone left out, drawn 15% toward the median tone and kept within 0.25 to 64 times it.
- Bursts: per symbol, the 4th weakest tone against its tone noise; a symbol over twice the frame's median gets its noise raised.
- Each tone scored as "the signal is here" against its own noise; bits from those scores; belief propagation (60 rounds); CRC, readable-frame and different-frame-near checks kept. No last try.
- It runs only when one tone's noise is at least 2.5 times another's, or a burst hits a data symbol; at most 4 tries per period and speed. It runs before the hint round, so a heartbeat reply found here names its station for that round.

**First version, inside the passes: 2 frames lost.** Run as one more retry inside each pass (with subtraction), it gained 13 and lost 2 on the live periods. The 2 lost were at 13:24:30 UTC 24 Nov, 749.0 and 752.1 Hz, -8 and -11 dB (one `KU4B: N4TH HEARTBEAT SNR +03`). Traced: the retry decoded a weak frame at 715.1 Hz in the first pass (sync 11) and subtracted it while the two strong frames still overlapped its upper tones, which damaged them; the build before decoded the two strong frames first. Moved after the passes, with no subtraction: 0 lost.

**Live audio** (offline, `scorecard\live\clip_ab.py`): every clip saved on the VPS, 20:47 UTC 21 Nov to 15:00 UTC 28 Nov, 1,144 clips, 1,040 periods (837 Normal, 164 Fast, 31 Slow, 8 Turbo), each period cut out and decoded with `d049bdf` and the new build. No callsign hints (the live program has them).

| Mode | `d049bdf` frames (different frames per period, added up) | New build | Gained | Lost |
|---|---:|---:|---:|---:|
| Normal | 3,273 | 3,290 | 17 | 0 |
| Deep | 3,390 | 3,402 | 12 | 0 |

- Normal mode, the 17 gained, checked against the live log: 15 were decoded live by another decoder: chat only JS8Core main got live, `NOT SURE HOW TO `, `UR WILLING TO SHARE. `, `FOR NOW. 73 AND ` (W4MSI/P, 1,200 Hz, 27 Nov), `NOISE LEVEL IS JUST T`, `BACK 2 U 2 SEE I`, `CONDITIONS U R LOGGED BOTH ` (2,000 Hz, 28 Nov); 8 heartbeat replies, for example `KF0LCJ: N0NSR HEARTBEAT SNR -25`, `KI4HDU: KF5NRU HEARTBEAT SNR +05`, `VE5RJK: K8IMT HEARTBEAT SNR -11`; 1 SNR report, `AL0A: KA9GAP SNR -08`. 2 are not in the live log (13:24:30 UTC 24 Nov, Normal; 16:35:30 UTC 24 Nov, Fast); both have the frame shape of the heartbeat replies decoded in the same period. Unconfirmed.
- Deep: 12 gained, 0 lost. 4 of the Normal gains Deep already decoded without it. `CONDITIONS U R LOGGED BOTH ` is gained in Normal but not in Deep: Deep's second, smoothed fit counts 6 sync matches where the first fit counted 9, the count kept is the last one, so the candidate is not on the retry list (nor on the hint round's). That rule predates this build and is not changed.
- With no try limit: the same 17 frames.
- Wrong-frame chances (counting copy, `scorecard\live\patch_tncount.py`): Normal mode 1,890 retries, 60 results reached the CRC check, all 60 passed; Deep 1,531 retries, 57 reached it, all passed. No result failed the CRC check, so no 1 in 4,096 chances.
- Noise-only files: `noise4` (400), `noise` (96), `bnoise` (400, Fast), `cnoise` (400, Turbo): 545 retries in Normal mode, 437 in Deep, no result reached the CRC check, no frame decoded.

**Lab, 48 real-traffic sets, Normal mode:** right frames 399,167 → 399,175 (+8: `rs_crowd` +1, `rs_crowd_d` +5, `rs_crowd_dc` +2), 0 lost; wrong frames 10 → 10, the same 10. The other 45 sets decode exactly the same frames: plain random noise has no tone standing out, so the retry seldom runs.

**Other checks.**
- CI fixture recordings (`scorecard\wav0`, the 9 files the fork's check downloads): the same 36 frames; `A_2_6.wav` 839.6 Hz (`KC1GTU: AC9BA HEARTBEAT SNR -01`) now comes from this round, before the hint round that found it before: quality 0.5167 → 0.5667, inside the check's 0.30.
- The 19 project tests pass.
- Processor time, all 1,040 live periods, user seconds (two rounds):

| Build | Normal mode | Deep |
|---|---:|---:|
| `d049bdf` | 229.4, 238.2 | 506.0, 524.8 |
| New | 232.4, 239.4 | 525.8, 525.8 |

The difference is smaller than the same build's change between rounds (up to 4%).

**Not tested:** the live program with callsign hints on; the build on the VPS; Fast, Turbo and Slow lab sets in Deep.

### Whole-message matching of heartbeat replies, built and tested (2026-11-28) [S172]

Rob (2026-11-28): "now build whole-message matching". Built in `src\decoder\legacy_decoder.cpp` (`kListMinSync`, `kListMaxShare`, `kListMinRunnerUp`, the list round). Ours' own code; the acceptance rule is the one tested in section 13 [S106].

**What it does.** After the hint round, when the period has decoded at least one heartbeat reply (so ours knows a station being answered) and the engine passed a heard list:
- The list: every heartbeat reply one of the heard stations (up to 16, the last 10 minutes, from `CallsignHints`) could send to each answered station, SNR numbers 1 to 62. Each entry is encoded as a whole frame (all 174 bits).
- Every candidate that failed with 7 or more of its 21 sync tones matching is scored against every entry, on the audio the passes left, with no subtraction. Score: the share of the evidence that disagrees with the entry, from both the 1-tone and the 3-tone reading, the smaller kept.
- Accepted when the best entry's score is 0.16 or less and the runner-up's is at least 1.5 times it; then the CRC, readable-frame and different-frame-near checks. Section 13 measured this rule at 0 false matches on 50,000 replies not on the list.
- No list round in periods with no heard list or no heartbeat reply decoded: the lab sets, the CI fixtures and noise-only files have neither.

**Live audio** (offline, `scorecard\live\clip_ab.py`): all 1,040 saved periods (1,144 clips, 21 to 28 Nov). This time both builds get the heard list the live engine would pass: the stations ours decoded live in the 10 minutes before the period, newest first, at most 16 (from the VPS `live.jsonl`; 1,038 of 1,040 periods have one). Control `7ced39b` with the same lists.

| Mode | `7ced39b` frames | New build | Gained | Lost |
|---|---:|---:|---:|---:|
| Normal | 3,357 | 3,416 | 59 (+1.8%) | 0 |
| Deep | 3,450 | 3,497 | 47 (+1.4%) | 0 |

- All 59 Normal gains are heartbeat replies. 18 were decoded live by another decoder or by ours live (for example `W5SDR: KQ4DNM HEARTBEAT SNR -14`, `KF4OFI: WV8T HEARTBEAT SNR +07`, `KC1NNR: VA3OSO HEARTBEAT SNR +03`).
- The other 41 are not in the live log. Their senders were all heard live within 2 hours, except `KQ4YHA: WD4U`, sent in the period where `WD4U: KQ4YHA` was decoded. Stations that stay on one frequency land on it exactly: `KQ4MCA` 4 times at 201 to 203 Hz (heard live only at 200 to 203 Hz), `KD0MQO` 1,793.8 Hz (live 1,792 to 1,795), `KO4UXZ` 1,698.4 (1,697 to 1,700), `KC1OSZ` 1,838.5 (1,838 to 1,841), `KC0F` twice at 1,151 (1,150 to 1,151), `KI4HDU` 934.9 (935). A wrong match would land at a random candidate's frequency.
- Made-up stations: every heard station's first letter changed to Q (calls not on the air), same audio, same list sizes: 0 frames gained, 0 lost, Normal mode, 1,038 periods.
- The heard list alone (the existing hints, no list round) is worth 3,291 → 3,357 in the control.

**Other checks.**
- Lab: not run. The 48 sets hold no heartbeat reply and the lab program passes no heard list, so the list round cannot run there; the lab result is the same as `7ced39b`'s.
- CI fixture recordings (`scorecard\wav0`, 9 files): the same 36 records, byte for byte.
- The 19 project tests pass.
- Processor time, all 1,040 periods with heard lists, user plus system seconds, both builds run back to back on each period:

| Build | Normal mode | Deep |
|---|---:|---:|
| `7ced39b` | 370.6 | 740.0 |
| New | 390.0 (+5.2%) | 761.9 (+3.0%) |

The largest increase on one period: 0.14 s (Normal), 0.18 s (Deep).

**Not tested:** other message kinds (SNR reports, RR) on the list; the live program; the build on the VPS; how often the round runs per period (not counted).

### Phase-matched reading across the frame, built, tested, not kept (2026-11-28) [S173]

Rob (2026-11-28): "now build phase-matched reading". Built on `baf982b` as one more round after the tone-noise round; taken out again (diff kept in `scorecard\live\phase_round.patch`). Ours' own code; the idea from JS8Core's coherent likelihoods (`2d18cac`, MIT), whose code was read, not run.

**What it did.** Each failed candidate with 9+ sync matches, on the audio the passes left, no subtraction:
- The carrier phase fitted from the 21 sync tones: a steady turn per symbol (frequency left after ours' 0.5 Hz fit, up to 0.6 Hz searched) and a turn per tone (timing error), each sync tone weighted by its tone's noise.
- Phase check: each 7-tone sync block's own phase within 0.6 rad of the line, or 3 standard errors if larger; candidates too weak for the check skipped. The sync blocks are 36 symbols apart, so a turn of 2π/36 per symbol more or less fits them almost as well; that runner-up was tried as well when it scored 80% of the best.
- Each data tone scored with the phase known (the blocks' disagreement counted as extra noise), belief propagation, CRC and the usual checks.

**Results, all 1,040 live periods, Normal mode, heard lists as in S172, control `baf982b`:**
- First version (turn per tone searched only ±0.4 rad): 3,416 → 3,416, nothing gained. Traced: 3,227 attempts, 842 too weak for the phase check, 1,391 failed it, 2,824 decoder runs, 6 settled, all frames already decoded. The fitted turn per tone sat at the search edge (median 0.36 to 0.40): ours' time fit works on power, which hardly changes with a timing error of 2 samples, and 2 samples turn the tones 0.4 rad apart.
- Turn per tone searched over a whole turn: 3,416 → 3,417, +1 (`IU2ITE: YO4TNV HEARTBEAT SNR -12`, 468.8 Hz, 23:27:30 UTC 22 Nov; not in the live log, IU2ITE heard live at 469 Hz), 0 lost. 3,388 decoder runs, 10 settled.
- Same attempts, same gates, only the score changed (tracing copy, every candidate read by this reading alone, belief propagation only): scored with the phase, 2,283 frames; scored on power only, 2,599. **Knowing the phase decodes 316 fewer (−12%).**

**Why: the carrier phase does not hold across a frame on the live signals.** On every frame ours decoded (4,441 frames), with all 79 transmitted tones then known, a phase line was fitted through all 79 and the slow wander left over was measured (running mean over 7 symbols):

| Speed, signal per sync tone | Frames | Wander, median | After a drift curve fit | Noise alone |
|---|---:|---:|---:|---:|
| Normal, strong (10+) | 2,046 | 0.67 rad | 0.53 rad | 0.04 rad |
| Normal, 4-10 | 950 | 0.84 | 0.73 | 0.11 |
| Normal, 1-4 | 999 | 1.03 | 0.98 | 0.17 |
| Fast, strong | 145 | 0.51 | 0.37 | 0.04 |
| Turbo, strong | 5 | 0.28 | 0.19 | 0.03 |

- On strong Normal frames the wander is 13 to 17 times what noise explains; 53% still wander over 0.5 rad after a drift curve (quadratic phase) is fitted, so it is not a steady drift. Shorter frames wander less, in line with WB2FKO's report that FT8's phase holds for about 1 s on HF [S169].
- Ours' 2- and 3-symbol block readings already add tones in phase over 0.3 to 0.5 s (Normal), where the phase holds. A reading over the whole frame needs a phase that holds for 12.6 s.
- JS8Core main's coherent likelihoods decoded 8 of the 12 main-only frames alone [S167]; in that replay their whole decoder was used, so that count does not show which of its parts made the difference. Not tested further (Rob: others' code is ideas only).

**Not kept:** +1 frame on 1,040 periods. Processor time not measured. Not tried: a phase followed through the frame from the decoder's own tone decisions (decision-aided tracking).

### Live misses after S164 sorted by cause, and frames no decoder got in 639 newer clips (2026-11-29) [S174]

Rob (2026-11-29): "search the 639 clips and sort the misses". Reading and offline decodes only; nothing built.

**The frames ours missed**, 04:35 UTC 28 Nov (end of [S164]) to 00:32 UTC 29 Nov: 5,082 frames counted (the page's rule), ours (`d049bdf` live) missed 96 that another decoder got; the VPS saved a clip for all 96 (it now saves one whenever any other decoder gets a frame ours misses). Who got them: JS8Call v2.2.0 only 44, JS8Core main only 19, v3.0.3 (bug fixed) only 5, original only 2, two or more 26.

**Method** (`scorecard\live\sort_new.py`, as [S158], every decode with the heard list the live engine would pass): each frame's period cut from its clip and decoded with `d049bdf`; when it decodes: the audio after the engine's decode point zeroed, then also the period start moved by ours' live DT shift, and a start sweep of -0.15 to +0.15 s; when it does not: the fork build `baf982b`, a copy of it with the 1,400-sample subtraction window (`JS8_FLEN=1400`, `scorecard\live\patch_flen.py`), and `baf982b` in Deep.

| Cause | Frames | Example (UTC 28 Nov, frequency, level) |
|---|---:|---|
| Likely wrong frames of v2.2.0: only v2.2.0 got it, the text is no valid message, no build of ours gets it | 29 | `9M4y-U4PKVr9` (11:50:00, Slow, -26 dB, DT -2.7 s); `IJHB7ZID CK90` (07:47:30, Fast) |
| The engine decodes before the period ends | 3 | 23:04:30 `EA7HLS: @HB HEARTBEAT IM76` (DT 1.61 s) |
| The same, with the period start where the live engine put it | 5 | 19:41:30 `KM4PVB: K5GKH HEARTBEAT SNR -13` |
| Not found: decodes offline with the tail zeroed and the live start | 10 | 14:48:30 Fast `KO4EYG: WD5EED/P HEARTBEAT SNR +10` (-6 dB) and `KB8JEP: WD5EED/P` (-8 dB): of five decoders live only JS8Core main got them, and ours decoded no other Fast frame in that period |
| The fork build `baf982b` gets it | 10 | 16:21:50 Fast `KB8JEP: VA3OSO HEARTBEAT SNR -18` (-11 dB); 04:44:45 `CONDITIONS U R LOGGED BOTH ` |
| Only the 1,400-sample window gets it | 21 | 19:28:45 `KE8SNO: KB1CAD HEARTBEAT SNR +05` (-13 dB, a +10 dB frame 6 Hz away) |
| Only Deep gets it | 9 | 19:29:15 `KE8SNO: KJ4CTD HEARTBEAT SNR -09` (-9 dB; all four other decoders got it) |
| No build of ours gets it | 9 | 16:33:00 Fast `KB8JEP: WB2IKL HEARTBEAT SNR -11` (-16 dB) |

- Of the 67 that are not v2.2.0's likely wrong frames: 18 are lost on the live side (no feed correction logged inside any of them), 10 the fork build already gets, 21 need the shorter window, 9 need Deep, 9 none of ours gets.
- Window as the largest decoder cause again: [S137] 25, [S145] 18, [S158] 16, here 21. The clips lean against the 3-symbol window (a clip is saved only when ours misses), as [S134] found; the 3-symbol window's net gain there stands.
- Of the 67, Fast frames at -5 to -16 dB: 7 (two not found, three the fork build gets, one only Deep gets, 14:05:50 `KO4EYG: WA9TDD`, 6.7 s after a 6,085 ms silence correction, one none).

**Frames no decoder got** (`scorecard\live\nobody_new.py`, section 17's method [S153]): every clip with its period from 14:00 UTC 26 Nov (639 clips, copied to `scorecard\live\newclips2\`), cut into whole periods with at least 99% audio, each once: 916 Normal and 1,690 Fast periods. Decoded with a diagnostic copy of `baf982b` (heard lists as live), the original and v3.0.3; a failure counts when its outer-pass-1 fit has 14 or more of 21 sync matches, it decodes in no pass, and no frame from these three or from any of the five live decoders (live log) lies within 3 Hz and 0.3 s.

| | Normal | Fast |
|---|---:|---:|
| Periods | 916 | 1,690 |
| Frames decoded offline, any of the three | 2,330 | 318 |
| Failures, 17+ sync matches | 25 | 2 |
| Failures, 14-16 sync matches | 62 | 7 |

[S153] counted 92 failures with 17+ in 1,045 Normal periods with `149b046`.

**What they are** (`nobody_try.py`, profile copy of `baf982b`; per symbol: strongest tone, second tone and noise = median of the other 7; medians):

| Group | Count | Sync, strongest / noise | Data | Second / noise | Weakest 9-symbol stretch | Noisiest 9-symbol stretch |
|---|---:|---:|---:|---:|---:|---:|
| Decoded, 17+ sync, same periods | 144 | 21.0 dB | 22.4 dB | 5.6 dB | -5.0 dB | 3.2 dB |
| Failed, 17+ | 27 | 10.6 dB | 8.8 dB | 5.3 dB | -3.3 dB | 2.1 dB |
| Failed, 14-16 | 69 | 9.1 dB | 8.2 dB | 4.8 dB | -3.4 dB | 2.6 dB |

- Weak frames at the edge, as in [S153]: no fading or burst beyond the decoded frames', no second signal on the same tones; 10 of the 96 have a frame ours decoded within 60 Hz.
- Deep (`baf982b --deep`) gets 8 of the 96: 7 heartbeat replies between stations heard on air (`KI7LIK: KD2UWR HEARTBEAT SNR -04`, `VY1YV: KE2DMC HEARTBEAT SNR -22`, `K5GKH: N0AAS HEARTBEAT SNR +14`, `KU4B: KD2UWR HEARTBEAT SNR -13`, `KI5WTH: W7IDU HEARTBEAT SNR -20`, `WB5BNV: KE2DMC HEARTBEAT SNR +03`, `KF0DRT: VA3OSO HEARTBEAT SNR -08`) and `PSE  CONFIRM  OUR `; 4 of them have 17+ sync matches. The 1,400-sample window gets none.
- Message half read straight from the tones (raw copy, `nobody_raw.py`): 2 of 96 pass the CRC, `KU4B: K2ROG HEARTBEAT SNR +08` (27 Nov 00:09:15, 698.5 Hz) and `K4KUS: VA3OSO HEARTBEAT SNR -15` (28 Nov 23:36:45, 427.1 Hz); [S153] had 14 of 92.

**Research on the window cause** (search summaries only): a CDMA patent ties the channel-estimate averaging time to the user's fading speed (US 7,990,874); a paper on partial interference cancellation reports up to 3 dB from handling channel-estimate errors (arXiv 1111.3163); Nguyen and Le (arXiv 1912.02223) bound the leftover interference under fast fading. No source gives a rule for the smoothing length of a narrow-band subtraction like ours. WSJT-X 2.6.1 `ft8_decode.f90`: start-time refinement of the subtraction only at some depths.

**Leads from this sort** (not tested): (1) for a failed candidate next to a subtracted frame, subtract that neighbour again with the 1,400-sample window and retry (21 + 0 frames here; the idea from [S137]'s open list); (2) find which part of Deep gets the 9 missed and 8 unheard frames, and whether that part alone costs less than Deep; (3) the 18 live-side losses need the exact audio the live program got (`JS8_DUMP`).

### Neighbour re-subtraction with the 1,400-sample window, built and tested (2026-11-29) [S175]

Rob (2026-11-29): "research and build the window re-subtract". Lead (1) of [S174]. Built on `baf982b`, not committed.

**Research** (search summaries only): a short averaging window follows fading, a long one averages out noise; where the signal is strong against the noise, the shorter window gives the smaller error. One patent picks the longest window whose error stays acceptable (US 8,737,550). Another re-estimates a channel after the other users are cancelled (US 8,422,955). [S174]'s sources on averaging time and leftover interference also apply. No source gives a window length for a narrow-band subtraction like ours, so the round below was measured.

**First version, not kept:** failed candidates with 9+ sync matches, retried after their neighbours' subtraction was redone with the 1,400-sample window. Normal on 1,223 live periods (heard lists as live, `tn_out\senders2.txt`): 4,031 → 4,068 (+37), 0 lost, 4 of the 21 window misses of [S174]. Without a try limit +46, with the list round's 7+ candidates +47, 5 of 21 each. Trace (`scorecard\live\rs_why.py`): most window misses had only 2 to 8 sync matches next to the strong frame's leftover, or no candidate at all. Retrying the failed candidates cannot reach them.

**Second version:** after the passes, every subtraction is put back and done again, in the same order, with the 1,400-sample window. Candidates are then searched for again, and those within 8 tone steps of a subtracted frame are decoded, strongest first, at most 50 per period and speed, with no further subtraction. A candidate within `kLastTryNearHz` and 0.1 s of a reported frame is skipped. The audio is restored afterwards. Not at Turbo, whose window is 1,400 samples already.

| | Old build `baf982b` | Second version | Gained | Lost | Processor time |
|---|---:|---:|---:|---:|---:|
| Normal, 1,223 live periods | 4,031 | 4,120 | +89 (+2.2%) | 0 | +13.2% |
| Deep | 4,123 | 4,207 | +84 (+2.0%) | 0 | +6.6% |
| Lab `rn_crowd` (one set, wall time) | 8,924 | 8,926 | +2 | 0 | +56% (16 s → 25 s) |

Where the round's time went (timing copy `scorecard\live\patch_rsprof.py`, `rs_prof.py`; Normal, 958 periods with a subtracted frame): redoing 4,054 subtractions 35.2 s, the new candidate search 19.9 s, 14,137 tries 17.5 s. Of the round's 129 frames, 101 came within the first 10 tries and 127 within 30. The level of the strongest subtracted frame within reach of each of the 129:

| Subtracted frames at | Subtracted frames | Round's frames next to one |
|---|---:|---:|
| -20 dB or stronger | 2,969 | 128 |
| -15 dB | 2,260 | 127 |
| -10 dB | 1,632 | 123 |
| -5 dB | 1,050 | 111 |
| 0 dB | 519 | 75 |
| +5 dB | 187 | 31 |

**Third version, built (`kResubtractMinSnr` = -10 dB):** as the second, but only frames at -10 dB or stronger are put back, re-subtracted, and searched next to. A weaker frame keeps its first subtraction and drops its stored amounts.

| | Old build `baf982b` | Third version | Gained | Lost | Processor time |
|---|---:|---:|---:|---:|---:|
| Normal, 1,223 live periods | 4,031 | 4,120 | +89 (+2.2%) | 0 | +6.4% |
| Deep | 4,123 | 4,210 | +87 (+2.1%) | 0 | +3.2% |
| Fake heard list (first letter Q, 1,080 periods) | 3,888 | 3,988 | +100 | 0 | |
| Lab, 48 sets, frames right / wrong | 399,175 / 10 | 399,175 / 10 | 0 | 0 | |
| Lab `rn_crowd` (wall time) | 8,924 | 8,924 | 0 | 0 | +12% (16 s → 18 s) |
| Lab `rn_flat` (wall time, second version) | 10,256 | 10,256 | 0 | 0 | +10% (70 s → 77 s) |

- Normal: 72 of the 89 are in the live log (another decoder got them live). The other 17 read as ordinary heartbeat replies, for example `KQ4DRG: WD5EED HEARTBEAT SNR +12` (24 Nov 12:56:30, 641.6 Hz). 17 of the 21 window misses of [S174] are among the 89.
- Fake heard list: none of the 100 carries a fake (Q) callsign.
- Lab control: `tn` (`7ced39b`, 28 Nov). `baf982b` decodes the lab sets the same, since its list round needs a heard list and the lab sets have none.
- Fixtures (`scorecard\wav0`, 9 files): the same 36 frames. In `A_2_6.wav`, frame `5349737268386c2b43447155` (839.6 Hz) now comes from this round instead of the tone-noise round: time 0.500 → 0.495 s, quality 0.567 → 0.500. The fork's check (`compare_wav_results.py` against desktop `0130e04`, the workflow's tolerances) passes: 36 of 36 records, 8 of 8 allowed extras; `expected_core_only.tsv` needs no change. All 19 project tests pass.
- The new candidate search is not narrowed to the strong frames' band: its cost is mostly the spectrum FFTs, which cover the whole band anyway, and a narrower band would change its baseline fit.
- Lab time limits: `.real_dec.py`'s 21 Nov estimates are out of date; `baf982b` takes 70 s on `rn_flat` against 49 s estimated. A run of the second version with `EST_MULT=1.3` stopped 35 of 48 sets at their limits; the third version's run used `EST_MULT=2.0` and finished all 48.
- `scorecard\live\gain_check.py` paired texts by line order with `/tmp/unpack`'s output, which does not always follow the input; it printed wrong texts (not wrong counts) for some frames until it matched by frame. Fixed 2026-11-29.

### Which part of Deep gets the frames Normal misses, and what each part costs (2026-11-29) [S176]

Lead (2) of [S174]. Measured on `e63f511`; nothing built into the decoder.

**Research** (search summaries and two pages read by a fetch helper): WSJT-X 2.6.1 `ft8_decode.f90` splits its depth setting into separate parts: sync threshold (`syncmin` 1.6 at depth 1-2, 1.3 at 3), number of passes (2 or 3), the depth handed to the decoder (`ndeep`), and start-time refinement of the subtraction (`lrefinedt`, depth 3 only). An analysis of WSJT-X 3.1 improved (asahi-net.or.jp, vj5y-tkur) reports that a 2-stage setting keeps about 99.5% of the 3-stage setting's decodes, attributed to DG2YCB; it gives no time figures. So a deep setting made of parts, each worth measuring on its own, is the usual design.

**Ours' Deep, 7 parts** (test copy `scorecard\live\patch_deepparts.py`: `JS8_DP_ON` turns parts on in Normal, `JS8_DP_OFF` off in Deep; with neither set it gives `e63f511`'s fixture records exactly, in Normal and Deep): 0 a second attempt with the smoothed fit for every failed candidate (Normal smooths only when the side tones are strong); 1 reading scale 6.0 (Normal 2.83); 2 spread boldness 2.5 (Normal 1.4); 3 pass 9, the last try on the 2-tone reading; 4 pass 10 without the 10-sync rule; 5 iterative demapping in pass 11; 6 the full hint round (Normal: the safe round).

**Normal plus one part, 1,223 live periods** (heard lists as live; frames against Normal `e63f511`; processor time `clip_cpu_multi.py`, one run; targets: the 9 live misses of [S174] only Deep got, and the 8 unheard frames Deep got, `deep_targets.py`, `deep_unheard.py`):

| Normal plus | Gained | Lost | Of the 17 targets | Processor time |
|---|---:|---:|---:|---:|
| 0 smoothed second attempt | 19 | 3 | 4 | +39.8% |
| 1 reading scale 6.0 | 24 | 3 | 7 | +32.2% |
| 2 spread boldness 2.5 | 5 | 1 | 0 | not timed |
| 3 pass 9 | 7 | 0 | 3 | +1.1% |
| 4 pass 10 without the 10-sync rule | 1 | 0 | 0 | not timed |
| 5 demapping in pass 11 | 0 | 0 | 0 | not timed |
| 6 full hint round | 58 | 1 | 7 | +0.2% |
| All of Deep | 95 | 5 | 17 | +93.4% |

- Of the 9 live misses: part 1 gets 4 (`KJ4UYO: KB1CAD HEARTBEAT SNR +07`, `KU4B: KI5LEG HEARTBEAT SNR -07`, Fast `KO4EYG: WA9TDD HEARTBEAT SNR -04`, `.0.3`), part 0 gets 2 (`W9JUN: KO4EYG HEARTBEAT SNR -10`, `MY SYSTEM?`), part 3 gets 2 (`KQ4TGD: KD2UWR HEARTBEAT SNR +03`, `N0KQX: KX3DX SNR +11`), and `KE8SNO: KJ4CTD HEARTBEAT SNR -09` needs two or more parts together. Of the 8 unheard: part 6 gets 7, part 1 3, part 0 2, part 3 1.
- The two cheap parts carry wrong-frame cost measured before: part 6 adds 698 chances on 1,441 live periods (section 18, about 0.17 expected wrong frames per 6 hours, 2 accepted wrong frames with made-up stations), which is why it runs in Deep only (Rob, 2026-11-27); part 3 on 400 noise files added 32 results reaching the CRC check to the 66 of passes 8 and 10 (2026-11-19, about 1.5 times the chance of a wrong frame).
- The two parts that cost little in wrong frames cost about a third more processor time each, for under 0.6% more frames.
- Answer to the lead: no single part of Deep gets most of the 17 for little cost. Part 6 and part 3 are cheap in time but raise the wrong-frame chance; parts 0 and 1 are safe but cost +32% to +40% time.
- `scorecard\live\clip_ab.py` now takes `RESUME=1` (keep the rows already saved, decode only the rest): the 9-program run hit its 450 s limit at 1,174 of 1,223 periods, and the rest was decoded that way.

## 20. A wrong callsign-hint frame in JS8Call Plus 1.0.1: a callsign heard cannot be guessed as a different callsign, and a time check (2026-11-29) [S177]

**The report.** John N0JDS, a JS8Call Plus 1.0.1 user (decoder `149b046`), reported this row in his Callsigns list: `VA3OSO/P`, 5 minutes, -60 dB, 2031 Hz, -3470 ms. VA3OSO had been heard, but did not send /P. VA3OSO's real frames sit at about +0.22 s. The first js8core-plus fix from a user's bug report.

**Cause, from the code.**
- The user had heard VA3OSO about 10 minutes earlier. So the heard-station hint "VA3OSO to anyone" was on. That hint fixes the 28 from-callsign bits.
- It left the two "/P" flags free (payload bit 64 = from, bit 65 = to; extra byte bits 7 and 6, `varicode_frames.cpp`). `CallsignHints` dropped "/P" when it stored a station.
- The CRC passed by chance (1 in 4,096 per CRC-checked try). Nothing checked the level or the time.
- -60 dB is the floor of the level scale: no signal on the decoded tones. -3.47 s is possible only at Fast (earliest candidate time about -3.55 s).

**The callsign fix** (Rob's rule): a callsign heard cannot be guessed as a different callsign. VA3OSO heard is never guessed as VA3OSO/P, and VA3OSO/QRP heard is guessed only as VA3OSO/QRP.

**Built** (on `e63f511`):
- `CallsignHints` keeps the "/P" flag for the own callsign and each heard station (`kHintPortable`, bit 28 of the packed callsign).
- It also keeps each heard station's last time offset, less the clock correction (drift) that frame was captured with. `fill` hands the decoder the time expected at this decode's correction (`DecodeState::hint_heard_dt`).
- The callsign hints fix bits 64 and 65 to the station's "/P" state. The list round's frames use the sender's "/P" state.
- Time check `kHintMaxTimeMove` = 0.5 s (Rob's choice, 2026-11-29). It covers the callsign hints, the answered-station hints and the list round. It applies only when the decoded sender is a heard station with a known time. Plain decodes are never checked.
- Drift direction, checked in two places:
  - JS8Call Plus `JS8_Mode\Detector.cpp` line 118 places the audio by the drifted clock.
  - `src\engine\clock_math.hpp` `suggested_drift_ms` sets the new drift to the old one minus the observed offset.
  - So a frame's time moves +1 s for each +1,000 ms of drift.
- `tools\wav_decode_test.cpp`: `--hint-heard CALL[@dt]`, and "/P" is kept. `tools\callsign_hints_test.cpp`: checks for the "/P" flags, the stored times, the drift, and the check itself (a sender expected 2 s off: 9 of 16 decoded, the same as without hints; on time: 14 of 16).

**Live clips** (1,223 periods). Control `e63f511`. Heard lists as live, each station with its last live time (`scorecard\live\tn_out\senders_dt.txt`).

| Version | Mode | Frames | Lost | Gained |
|---|---|---|---:|---:|
| Callsign fix only | Normal | 4,120 → 4,122 | 1 (wrong) | 3 |
| Callsign fix and time check | Normal | 4,120 → 4,119 | 4 (3 real, 1 wrong) | 3 |
| Callsign fix and time check | Deep | 4,210 → 4,208 | 4 (3 real, 1 wrong) | 2 |

- **Wrong frame removed by the callsign fix:** `KD2UWR/P: YF7JYE/P HEARTBEAT SNR -24`, -32 dB, 26 Nov 21:35:15. It is in no live log, and KD2UWR was heard without "/P".
- **Real frames lost to the time check** (all three were decoded live):
  - `KK7BEE: KN6NW HEARTBEAT SNR -03` (-0.27 s, expected +0.25 s) and `NT5DF: KN6NW HEARTBEAT SNR -10` (-0.33 s, expected +0.24 s), both 24 Nov 14:53:00.
  - In that period every station live moved about -0.6 s together (WB7TSQ too), so the move was at the receiving side, not at the senders.
  - `N9XGJ: KA7APL HEARTBEAT SNR -07` (+0.41 s, expected +0.91 s): it moved alone. The other four stations in that period were within 0.03 s of their times.
- **Gained:**
  - `WD4U: WA9TDD HEARTBEAT SNR -16` (-13 dB, decoded live by ours).
  - `KE8SNO: KB1CAD HEARTBEAT SNR +05` (-14 dB) and, in Normal only, `KQ4DRG: KG4UHM HEARTBEAT SNR -15` (-25 dB). Neither is in the live log.
  - The cause of the gains was not checked.
- **The known wrong frames:**
  - The user's `VA3OSO/P` moved -3.69 s from his time.
  - The live log's two (section 18 era, build `d049bdf`): `WD4U: B74YI HEARTBEAT SNR +28` at +2.49 s against WD4U's +0.26 s (2.23 s), and `W0WLY: RK1TZK/P HEARTBEAT SNR +29` at -2.97 s against +0.26 s (3.23 s).
  - The time check stops all three. The fourth, `KD2UWR/P`, is stopped by the callsign fix. Those two live periods are not among the saved clips, so they were checked by time only, not decoded again.
- **Made-up heard list** (each real sender copied with a Q prefix, with its time; Deep):
  - `e63f511`: 1 wrong frame, `QQ4TGD: 081OKZ SNR?` at +0.79 s against +0.21 s. The time check stops it.
  - New build: 1 wrong frame, `QB4KGB: VZ5LYW YES` at +0.76 s against +0.56 s. It is inside 0.5 s, and `e63f511` did not make it.
  - Both sit on a real station's signal whose callsign differs from the made-up one only in the first letter.
- **Noise only** (1,600 files, every speed, Deep, own N0OWN and 16 made-up stations): 0 wrong frames with times and without.
- **Processor time** (`clip_cpu_multi.py`, one run each): Normal 502.6 → 505.8 s (+0.6%), Deep 1,004.5 → 1,010.8 s (+0.6%).
- **Other checks:**
  - Fixtures: same 36 frames, CI compare check passes (36 of 36, 8 of 8 extras).
  - 19 tests pass.
  - The 48 lab sets were not run: `.real_dec.py` passes no hints, and every changed line is behind a heard list or an own callsign.

**Tried, not kept: a same-period shift.** The idea: move the check by the median move of the heard stations decoded without a hint in the same period, to cover a receiving-side move like 24 Nov 14:53. It failed for two reasons:
- In 24 Nov 14:53 no heard station decoded without a hint offline before the hint tries, so there was nothing to measure the shift from. Both frames were still lost.
- In 26 Nov 00:17 one station (WB5BNV) moved 1.46 s on its own. That one station set the shift and pushed out a good frame (`WB7TSQ: K9EAJ HEARTBEAT SNR +05`, 0.06 s from its time).
- It saved N9XGJ by 0.03 s.

**JS8Call Plus** (`E:\new-w3bguru-websites\js8call-plus`):
- The same change went onto its `vendor\js8core-plus` copy of `149b046`, without the list round, which `149b046` does not have.
- `JS8_Mode\JS8.cpp` sets `drift_ms_at_capture` from `DriftingDateTime::drift()` for each decode and passes it to `note`.
- Built for Windows with `E:\new-w3bguru-websites\js8call-plus-build\build.ps1 -Step build`: 54 s, no new warnings. The program was not started and not tested on air.

**Changed to 1 s (Rob, 2026-11-29).** The 3 real frames lost at 0.5 s had moved 0.50 to 0.57 s. Real station moves over 1 s were 37 of 19,356 (0.19%); over 0.5 s, 99 (0.51%). The known wrong frames were 2.2 s to 3.7 s off.

| `kHintMaxTimeMove` 1.0 s, against `e63f511` | Frames | Real lost | Wrong removed | Gained |
|---|---|---:|---:|---:|
| Normal | 4,120 → 4,122 | 0 | 1 | 3 |
| Deep | 4,210 → 4,211 | 0 | 1 | 2 |

- Lost and gained are the same frames as the callsign fix alone: the wrong `KD2UWR/P: YF7JYE/P` removed; `WD4U: WA9TDD`, `KE8SNO: KB1CAD` and (Normal) `KQ4DRG: KG4UHM` gained.
- All 4 known wrong hint frames are still stopped.
- Made-up heard list, Deep: 2 wrong frames, against 1 for `e63f511` and 1 at 0.5 s.
  - `QQ4TGD: 081OKZ SNR?` (0.58 s off its station) now passes.
  - `QB4KGB: VZ5LYW YES` (0.20 s off) passed at 0.5 s too.
- How much junk the check catches, if junk landed anywhere in the time range with equal chance (not measured): about 60% at Normal and 72% at Fast, against 80% and 86% at 0.5 s.
- 19 tests pass. Fixtures pass (36 of 36). Processor time was not measured again: only the limit changed.
- JS8Call Plus rebuilt with 1.0 s in its vendor copy: 62 s. The warnings were all in files not changed here (`FrequencyLineEdit.cpp`, `Configuration.cpp`). Not started.

### Heard stroked callsigns guessed exactly as heard (Rob, 2026-11-29)

**Rob's rule.** A heard callsign is guessed only exactly as heard, with any stroke it carried ("VA3OSO/QRP heard can be guessed at as VA3OSO/QRP"). A guess never adds, drops or changes a stroke.

**What was missing.** Stroked callsigns other than "/P" (such as `N3VDY/QRP`, `VK4/KD6XU`) were never guessed. In a directed frame such a caller's slot holds the placeholder `<....>` (`varicode_frames.cpp` line 383). The full text travels as 50-bit text (`pack_alphanumeric50`) in a heartbeat or CQ frame (type 0) or an identity frame (type 1). `CallsignHints::note` skipped them.

**Built:**
- `CallsignHints::note` keeps the 50-bit text of a stroked callsign from type 0 and type 1 frames, with its time (less drift), in its own list of up to 16. Type 2 frames carry the to-call, so they are not kept. `fill` hands them over as `DecodeState::hint_heard_texts` and `hint_heard_text_dt`.
- `build_hints` adds one hint per heard stroked callsign: type bits 0 and 1 fixed at 0 (bit 2 free, so heartbeat/CQ or identity), the 50 text bits exactly as heard, data flag clear, first-frame flag set.
- The 1 s time check covers these frames too (`sender_time_ok`, by the 50-bit text).
- The number-field rule in `keeps_hint` now applies to directed frames only.
- `tools\wav_decode_test.cpp --hint-heard` takes stroked callsigns. `tools\callsign_hints_test.cpp`: storing (types 0 and 1 kept, type 2 not, text exactly as received, time kept) and decoding (a weak `N3VDY/QRP` heartbeat: 8 of 16 without hints, 14 of 16 with its text hint, 8 when expected 2 s off, 0 wrong frames).

**Results**, against the 1 s build:

| Check | Result |
|---|---|
| Live clips, 1,223 periods, Normal | 4,122 → 4,122 frames |
| Live clips, Deep | 4,211 → 4,211 frames |
| Periods with a stroked heard callsign | 20 of 1,223 |
| Made-up heard list, Deep | the same 2 wrong frames as the 1 s build |
| 16 made-up stroked callsigns heard every period, Deep | 0 wrong of 4,124 frames |
| Noise only, 1,600 files, 16 made-up stroked callsigns | 0 wrong, with times and without |
| Processor time, real heard lists, Normal | 489.3 → 490.8 s (+0.3%) |
| Processor time, 16 stroked callsigns every period, Normal | 360.6 → 518.6 s (+43.8%) |
| Processor time, 16 stroked callsigns every period, Deep | 697.1 → 973.3 s (+39.6%) |
| Tests | 19 pass; fixtures 36 of 36 |

- Stroked callsigns in the live log (two overlapping logs): `KG4UHM/6` 528 rows, `VK4/KD6XU` 122, `N3VDY/QRP` 84, `OZ/DK4NX` 48, `N3CHX/P1` 22, `KJ4MZ/P2` 16.
- The worst case (16 stroked stations heard in the last 10 minutes) is far from the live lists, where few periods have even one.

**JS8Call Plus.** The same change went onto `vendor\js8core-plus` (`decoder_state.hpp`, `callsign_hints.hpp` copied; three edits to `legacy_decoder.cpp`). Built with `build.ps1 -Step build`: 38 s, no warnings. Not started.

**Found, not changed.** `CallsignHints::note` takes the plain callsign of a type 2 frame (CompoundDirected) as a heard sender, but that slot holds the to-station. This was there before these changes.

**Fork checks after the push of `62168de`.** "JS8Core versus desktop decoder" passed. "JS8Core native regression tests" passed in Release but failed in Debug: two tests went over the 180 s per-test limit (`ctest --timeout 180`, `.github\workflows\ci.yml`). No test failed on its results.

| Test | GitHub Release, `baf982b` | GitHub Release, `62168de` | GitHub Debug, `baf982b` | Test machine Debug, `62168de` | Cause |
|---|---:|---:|---:|---:|---|
| `js8core-callsign-hints` | 4.57 s | 26.17 s | 65 s | 318 s | The new time-check and stroked-call tests: 172 decodes, against 44 before |
| `js8core-decoder-roundtrip` | 4.97 s | 9.65 s | 90 s | 173 s | The re-subtraction of `e63f511` (test machine Release: 6.6 s before, 8.9 s after; this change adds nothing) |

- In Release the test machine runs at about GitHub's speed: callsign-hints took 26.4 s there, against 26.17 s on GitHub. In Debug GitHub is slower (below).
- Limit 400 s (Rob, 2026-11-30, `472bfac`): still failed in Debug. decoder-roundtrip passed in 202.68 s (test machine 173 s); callsign-hints was stopped at 400 s (test machine 318 s).
- Limit 900 s (Rob, 2026-11-30): 2.8 times the test machine's 318 s; the Debug job stays under its 30-minute limit. The JS8Call-improved team's copy of `ci.yml` still says 180 s.
- At 900 s (`dde5155`) both checks passed. GitHub Debug: callsign-hints 261.96 s, decoder-roundtrip 116.60 s. The run before (`472bfac`) took 202.68 s for roundtrip and over 400 s for callsign-hints: the same code ran 1.5 to 1.7 times slower there. GitHub's Debug speed changes that much from run to run.

**Live VPS on `62168de` since 17:24:43 UTC 2026-11-30** (Rob: "put 62168de on the vps"), no count reset: the scoreboard's counts since 16:02:24 UTC 2026-11-27 now mix `3b929d4`, `d049bdf` and `62168de`.
- **Why now.** A count of the VPS log (16:02 UTC 27 Nov to 17:13 UTC 30 Nov, 19,132 frames) found 2 wrong frames only `d049bdf` decoded, both of the kind this change stops: `VY1YV/P: 8C6 LX SNR -20` (29 Nov 06:05:00, Fast, -60 dB, DT +3.46 s; VY1YV is heard without "/P") and `W0WLY: RK1TZK/P HEARTBEAT SNR +29` (28 Nov 13:56:30, Fast, -60 dB, DT -2.97 s). Neither was replayed through `62168de`.
- **Built** in `js8live`: `/src/ours_62168de` = `/src/ours_d049bdf` with the four files `62168de` changed (`decoder_state.hpp`, `legacy_decoder.cpp`, `callsign_hints.hpp`, `engine.cpp`) from the commit, then the `JS8_NOHINTS` test switch re-added to `engine.cpp`; checked equal to `git archive 62168de` apart from that switch. Library `/tmp/b_ours_62168de` (Release), program `/opt/js8live_ours_62168de` (`g++ -std=c++20 -O2`; the same command rebuilds `d049bdf`'s live program byte for byte). 52 s, no warnings. sha256 `c99ea795...561b`.
- **Clip check** (`scorecard\live\replayclip.py`, real speed, the newest 5 Normal, 2 Fast and 1 Turbo clips of `scorecard\live\vps_clips\`, 68 s): `d049bdf` 5 frames, `62168de` 11; 0 lost. Gained: `SUBSPACE MODE.`, `ODD.`, `KF5NRU: KK6DZB SNR -18`, `KF5NRU: KK6DZB RR`, `WX? EM88MR 2`, `HAVE TO LOOK AGAIN.`. The Turbo `FAR TO MUCH. SO I` moved 2,051.0 → 2,051.5 Hz. The test machine `js8live` stopped (exit 137) during the first try of this check, at 17:22:19 UTC; cause not found; it was started again and the check re-run.
- **On the VPS:** old program `bin/js8live_ours.bak-d049bdf`, page `index.html.bak-62168de`; page label "(d049bdf)" → "(62168de)" in 2 places. After the restart all 13 decoder programs ran; js8core-plus `62168de` decoded `KF8DEU:` (Slow, 17:25:00) with the release and main. Page checked in the built-in browser: "js8core-plus (62168de)".

## 21. Live misses, 00:38 UTC 29 Nov to 13:38 UTC 30 Nov, sorted by cause (2026-11-30) [S179]

Rob (2026-11-30): "collect the missed frames". The 206 clips the VPS saved since the last copy ([S174]) were copied to `scorecard\live\newclips3\`, with `live.jsonl` and the feed-correction log. Same method as [S174] (`scorecard\live\sort_new3.py`), with one change: the "fork build" step uses js8core-plus `62168de` (`/tmp/b_sc`) in place of `baf982b`. The "1,400-sample window" step is still the `baf982b` copy with `JS8_FLEN=1400`.

**Counts.** In that time 10,591 frames counted (the page's rule); js8core-plus `d049bdf` (live on the VPS) got 10,385 and missed 206. The VPS saved a clip for all 206. Who got them: JS8Call v2.2.0 only 112, JS8Core main only 21, v3.0.3 (bug fixed) only 11, original only 6, two or more 56.

| Cause | Frames | Example (UTC, speed, level) |
|---|---:|---|
| Likely wrong frames of v2.2.0: only v2.2.0 got it, no js8core-plus build gets it, and nothing confirms it (callsigns in no other frame; text with no frame of the same message beside it) | 53 | `aERsV9BcX4t9` (29 Nov 02:18:30, Slow, -26 dB); `HUY/8NU/567: @ALLCALL CQ OQ16` (30 Nov 02:19:20, Fast) |
| The engine decodes before the period ends | 6 | `HELLO FROM MARVIN` (29 Nov 15:53:20, Fast, -7 dB) |
| The same, with the period start where the live engine put it | 8 | Five `K4KUS` heartbeat replies, 30 Nov 01:02:15 to 01:24:15, -5 to -1 dB, DT +2.54 s, only v3.0.3 got them |
| Not found: decodes offline with the tail zeroed and the live start | 36 | `W0WLY: KG0ABO HEARTBEAT SNR -12` (29 Nov 22:33:30, Normal, +1 dB, original, main and v2.2.0 got it) |
| js8core-plus `62168de` gets it | 51 | `KB8JEP: KO4EYG HEARTBEAT SNR -15` (29 Nov 20:28:00, Fast, +5 dB); `AGREED. EFFICIENCY IS TH` (29 Nov 18:47:20, Fast, +3 dB) |
| Only the 1,400-sample window gets it | 5 | `N3MEL: KE2DMC HEARTBEAT SNR -21` (29 Nov 09:10:15, -12 dB) |
| Only Deep gets it | 11 | `KD8NOA: KN4LEX SNR -23` (29 Nov 13:54:30, -7 dB) |
| No js8core-plus build gets it, confirmed real, only v2.2.0 got it | 16 | `ABLE TO STAY ON TH` (29 Nov 18:48:15, Normal, +4 dB, between frames of the same message js8core-plus `d049bdf` got live); `KO4EYG: VA3OSO HEARTBEAT SNR -04` (29 Nov 18:06:50, Fast, -9 dB) |
| No js8core-plus build gets it, another decoder got it | 20 | `KD2UWR: @HB HEARTBEAT FN30` (29 Nov 22:01:15, -3 dB, original, main and v2.2.0 got it) |

- Of the 153 that are not v2.2.0's likely wrong frames: 50 are lost on the live side, 51 js8core-plus `62168de` already gets, 5 need the 1,400-sample window, 11 need Deep, 36 no js8core-plus build gets.
- The 1,400-sample window, the largest decoder cause in every earlier sort ([S174] 21), is down to 5: js8core-plus `62168de` re-subtracts frames at -10 dB or stronger with it ([S175]), and gets most of those.
- "Confirmed real" (v2.2.0 only): 11 callsign frames whose callsigns appear in other frames of the log (`KR4NRV: KD2UWR HEARTBEAT SNR -17`, `KQ4EEJ: KD0MQO HEARTBEAT SNR -15` at -9 dB), and 5 text frames with frames of the same message on the same frequency 15 or 30 s away (`UR SIG LOOKS VERY`, `ALWAYS IS. ; )` at +5 dB Fast, `ABLE TO STAY ON TH` at +4 dB, `STILL TRYING TO FIGURE`, `. HOPE WE CAN`). None has another decoded frame within 60 Hz in its period. Why js8core-plus `62168de` misses frames at +4 and +5 dB with nothing near them: next part [S180].
- The 8 start-shift frames include the five `K4KUS` frames at DT +2.54 s: offline the live build gets them at the true period start, not after the live engine's +0.05 to +0.08 s shift (start sweep `YYYY...`: lost from +0.05 s).
- The live-side "not found" group is 36, against 10 in [S174]; they are spread over the whole time, not in one stretch.

### Strong frames no js8core-plus build decodes: a wrong-time neighbour clears the real candidate (2026-11-30) [S180]

The 9 frames of section 21 at -11 dB or stronger that no js8core-plus build decodes, traced (diagnostic copies of `baf982b` and `62168de`, `scorecard\live\patch_diag2.py`) and their audio searched for the sync pattern:

| Frame (UTC 29-30 Nov) | Level | Sync tones found in the audio | What js8core-plus `62168de` does |
|---|---:|---:|---|
| `KQ4EEJ: KD0MQO HEARTBEAT SNR -15` (23:24:30, Normal, 802 Hz) | -9 dB | 21 of 21 | no candidate at its time: bin 806.25 Hz scores 150.6 at -0.62 s and clears bin 803.12 Hz, which scores 37.2 at the right time |
| `ALWAYS IS. ; )` (18:28:20, Fast, 1670 Hz) | +5 dB | 17 of 21 | no candidate at its time: bin 1665 Hz scores 29.6 at +2.875 s and clears bin 1670 Hz, which scores 26.7 at the right time |
| `KO4EYG: VA3OSO HEARTBEAT SNR -04` (18:06:50, Fast) | -9 dB | 18 of 21 | found, fit 18 sync matches, decode fails |
| `ABLE TO STAY ON TH` (18:48:15, Normal) | +4 dB | 10 of 21 | found, 11 sync matches, fails: the audio itself carries a broken sync |
| `KO4EYG: W7LPN HEARTBEAT SNR -14` (Fast) | -6 dB | 14 of 21 | not found |
| `KB8JEP: KB1CAD HEARTBEAT SNR -16` (Fast) | -10 dB | 7 of 21 | not found |
| `KD2UWR: @HB HEARTBEAT FN30`, `KE8SNO: KJ4HQS YES`, `-03 (20M)` | -3 to -11 dB | - | another frame on the same frequency and time decodes (+15 to +18 dB); these stay under it |

**Cause of the first two.** `find_candidates` (`src\decoder\legacy_decoder.cpp`) takes the best start time of each frequency bin, then goes down the list by score and clears every bin within `az` Hz (4 Hz Normal, 8 Hz Fast) of each candidate it takes, whatever that bin's own best start time is. A neighbouring bin whose best score is at a wrong time (a sidelobe of the same strong signal, or something else) can outscore the real frame's bin and clear it. JS8Call v2.2.0's `syncjs8.f90` clears by frequency only too, with the same widths (read, not tested).

**Tested** (copy of `62168de` in the test machine only, not in the repository): a neighbour bin is cleared only when its best start time is within 1 symbol (`kSecondStartMinSteps` steps) of the candidate taken. All 1,420 saved live periods (`vclips`, `vps_clips`, `newclips`, `newclips2`, `newclips3`), heard lists as live with times:

| Mode | js8core-plus `62168de` | Test copy | Gained | Lost | Gained frames in the live log (another decoder got them) | Processor time |
|---|---:|---:|---:|---:|---:|---:|
| Normal | 4,819 | 4,843 | 26 | 2 | 16 of 26 | 794.7 s → 826.8 s (+4.0%) |
| Deep | 4,924 | 4,948 | 25 | 1 | 16 of 25 | 1,516.9 s → 1,610.2 s (+6.2%) |

- Gained include both traced frames (`ALWAYS IS. ; )`, `KQ4EEJ: KD0MQO HEARTBEAT SNR -15`), `KR4NRV: KD2UWR HEARTBEAT SNR -17` (only v2.2.0 got it live) and `KI5WTH: K8IMT HEARTBEAT SNR -22` (four decoders got it live). The 10 gained frames not in the live log are heartbeat replies between stations heard elsewhere in the log (example: `KE8SNO: VA3OSO HEARTBEAT SNR -05`, -7 dB); one of them is at -31 dB (`WA4KDN: WD4U HEARTBEAT SNR +06`).
- Lost: `WD4U: WW8O ACK` (30 Nov 13:13:15, -4 dB, JS8Core main got it live). Both builds find it with 20 sync matches and fail the first decode; `62168de` gets it in a later try started 0.13 Hz away, from the second-start candidate the new rule no longer takes. Normal also loses `KU4B: KI5ZLP HEARTBEAT SNR +02` (-22 dB, not in the live log).
- Noise only (1,600 files, every speed, Deep, own N0OWN and 16 made-up heard stations, with and without times): 0 wrong frames with either build.
- Not run: the made-up heard list check, the 48 lab sets, the fixtures.

**Built into js8core-plus (2026-11-30, Rob: "build it"; not committed) [S181].** `src\decoder\legacy_decoder.cpp` `find_candidates`: a neighbour bin within `az` Hz is cleared only when its best start time is within one symbol (`kSecondStartMinSteps * Mode::step_seconds`) of the candidate taken. Same rule as the test copy above (compared line by line). Built in the test machine (`/tmp/b_nk`, no warnings).

- Unit tests: 19 of 19 pass (callsign-hints 29.08 s, decoder-roundtrip 9.63 s).
- The 9 reference fixtures (`scorecard\wav0`, the files the CI checks): same 36 frames as js8core-plus `62168de`; one frame's frequency moves 0.125 Hz (`A_2_1.wav`, 556.75 to 556.875 Hz; the CI comparison allows 3 Hz).
- Made-up heard list (`tn_out\senders_fake2_dt.txt`, 1,223 periods, Deep, times on): js8core-plus `62168de` 4,126 frames, 2 name a made-up station; this build 4,135 frames, the same 2 (`3XQ4TGD: 081OKZ SNR?`, `3XB4KGB: VZ5LYW YES`, both known before).
- The 48 lab sets (real-style traffic, `scorecard\r[nfts]_*`, 700 messages per speed at -6 to -27 dB, plain, fading, crowded, with drift and clock offsets; Normal decoding, no heard lists). js8core-plus `62168de` changes only hint code, so its lab result is the saved `e63f511` run (`real_out\*.rs3.tsv`). Percent ± 95% range:

| Speed | Frames sent | js8core-plus `62168de` frames | This build frames | Change | Gained | Lost | Wrong `62168de` | Wrong this build | Whole messages sent | `62168de` messages | This build messages | Change |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Normal | 179,264 | 110,701 (61.75% ±0.22) | 110,753 (61.78% ±0.22) | +52 (+0.05%) | 71 | 19 | 3 | 3 | 67,200 | 39,805 (59.23% ±0.37) | 39,822 (59.26% ±0.37) | +17 (+0.04%) |
| Fast | 179,936 | 97,581 (54.23% ±0.23) | 97,775 (54.34% ±0.23) | +194 (+0.20%) | 219 | 25 | 1 | 1 | 67,200 | 34,479 (51.31% ±0.38) | 34,592 (51.48% ±0.38) | +113 (+0.33%) |
| Turbo | 181,728 | 73,665 (40.54% ±0.23) | 74,093 (40.77% ±0.23) | +428 (+0.58%) | 501 | 73 | 1 | 1 | 67,200 | 24,977 (37.17% ±0.37) | 25,195 (37.49% ±0.37) | +218 (+0.87%) |
| Slow | 177,952 | 117,228 (65.88% ±0.22) | 117,312 (65.92% ±0.22) | +84 (+0.07%) | 107 | 23 | 5 | 5 | 67,200 | 41,507 (61.77% ±0.37) | 41,543 (61.82% ±0.37) | +36 (+0.09%) |
| Total | 718,880 | 399,175 (55.53% ±0.11) | 399,933 (55.63% ±0.11) | +758 (+0.19%) | 898 | 140 | 10 | 10 | 268,800 | 140,768 (52.37% ±0.19) | 141,152 (52.51% ±0.19) | +384 (+0.27%) |

- No new wrong frame on any lab set (the 10 wrong are the same frames in both).
- Lab times not measured: another container on the PC (`ft8score`, not part of this work) used about 12 cores during the run; 8 sets went 10-15% over the limit at `EST_MULT=2.0` and were re-run at `EST_MULT=3.5` (all finished). The processor-time figures are the ones above from the live periods (+4.0% Normal, +6.2% Deep).

## 22. The "not found on the live side" misses: a 1 ms start shift decides them (2026-11-30) [S182]

Rob (2026-11-30): "work on the vps side losses". Section 21 put 50 of the 153 misses on the live side; the largest part, 36 "not found", decode offline from the saved clip with js8core-plus `d049bdf` (the build live then), with the tail cut where the live engine decodes and the live start shift, but not live.

**Not the heard list.** Decoded offline with no heard list, 31 of the 36 still decode (`scorecard\live\nf_hint.py`).

**Not the VPS.** The live program itself (`/opt/js8live_ours_d049bdf`), fed each saved clip at real speed on the PC (`replayclip.py`, `nf_replay.py`), got 16 of the 36; a second replay of 4 missed clips got 3 of them. The result changes from run to run.

**Cause: where the period starts, to the millisecond.** A copy of the live program that saves each decode window (`patch_wdump.py`, `/opt/js8live_wd`, test machine only) replayed the period 29 Nov 23:00:45 twice at once: the two windows held the same audio moved by 12 samples (1 ms). Decoded offline, one gives 11 frames including `KQ4DRG: KN4ZXF HEARTBEAT SNR -08` and `KB1MCT: KN4ZXF HEARTBEAT SNR -08`, the other 9 without them. The live engine's period start moves by a few ms with how the audio blocks arrive, so these frames come and go.

Each of the 36 periods decoded offline with the start moved 0 to 39 ms in 1 ms steps (`nf_shift.py`, js8core-plus `d049bdf`, heard lists as live): only 5 of the 36 frames decode at every shift; the average is 25.2 of 40 shifts, and the pattern repeats every 5 ms (example `KQ4DRG: KN4ZXF HEARTBEAT SNR -08`: decoded at 0, 5, 10 ... ms only). 5 ms is one downsampled sample (60 samples: Normal and Fast read 1,920 and 1,200 samples per tone as 32 and 20). Of all 182 frames seen in these periods, 45 depend on the shift. On the lab set `rn_crowd` (288 files, 14,240 frames sent), js8core-plus `e515ba6` gets 8,916 to 8,935 frames at shifts of 0 to 4 ms; 235 frames decode at some shifts only (`scorecard\.phase_lab.py`).

**Why.** The fit finds a frame's start on the downsampled grid (`attempt_decode`, `fit`): to the nearest 5 ms. The decoded frame is then subtracted from the audio at that time (`subtract_reference`), up to 2.5 ms off at each of its 79 tone changes; a strong frame leaves part of itself behind, over the weaker frames near it.

**Tested** (copy of js8core-plus `e515ba6`, test machine only, `scorecard\.patch_subref.py`, switch `JS8_SUBREF=1`): before subtracting, the start is searched to the nearest sample within about half a downsampled sample of the fit (sum over the 79 symbols of |audio x reference|^2, coarse then fine; 24 tries in Normal). The reported time (DT) is unchanged.

| Check | js8core-plus `e515ba6` | Test copy |
|---|---:|---:|
| The 36 periods, 40 shifts: missed frames decoded at every shift | 5 of 36 (`d049bdf`) | 29 of 36 |
| Same: average shifts decoded per missed frame | 25.2 of 40 (`d049bdf`) | 37.5 of 40 |
| Same: frames that depend on the shift, of all frames seen | 45 of 182 (`d049bdf`) | 18 of 190 |
| All 1,420 saved live periods, Normal, heard lists as live (each frame counted once per period) | 4,843 | 4,915 (+72, +1.49%): 87 gained, 15 lost |
| Same, Deep | 4,948 | 5,028 (+80, +1.62%): 93 gained, 13 lost |
| 48 lab sets, frames right (718,880 sent) | 399,933 | 399,933 (315 gained, 315 lost) |
| 48 lab sets, whole messages (268,800 sent) | 141,152 | 141,146 |
| 48 lab sets, wrong frames | 10 | 10 |
| Noise only (1,600 files, every speed, Deep, made-up heard list with and without times) | 0 wrong | 0 wrong |
| Made-up heard list (1,223 periods, Deep, times on) | 4,135 frames, 2 name a made-up station | 4,187 frames, 0 |
| Processor time, 1,420 live periods, Normal | 612.8 s | 627.1 s (+2.3%) |
| Same, Deep | 1,204.7 s | 1,215.0 s (+0.9%) |

- All gains and losses on the live periods are Normal (the clips are mostly Normal: 4,556 of the 4,860 frames listed). 33 of the 87 gained frames are in the live log (another decoder got them); the others are mostly heartbeat replies between stations heard in the log (example `KQ4DNM: KD2UWR HEARTBEAT SNR -14`, 24 Nov 15:02:45, -7 dB). Three gained frames copy the end of a real frame on another frequency in the same period (`K8JOK: KJ4HQS YES` beside `KE8SNO: KJ4HQS YES`; `KF0LCJ: KF5NRU NO` beside `AE0YH: KF5NRU NO`; `-04 (42M)` beside `-03 (20M)`): js8core-plus `e515ba6` also decodes the first two at 2 of 5 shifts, with and without the heard list; read as two stations auto-answering one group question.
- The lab sets show no gain: their frames are at -6 to -27 dB; the live band has stations at +10 to +20 dB, whose leftovers after subtraction are what hide weaker frames (reading, not tested).
- Lab-set times not measured: another container on the PC (`ft8score`, not part of this work) used about 12 cores; all 48 sets finished at `EST_MULT=3.5`.
- Also tried and not kept (`.patch_frac.py`, `JS8_FRAC=1`, on top of the above): the frame's own reading moved 1/3 of a downsampled sample earlier or later, best sync kept. 1,420 live periods Normal: +31 / -23 frames against the test copy; Fast -1. Two Fast frames (`YV KK7TXC`, `? EM88 EM66 +5`) still follow the 5 ms pattern with both; cause not found.
- The other live-side misses of section 21 (6 the engine decodes before the period ends, 8 with the live start where the engine put it, `K4KUS` DT +2.54 s) were not part of this.

**Built into js8core-plus (2026-11-30, Rob: "build it"; not committed) [S183].** `src\decoder\legacy_decoder.cpp`: new `refine_start` (the search above, no switch), used where a decoded frame is subtracted and recorded for re-subtraction; the reported time is unchanged. Built in the test machine (`/tmp/b_xs`, no warnings).

- Unit tests: 19 of 19 pass.
- The 9 reference fixtures (`scorecard\wav0`): same 36 frames as js8core-plus `e515ba6`; two frames of `A_2_6.wav` move 5 ms (DT 0.135 to 0.130 s, 0.495 to 0.500 s) and their quality changes (0.833 to 0.900, 0.500 to 0.583); the CI comparison allows 0.15 s and 0.30. The count checks pass (exit 0, Normal and Slow).
- All 1,420 saved live periods, Normal: the same frames as the test copy in every period (`scorecard\live\tn_out\xs_all.jsonl`), so the checks above stand for this build.
- Counting note: the totals first written for the test copy (4,860 to 4,931, +71, +1.46%; Deep 4,965 to 5,045) counted a frame twice when it was decoded twice in one period; the table now counts each once.

**Live VPS on `f28d30c` since 21:18:42 UTC 2026-11-30, counts reset** (Rob: "update the vps and reset the stats"): reset line in `results/live.jsonl` at 21:18:42 UTC; the scoreboard counts from 21:18 UTC 30 Nov (earlier frames stay in the file). Brings `e515ba6` (a wrong-time neighbour no longer clears a real frame) and `f28d30c` (decoded frames subtracted at the nearest sample) live; only `src\decoder\legacy_decoder.cpp` differs from `62168de`.
- Built in `js8live` after both fork CI checks on `f28d30c` passed: `/src/ours_f28d30c` = `/src/ours_62168de` with `legacy_decoder.cpp` from the commit; checked equal to the working tree at `f28d30c` apart from the `JS8_NOHINTS` test switch in `engine.cpp`. Library `/tmp/b_ours_f28d30c`, program `/opt/js8live_ours_f28d30c` (`g++ -std=c++20 -O2 -pthread`, the same command rebuilds `62168de`'s live program byte for byte), sha256 `32fbf19d...1d2e`.
- Replay check (`nf_replay.py`, the 36 "not found" clips of section 21 at real speed): 30 of 36 (`d049bdf`'s live program: 16).
- On the VPS: old program `bin/js8live_ours.bak-62168de`, page `index.html.bak-f28d30c`; page label "(62168de)" to "(f28d30c)" in 2 places; started at 21:18:50 UTC on W3HFU (7,078 kHz); first js8core-plus frame after the reset `40F` (Normal, 21:18:45 period). Page checked in the built-in browser: "js8core-plus (f28d30c)", counts 0 since 21:18 UTC.

## 23. The 29-30 Nov live misses decoded again with js8core-plus `f28d30c`, and the frames it still misses traced (2026-11-30) [S184] [S185]

Rob (2026-11-30): "do 1 and 2": (1) decode the 206 saved clips of section 21 again with js8core-plus `f28d30c`, (2) trace the frames it still misses. Reading and counting only; nothing in `src` changed.

### The 206 clips decoded with `f28d30c` [S184]

Each frame's whole period cut from its clip, decoded offline by js8core-plus `f28d30c` (`/tmp/b_ours_f28d30c`, `legacy_decoder.cpp` checked equal to the commit by sha256), heard list as in section 21 (`scorecard\live\sort_f28.py`, run 48 s). "Cause" is section 21's cause for js8core-plus `d049bdf`.

| Section 21 cause | Frames | `f28d30c` Normal decodes | `f28d30c` Deep decodes |
|---|---:|---:|---:|
| The engine decodes before the period ends | 6 | 6 | 6 |
| The same, with the period start where the live engine put it | 8 | 8 | 8 |
| Not found on the live side | 36 | 36 | 36 |
| js8core-plus `62168de` gets it | 51 | 49 | 49 |
| Only the 1,400-sample window gets it | 5 | 3 | 4 |
| Only Deep gets it | 11 | 0 | 11 |
| No js8core-plus build gets it, confirmed real, only v2.2.0 got it | 16 | 4 | 4 |
| No js8core-plus build gets it, another decoder got it | 20 | 8 | 8 |
| Likely wrong frames of v2.2.0 | 53 | 1 | 1 |
| Total | 206 | 115 | 127 |

- Of the 36 frames no js8core-plus build got, `f28d30c` gets 12: `ALWAYS IS. ; )` (+5 dB, Fast), `KQ4EEJ: KD0MQO HEARTBEAT SNR -15`, `KR4NRV: KD2UWR HEARTBEAT SNR -17`, `. HOPE WE CAN`, and 8 another decoder got, among them the three that sat under a frame 15 to 18 dB stronger on the same frequency (`KD2UWR: @HB HEARTBEAT FN30`, `KE8SNO: KJ4HQS YES`, `-03 (20M)`).
- One of the 53 "likely wrong frames of v2.2.0" is real: `WW8O> MUF` (30 Nov 12:23:30, Fast, -22 dB); `f28d30c` decodes it. Real frames missed live are therefore 154, not 153.
- Lost against js8core-plus `62168de`: `WD4U: WW8O ACK` (known, [S180]) and `KI4HDU: N8DAW HEARTBEAT SNR -13` (-27 dB, the original got it live).
- **Left: 39 real frames `f28d30c` Normal misses offline** (154 less 115): 12 Deep gets, 27 no mode gets.
- Live view (tail zeroed where the live engine decodes, period start moved by the live shift), the 14 live-side frames of the first two rows: `f28d30c` decodes 9. The 5 it misses are the `K4KUS` heartbeat replies at DT +2.54 s (30 Nov 01:02:15 to 01:24:15). The 6 "engine decodes before the period ends" frames all decode in the live view now.
- In the same 197 periods, 7 frames js8core-plus `d049bdf` decoded live do not decode in this offline run of `f28d30c`. 5 of them no build decodes offline (`d049bdf`, `62168de`, `f28d30c`, with or without the heard list): the live run's own conditions. 2 `62168de` decodes with the heard list and `f28d30c` does not: `K4EXA: W4CAT SNR -14` (-29 dB) and `KM4PVB: KI5WTH HEARTBEAT SNR -04` (-13 dB).

### The 39 frames traced [S185]

**Method.** The missed frame is known from the decoder that got it, so its 79 tones are known (`legacy_encode`, the 8 frame types tried, the best kept). A diagnostic copy of `f28d30c` (`scorecard\live\patch_ora.py`, `/tmp/b_f28ora`, test machine only) prints for every decode attempt within 5 Hz of the frame: sync matches, and for each of the 79 symbols whether the strongest of the 8 tones is the tone sent ("read right"; noise alone reads 1 symbol in 8 right), and how many of the 174 bits the one-tone reading gets wrong before error correction ("wrong bits"). Check of the method on the 115 frames `f28d30c` decodes: the best-fitting type is the decoded type for 114. A first try that measured the raw audio (`frame_probe.cpp`) was dropped: stronger neighbours misled it.

**All 39 are found.** 38 have a candidate and a decode attempt at the frame's time and frequency; they fail in decoding. The 39th, `KO4EYG: W7LPN HEARTBEAT SNR -14` (29 Nov 23:48:10, Fast, -6 dB), has its attempt 5 Hz below the frequency the original and v2.2.0 report; there the first two thirds read right and the last third wrong. Not traced further.

| Wrong bits of 174 at the attempt | The 115 frames `f28d30c` decodes | The 38 it misses |
|---|---:|---:|
| 0 to 9 | 18 | 0 |
| 10 to 19 | 35 | 3 |
| 20 to 29 | 40 | 17 |
| 30 to 39 | 16 | 16 |
| 40 to 49 | 4 | 2 |
| 60 to 69 | 2 | 0 |

**Dead stretches.** In many of the 38 the wrong symbols are not spread over the frame: one stretch is dead and the rest reads nearly all right. Symbol maps (1 = read right; the 5 groups are sync, 29 check symbols, sync, 29 message symbols, sync):

| Frame | Map |
|---|---|
| `KI5AXG: NW9F HEARTBEAT SNR -02` (30 Nov 03:41:15, Normal, -14 dB, only v2.2.0 got it) | `0000010 11000010000100100001000010000 0000011 11111111111111111111111111111 1111111` |
| `KQ4TGD: K1JOP HEARTBEAT SNR -07` (29 Nov 19:38:00, Normal, -16 dB, only v3.0.3) | `1000000 00000000010000010000111111111 1111111 11111111111111111111111111111 1111111` |
| `KU4B: W7LPN HEARTBEAT SNR -17` (30 Nov 10:03:00, Normal, -17 dB, only v2.2.0) | `0000000 00000000000011111111111111111 1111111 11011011111111111101101110100 1111111` |
| `NT5DF: K8IMT HEARTBEAT SNR -10` (30 Nov 09:29:15, Normal, -17 dB, only v2.2.0; Deep gets it) | `1111111 11111111101111111111111111101 1111111 11111110110101011110110000000 0000011` |
| `ABLE TO STAY ON TH` (29 Nov 18:48:15, Normal, +4 dB, only v2.2.0) | `0010000 00111111111111111111111111111 1110110 11010101001111000001010100100 0011111` |

Rule used for counting: a "start gap" is the longest stretch from the first symbol in which at most a quarter of the symbols read right, when the symbols after it read 60% right or more; an "end gap" the same from the last symbol backwards. Gaps of 5 to 9 symbols can be chance in a weak frame; 10 or more cannot.

| The 38 frames | Frames |
|---|---:|
| Start or end gap of 10 or more symbols | 13 (start 8, end 4, both 1; longest start 44 symbols, longest end 25) |
| Start or end gap of 5 to 9 symbols | 5 |
| No start or end gap | 20 (11 of them have a dead stretch of 6 or more symbols inside the frame) |

**Why a frame's start is missing.** JS8Call starts a late transmission part-way through the frame: the first symbols are never sent. JS8Call Plus `JS8_Mode\Modulator.cpp` lines 102 to 106 ("Starting ... ms late into transmission, cutting away initial symbol(s)", `m_ic = (periodOffsetMS - startDelayMS) * FRAME_RATE / MS_PER_SEC`); JS8Call v2.2.0 `Modulator.cpp` line 102 does the same. In the frame, symbols 7 to 35 carry the 87 check bits and symbols 43 to 71 the 87 message bits (75 plus the 12 CRC bits) (`legacy_encode`, `src\decoder\legacy_decoder.cpp`): a frame that starts late still carries its whole message. Not checked: how much of the dead starts is late starts and how much is something else at the sender or on the path. One chat seen: of the 11 frames at 1,662 to 1,672 Hz with DT -0.50 to -0.60 s (18:06 to 19:42 UTC 29 Nov, `THIS GIVES ME FLEXIBILITY`, `MY CLUB. LONG`, `ABLE TO STAY ON TH`, `SENTENCE MEANS A LOT`), 7 lack their first 9 to 11 symbols and 4 are whole. Two frames of one period (18:06:45) have dead starts that end at different times (1.4 s and 2.6 s into the period), so the cause is not a hole in the received audio.

**How common.** Every frame any decoder got live in the 197 periods of the 206 clips, same speed as the clip (`scorecard\live\ora_all.py`): 780 frames, 52 of them only v2.2.0 got and nothing confirms, 728 real, 727 with a measured attempt. These are periods in which the live build missed a frame, so the shares are not those of all traffic.

| Longer of the start gap and end gap | Real frames | `f28d30c` Normal decodes | Misses |
|---|---:|---:|---:|
| Under 5 symbols | 554 | 530 | 24 |
| 5 to 9 | 87 | 81 | 6 |
| 10 to 19 | 59 | 52 | 7 |
| 20 to 29 | 18 | 13 | 5 |
| 30 or more | 9 | 6 | 3 |

- Start gap of 10 or more: 53 of 727 (7.3%), 43 decoded. 36 of the 53 are heartbeat replies, the same share as all frames (490 of 727).
- End gap of 10 or more: 35, 29 decoded. 21 of the 35 are frames 2.0 s or more late (station clock): the frame runs past the 14.06 s the decoder reads. All 21 decode.

**What the decoders do with a dead start.** js8core-plus reads the dead symbols as data at full weight. Its passes 3 and 4 set the readings of the first 8 and the first 16 check symbols to zero, for belief propagation only; the last try (pass 8) runs on the reading without zeros (`attempt_decode`, the pass loop). JS8Call v2.2.0 has the same two passes and runs its last try on the zeroed reading in each (`lib/js8/js8dec.f90` lines 360 to 395; read, not run).

**Cause check: the decoder told which symbols are dead.** Test machine only (`scorecard\live\patch_erase.py`, `/tmp/b_f28er`, `erase_run.py`): for attempts on the known frame the one-tone readings of the dead symbols are set to zero before scaling, so passes 1 to 5 and the last try of pass 8 run on them; the 3-tone, 2-tone and spread readings are unchanged. The dead symbols come from the known frame's map, which a real decoder does not have.

| The 38 frames | Frames | Told the start/end gap: Normal | Deep | Told the gap and dead stretches inside: Normal | Deep | `f28d30c` Deep today |
|---|---:|---:|---:|---:|---:|---:|
| Gap of 10 or more | 13 | 3 | 7 | 4 | 9 | 4 |
| Gap of 5 to 9 | 5 | 0 | 0 | 2 | 3 | 0 |
| No gap | 20 | 0 | 8 | 4 | 10 | 8 |
| Total | 38 | 3 | 15 | 10 | 22 | 12 |

- Told everything, Normal decodes 10 of the 38 it misses today and Deep 22 (10 more than Deep today). Examples Normal then decodes: `KQ4TGD: K1JOP HEARTBEAT SNR -07`, `KU4B: W7LPN HEARTBEAT SNR -17`, `ABLE TO STAY ON TH`, `KD6FLM: W4CAT SNR +02`, `STILL TRYING TO FIGURE`.
- Frames with 38 and 44 dead symbols (`KU4B: KM6UGZ HEARTBEAT SNR -02`, `KI5AXG: NW9F HEARTBEAT SNR -02`) decode only in Deep when told.
- The 38 unconfirmed frames only v2.2.0 got that have a measured attempt: none decodes when told, Normal or Deep. 11 of them show a "start gap" of 10 or more by the rule, with a median 18 of 29 message symbols and 14 of 29 check symbols matching the frame v2.2.0 printed: what a decode resting on the second half and the CRC alone looks like (reading, not tested). With the first half zeroed only the 12 CRC bits check a result; that is the wrong-frame risk of any change in this direction.
- Not decoded even when told (16 of 38 in Deep): among them `WD4U: WW8O ACK` (-4 dB, 25 wrong bits, no dead stretch by the rules), `KO4EYG: VA3OSO HEARTBEAT SNR -04` (Fast, -9 dB, 18 sync matches, 28 wrong bits), `WN3Q: KC7IMD RR` (last 25 symbols dead, 42 wrong bits).

**Not done.** A decoder that finds the dead part itself (from the frame's own signal level per symbol) is not built or tested; what it gains, what it costs in processor time and how many wrong frames it lets through are not known. Not checked: whether the frames no decoder gets ([S174]: 69 candidates with 14 to 16 sync matches in 639 clips) include dead-start frames; a dead first sync block leaves at most 14 of 21 sync matches.

## 24. Dead-start test: a retry on readings weighted by local signal strength (2026-11-30) [S186]

Rob (2026-11-30): "run the dead-start test". A test copy in the test machine only; nothing in `src` changed.

**Research.** Marking unreliable tone symbols from the receiver's own outputs is Viterbi's ratio threshold test: a symbol is erased when its largest tone output is not far enough above the second largest. The published results are for hard-decision Reed-Solomon codes on frequency-hopping links (search summaries only, as in [S153]; the papers not read in full). Nothing found for a soft-decision LDPC decoder, and nothing on late-started frames. JS8Call v2.2.0's own answer is the two zeroing passes with its last try on the zeroed reading (section 23).

**Finding the dead part blind, measured first.** Per symbol, the ratio largest/second-largest tone and the share of the largest tone in the 8, printed by a second diagnostic copy (`patch_orb.py`) for the 718 real frames of section 23 with a known map (3,635 dead symbols of 56,722). A threshold on either measure, averaged over 5 to 9 symbols, does not find the dead parts of weak frames: the setting that finds half the dead symbols (share under 0.28 over 7 symbols, runs of 7 or more) also marks 2,812 live symbols and 46 of the 425 frames with no dead part; the best rule set against the frame's own level finds 60% of the dead symbols in 6 of the 10 frames that section 23's told decoder gained in Normal, and marks 209 of the 425 frames with no dead part. Live symbols of a weak frame look like noise one at a time (share: dead median 0.24, live lowest tenth 0.25).

**What was tested instead: a weight, not a yes/no.** A candidate of the main passes that fails every try is tried once more with each data symbol's one-tone readings multiplied by a weight for the local signal strength: the power of the strongest tone less 5 times the mean power of the other 7 (zero on average for noise), averaged over 7 symbols, square root taken, divided by the frame's own level (the value 75% of its symbols stay under), capped at 1. A dead stretch gets a weight near zero; a frame with even strength is left nearly as it was. The retry runs only for candidates with 9 or more sync matches, at least 6 symbols under weight 0.5 and at least 24 of the 58 data symbols at 0.5 or more; it runs belief propagation (passes 1 to 5) and the one-tone last try (pass 8), not the 3-tone, 2-tone and spread readings. Two variants: with the callsign-hint tries in the retry, and without. `scorecard\live\patch_ds.py`, builds `/tmp/b_wds` (test) and `/tmp/b_xs` (js8core-plus `f28d30c`).

The settings (factor 5, 9 sync matches, 24 live symbols) were picked on the 197 periods of the 206 clips (`ds_run.py`, 28 settings, Normal, hints in the retry). Frames gained there by factor: 2.5: 3; 3.6: 7; 5: 11; 6: 7; 7: 11; 8: 8; 10: 12, of which 3 name callsigns seen nowhere (`KD2UWR: OJ1QFP/P HEARTBEAT SNR -05`, `KB1MCT: J4QBQ/P HEARTBEAT SNR +25`, `WD4U: AO3 PD HEARTBEAT SNR -10`), with 1 frame lost. Hard zeroing (weight under 0.3 to zero, the others unchanged) gained 9 at factor 5 and 5 at 3.6. These are small counts; differences of 2 or 3 frames between settings are within chance. No retry at 7 or 8 sync matches decoded anything (5,042 retries, 0 frames). The retries that decoded had 23 to 47 live data symbols: most gains are frames with about half their tones dead.

**Results**, all 1,420 saved live periods, heard lists as live with times (`clip_ab3.py`), each frame counted once per period. The control run gives the same frames as [S183]'s saved run in all 1,420 periods.

| | js8core-plus `f28d30c` | Test, hints in the retry | Test, no hints in the retry |
|---|---:|---:|---:|
| Normal, frames | 4,915 | 4,940 (+25, +0.51%) | 4,928 (+13, +0.26%) |
| Normal, lost | - | 0 | 0 |
| Deep, frames | 5,028 | 5,043 (+15, +0.30%) | 5,035 (+7, +0.14%) |
| Deep, lost | - | 0 | 0 |
| Normal gains another decoder got live | - | 11 | 8 |
| Normal gains not live, both callsigns in 2 or more other live frames | - | 11 | 4 |
| Normal gains with a callsign seen nowhere else | - | 2 (`KI4HDU: FF5GYC SNR +08`, -32 dB; `W3WON: W3UMA SNR +01`, -29 dB) | 0 |
| Normal gains with no callsign to check | - | 1 (`-03 (15S)`) | 1 (`-03 (15S)`) |
| Of the 39 real frames of section 23, Normal decodes | 0 | 8 | 6 |
| Same, Deep | 12 | 16 | 15 |
| Made-up heard list (1,223 periods, Deep, times on): frames naming a made-up station | 0 of 4,187 | 1 of 4,195 (`3XI5ZLP: J12LOK/P SNR -30`) | 0 of 4,194 |
| Noise only (1,600 files, every speed, Deep, made-up heard list with and without times) | 0 wrong | 0 wrong | 0 wrong |
| Processor time, 1,420 periods, Normal | 1,165.1 s | not measured | 1,202.8 s (+3.2%) |
| Processor time, 1,420 periods, Deep | 1,661.1 s | not measured | 1,689.9 s (+1.7%) |

Processor seconds are higher than in [S182] (612.8 s Normal for the same build) because another container on the PC (`ft8score`, not part of this work) held all 24 cores during these runs; each pair was measured in one run under the same load, so the percentages stand and the seconds do not compare with earlier tables. Two processor-time runs with all four programs in one go stopped at their limits (990 s and 770 s) with no result; Normal and Deep were then run one after the other (397 s and 493 s).

The 48 lab sets (real-style traffic, no heard lists, so the two variants are the same decoder there; Normal mode; control = the saved run of [S182]'s test copy, the same decoding as `f28d30c`):

| Speed | Frames sent | `f28d30c` right | Test right | Gained | Lost | Wrong `f28d30c` | Wrong test | Whole messages `f28d30c` | Whole messages test |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Normal | 179,264 | 110,759 | 110,841 (+0.07%) | 82 | 0 | 3 | 3 | 39,827 | 39,864 |
| Fast | 179,936 | 97,772 | 97,867 (+0.10%) | 95 | 0 | 1 | 2 | 34,588 | 34,630 |
| Turbo | 181,728 | 74,080 | 74,219 (+0.19%) | 139 | 0 | 1 | 2 | 25,190 | 25,254 |
| Slow | 177,952 | 117,322 | 117,442 (+0.10%) | 127 | 7 | 5 | 5 | 41,541 | 41,595 |
| Total | 718,880 | 399,933 | 400,369 (+0.11%) | 443 | 7 | 10 | 12 | 141,146 | 141,343 (+0.14%) |

- 2 new wrong frames in the lab: one in `rf_crowd_d` (Fast, crowded, with drift; `S-18_49.wav`), one in `rt_crowd_c` (Turbo, crowded, with clock offsets; `S-06_95.wav`). Both come from the retry. The Fast one: 37 signals in the file, the candidate had 16 sync matches, 44 of 79 symbols under weight 0.5 and 27 live data symbols, reported at -34 dB, quality 0.38. The Turbo one: 9 sync matches, 19 symbols under 0.5, 46 live data symbols, -27 dB, quality 0.40. Per frame gained the retry is far more likely to be wrong than the decoder as a whole (2 wrong for 443 gained, against 10 wrong in 399,933 right); a floor of 30 live data symbols would have stopped the first and, on the 197 periods the settings were picked on, cost 3 of 11 gained frames. Which pass of the retry accepted them (belief propagation or the last try) was not traced.
- The lab run took 74 minutes in two parts (the PC was also running another container, `ft8score`, and for part of the time the processor-time run): the first part stopped at its 66-minute limit with 41 sets done, the 7 missing Turbo sets were run after it; every set finished inside its own limit.

- All gains are Normal speed (the clips are mostly Normal). The 13 Normal gains without hints: 7 in the 197 periods the settings were picked on (29-30 Nov) and 6 in the other 1,223 periods (24 to 28 Nov). The 8 that were decoded live were decoded by v2.2.0 only. Examples: `KI5AXG: NW9F HEARTBEAT SNR -02` (first 44 symbols dead), `KU4B: KM6UGZ HEARTBEAT SNR -02` (38 dead), `KF0DRT: KQ4BRB SNR +02`, `KD0MQO: NO1ZE HEARTBEAT SNR -08` (29 Nov 21:39:30, -16 dB, no decoder got it live).
- With hints in the retry the weighted reading leaves too little to check a hint's guess: 2 of the 25 gained frames name a callsign seen in no other live frame, and the made-up list gives 1 wrong frame where `f28d30c` gives none. The 12 frames only the hint variant gains include real ones (`KU4B: W7LPN HEARTBEAT SNR -17`, `KI5WTH: W7IDU HEARTBEAT SNR -20`); a hint retry limited to frames with more live symbols was not tested.
- Against section 23's told decoder (10 of 38 in Normal): the blind retry without hints gets 6 of the 39, and not the same ones (`KU4B: KM6UGZ` and `KI5AXG: NW9F`, which the told decoder got only in Deep; not `KQ4TGD: K1JOP HEARTBEAT SNR -07` or `ABLE TO STAY ON TH`).
- Found on the way: the test machine's `/src/ours_*` copies hold an old `tools\wav_decode_test.cpp` that ignores the `CALL@dt` times of the heard list (the live programs do not use that file). Section 23's counts were made with it and names-only lists; re-run with the right program (`/tmp/b_xs`), all 206 frames give the same result (115 / 127 / 45).

## 25. Decode time and processor use: `f28d30c` against the original and v3.0.3 (2026-12-01) [S187]

Rob (2026-12-01): "re-measure costs". Same method, sets and decoders as [S146] (`149b046`), with js8core-plus `f28d30c` (the working tree at `f28d30c`, built Release). Results in `scorecard\cpu_out_f28d30c\` (the `149b046` results in `scorecard\cpu_out\` are kept). The `ccrowd` run stopped at its limit inside its last batch (hints on), so `ccrowd` is counted on its first 5 batches (25 files) for every decoder, as `ecrowd` and `bcrowd` were in [S146]. `bcrowd` ran 14 s over its estimate and finished inside its limit.

**Processor seconds per file** (one file = one transmit period), start-up taken out; `crowd60` is the mean of its two runs (within 1% of each other):

| Set (files) | Speed, period | Original | v3.0.3 | Ours | Ours, hints on | Ours, Deep |
|---|---|---:|---:|---:|---:|---:|
| `crowd60`, 60 stations (30) | Normal, 15 s | 0.223 | 0.302 | 0.907 | 6.005 | 2.111 |
| `bcrowd`, 37 stations (30) | Fast, 10 s | 0.224 | 0.261 | 0.593 | 3.392 | 0.841 |
| `ccrowd`, 19 stations (25) | Turbo, 6 s | 0.134 | 0.141 | 0.307 | 1.641 | 0.432 |
| `ecrowd`, 60 stations (30) | Slow, 30 s | 0.706 | 0.810 | 1.464 | 5.540 | 2.395 |
| `rn_flat`, 4 stations (20) | Normal, 15 s | 0.057 | 0.054 | 0.177 | 0.349 | 0.436 |
| `noise4`, noise only (20) | Normal, 15 s | 0.020 | 0.020 | 0.105 | 0.220 | 0.280 |

- **Share of one core per period, hints on** (as the README and the lab page show it): Normal crowded 40.0%, Fast 33.9%, Turbo 27.4%, Slow 18.5%, 4 stations 2.3%, noise only 1.5%. Hints off, Normal crowded: 6.0%.
- **Against `149b046`** ([S146]), Normal crowded: hints off 0.597 → 0.907 s (+52%), hints on 3.761 → 6.005 s (+60%), Deep 1.576 → 2.111 s (+34%). Right frames on `crowd60` (1,800 signals): ours 416 → 423, Deep 494 → 498; wrong frames 1 → 1 (the known one). Fast crowded hints on 1.831 → 3.392 s (+85%), Turbo 0.875 → 1.641 s (+88%), Slow 3.615 → 5.540 s (+53%).
- The hints-on rise at Fast and Turbo is larger than the steps' one-at-a-time Normal-mode figures suggest; which step adds most there was not measured. Section 17 measured the local-noise retry (`3b929d4`) at +47% to +83% crowded time with hints on, because the hint tries run again in the retry.
- Start-up per program start: v3.0.3 0.53 s of processor time, the others 0.03 to 0.04 s; taken out of every figure.
- Wall time within 2% of processor time on the crowded sets, and at most 0.015 s per file more on `rn_flat` and `noise4`; the test machine's other CPUs were 4% to 7% busy per batch. The other container on the PC (`ft8score`, not part of this work) showed 0% processor use before the run.
- Not measured: phone speed; hint lists shorter than 17 calls; Deep with hints on.

## 26. Dead-start retry with hints from 30 live symbols; Deep's sync count, saturated belief propagation and combining across periods tested (2026-12-01) [S188] [S189]

Rob (2026-12-01): "go through a few of those", then "do all 3 now". Test copies in the test machine only; nothing in `src` changed. Every result below is on all 1,420 saved live periods with the heard lists the live engine would have passed (with times), each frame counted once per period. Controls: js8core-plus `f28d30c` (`/tmp/b_xs`), Normal 4,915 frames, Deep 5,028, the same frames as [S186]'s control in every period.

**Summary, gain and processor time:**

| Idea | Gain, Normal | Gain, Deep | Processor, Normal | Processor, Deep | Wrong frames found |
|---|---:|---:|---:|---:|---|
| Dead-start retry, no hints, 24+ live symbols ([S186]) | +0.26% | +0.14% | +2.8% | +1.7% | lab 10 → 12 |
| Dead-start retry, hints, 30+ live symbols | +0.39% | +0.20% | +6.5% | +4.7% | lab 10 → 11; none on the made-up heard list or noise |
| Deep keeps the higher sync count of its two fits | 0% (Deep only) | +0.06% | 0% | +1.2% | 1 on the made-up heard list |
| Saturated belief propagation | +0% | +0% | +3.2% | not measured | none possible (no frame gained) |
| Combining across periods | +0% | not run | not measured | not run | none possible (never fired) |

Processor times of the first two rows' Normal figures were measured in one run (`cpu3.py`, 1,420 periods); the Deep figure of the first row is [S186]'s.

### Dead-start retry with hints only from 30 live data symbols [S188]

Section 24's test program (`/tmp/b_wds`) with `JS8_DS=1 JS8_DS_K=5 JS8_DS_SYNC=9 JS8_DS_ALIVE=30`, hints in the retry. Settings only, no code change. Rerun at 24 with and without hints in the same run gave section 24's figures exactly (Normal +13 and +25).

| | `f28d30c` | No hints, 24+ | Hints, 24+ | Hints, 30+ |
|---|---:|---:|---:|---:|
| Normal, frames | 4,915 | 4,928 (+0.26%) | 4,940 (+0.51%) | 4,934 (+0.39%) |
| Deep, frames | 5,028 | 5,035 (+0.14%) | 5,043 (+0.30%) | 5,038 (+0.20%) |
| Lost | - | 0 | 0 | 0 |
| Gains naming a station seen in no other live frame | - | 0 | 2 | 0 |

- All 18 different frames the 30+ version gains in Normal name two stations that appear in 11 or more other frames of the live log (21 to 30 Nov), e.g. `KU4B: W7LPN HEARTBEAT SNR -17`, `ON8HW: IU2ITE INFO?`, `KQ4DRG: KJ4YQK HEARTBEAT SNR -02`. It loses 4 of the no-hint version's 13 gains, which have fewer than 30 live symbols: `KD0MQO: NO1ZE HEARTBEAT SNR -08`, `KI5AXG: NW9F HEARTBEAT SNR -02`, `KM4PVB: AD8Q HEARTBEAT SNR -20`, `-03 (15S)`.
- Made-up heard list (1,223 periods, Deep): 4,171 → 4,174, no frame names a made-up station. One of the 3 gains, `KB1MCT: KQ4NKH/P HEARTBEAT SNR -14` (28 Nov 21:47:30, 846.9 Hz, DT 0.165 s), is also decoded by `f28d30c` Deep with the real heard list; live, every decoder got `N4TH: KQ4NKH/P HEARTBEAT SNR +02` on the same frequency at DT 0.46 s; KB1MCT's own DT in the heard list is 0.18 s, so it reads as a second station on that frequency, not a wrong frame (not proven).
- Noise only (1,600 files, every speed, Deep, made-up heard list with and without times): 0 wrong.
- Lab: the 2 files that held section 24's 2 wrong frames decoded again: the Fast one (`rf_crowd_d` `S-18_49.wav`, 27 live symbols) is gone at 30+, the Turbo one (`rt_crowd_c` `S-06_95.wav`, `CMYWeATu09KP`, 46 live symbols) stays; both checked absent from the sets' `truth.tsv`. The whole lab was not re-run.
- Processor time, 1,420 periods (`cpu3.py`, one run): Normal `f28d30c` 613.0 s, no hints 24+ 630.0 s (+2.8%), hints 30+ 652.8 s (+6.5%); Deep 1,205.7 s → 1,262.6 s (+4.7%). The adding of the hints alone: Normal +0.13% for +3.7%.

### Repeats of the same frame, counted [S188]

Live log `scorecard\live\newclips3\live.jsonl` (21 Nov 16:10 to 30 Nov 14:32 UTC, every decoder), each frame once per period: a frame counts as repeated when the same 12 characters were reported within 3 Hz in one of the 2 periods before or after. Normal 186 of 44,630 (0.42%), Fast 8 of 5,560 (0.14%), Turbo 4 of 354, Slow 4 of 576. Of the 565 frames the live js8core-plus column missed in that log (several builds), 2 had such a repeat (`WD4KAV: @HB HEARTBEAT CN87`, Fast; `N7JFF: KE2DMC HEARTBEAT SNR -04`, Normal).

### Deep: the smoothed second fit overwrites the sync count [S188] [S189]

In Deep at Normal and Slow speeds, a candidate that fails is tried once more with the smoothed fit (`kFitSmoothShare`); that second attempt sets `candidate_sync_matches_` and `last_sync_matches_` to its own count. Those decide the local-noise retry (14+), the callsign-hint retry list (9+) and the whole-message list (7+). `f28d30c` Normal decodes 6 frames Deep misses in the 1,420 periods; traced with the diagnostic copy of [S185] (`/tmp/b_f28ora`): in 2 of them the second fit dropped the count from 9 to 6 and from 11 to 6, and the later retries never ran; one of them, `CONDITIONS U R LOGGED BOTH` (28 Nov 04:44:45, 2000 Hz), Normal decodes in its retry. The other 4 have other causes in Deep, not traced.

Test (`JS8_SYNCFIX=1`): keep the higher count of the two attempts.

- Deep 5,028 → 5,031 (+3, +0.06%), 0 lost: `KK7BEE: N0AAS HEARTBEAT SNR -06`, `CONDITIONS U R LOGGED BOTH`, `KB1MCT: N3YFO HEARTBEAT SNR -22`. Normal is unchanged (the second fit runs only in Deep).
- Made-up heard list (1,223 periods, Deep): 4,171 → 4,176; 1 of the 5 gains names a made-up station: `3XU4B: WD5EED HEARTBEAT SNR +14` (28 Nov 20:34:45, 824.5 Hz, -15 dB; the made-up list holds `QU4B`, which shows as `3XU4B`, as `3XI5ZLP` in [S186]; no live frame within 25 Hz of it in that period). Which retry made it was not traced.
- Noise only (1,600 files, Deep, made-up list with and without times): 0 wrong.
- Processor time, Deep, 1,420 periods (`cpu3.py`, one run with the next subsection's pair): `f28d30c` 1,189.4 s, fix 1,203.6 s (+1.2%).

### Saturated belief propagation [S189]

**Research.** Krieg, Clausius, Geiselhart and ten Brink [S74], section III-E, read again: the N least reliable positions of the channel reading are set to plus and minus infinity in all 2^N combinations, one decoder per combination (N = 3, 8 decoders), the result with zero syndrome closest to the reading is kept; first proposed as an "afterburner" after belief propagation fails (Schläfer, Scholl, Leonardi and Wehn, AEECT 2015). The paper's text puts its gain in the lowest class of the five methods, gives no figures in numbers, and does not compare it with ordered statistics decoding; on the 5G code the text places only "SBP outperforms NED". Nothing on wrong codewords for any ensemble. A second paper (Li and Yu, arXiv 2404.14165) orders the last try by a trained network from belief-propagation outputs; one code, trained weights, no plain baseline: not tested.

**Test** (`JS8_SBP=1`): a candidate that fails every pass (first attempt only, 9+ sync matches) is decoded 8 more times by belief propagation on the one-tone reading with its 3 least reliable bits set to ±20; a result must pass the belief-propagation rules, the CRC, readability and the near-frame rule; of those, the one closest to the reading is kept.

- Normal 4,915 → 4,915, Deep 5,028 → 5,028: nothing gained or lost.
- 20 crowded lab files (`rn_crowd` `S-06_0` to `S-06_19`, Normal speed): 1,165 frames with and without; processor 17.4 s → 18.3 s (+5.2%); with no sync floor 20.1 s (+15.5%), still nothing gained. Live processor time, Normal, 1,420 periods: `f28d30c` 610.9 s, saturated belief propagation 630.5 s (+3.2%).

### Combining a failed frame with a failed repeat across periods [S189]

**The idea** is JS8Call-improved v3.0.3's soft combiner ([S132], [S139]; idea only, own code). **Test** (`JS8_COMB=1`): a failed candidate's one-tone reading (first attempt, 7+ sync matches) is kept for the next 2 periods; a failed candidate within 1 Hz and 0.1 s of a kept one whose hard bits agree on at least 60% of 174 is decoded by belief propagation on the sum of the two readings, with the same acceptance as above. The test program keeps its decoder between files, so each saved period was decoded after its 2 earlier periods cut from the same clip, in one run (`comb_run.py`), for both programs.

- Normal 4,915 → 4,915; the combining never produced a frame. 862 of the 1,420 periods have both earlier periods at least 90% recorded in the clip.
- The code does run: 10 lab Fast files fed twice each gave 191 kept readings matched (agreement 174 of 174); the sum of two identical copies adds nothing, so no frame decoded there, as expected.
- The lab sets cannot test it: in `rf_flat` at -18 dB, 0 of 1,904 frames repeat at the same frequency and time in the 2 files before (each level has its own frequencies and times). At -15 dB `f28d30c` already decodes all 1,901 frames of the set.
- Not run: Deep, processor time.

### Dead-start retry built, no hints (2026-12-02) [S190]

Rob (2026-12-02): "add it". Built into `src\decoder\legacy_decoder.cpp` (constants `kDeadStartNoiseFactor` 5, `kDeadStartWindow` 7, `kDeadStartLevelShare` 0.75, `kDeadStartLow` 0.5, `kDeadStartMinLow` 6, `kDeadStartMaxLow` 60, `kDeadStartMinSync` 9, `kDeadStartMinAlive` 24; members `dead_start_`, `dead_start_low_`, `dead_start_alive_`), the same rules as section 24's test copy with `JS8_DS=1 JS8_DS_K=5 JS8_DS_SYNC=9 JS8_DS_ALIVE=24 JS8_DS_NOHINT=1`. Not committed. The JS8Call Plus vendor copy and the VPS are unchanged.

- 19 of 19 unit tests pass; the 9 pinned fixture recordings give their expected counts, and the 7 Normal-speed ones give the same records as `f28d30c` (same checksum).
- All 1,420 saved live periods: the same frames as the test copy in every period, Normal and Deep. Against `f28d30c`: Normal 4,915 → 4,928 (+0.26%), Deep 5,028 → 5,035 (+0.14%), 0 lost.
- Made-up heard list (1,223 periods, Deep): the same frames as the test copy in every period; against `f28d30c` 4,171 → 4,178, 0 lost, no frame names a made-up station.
- Noise only (1,600 files, every speed, Deep, made-up list with and without times): 0 wrong.
- Wrong frames as a share of frames shown, 48 lab sets ([S186], the test copy): 0.0025% → 0.0030%; of the retry's own gained frames, 0.45%. Live: none found.
- Processor time, 1,420 periods (`cpu3.py`, one run): Normal `f28d30c` 590.4 s, built 606.2 s (+2.7%); Deep 1,151.4 s, built 1,167.7 s (+1.4%).

## 27. Five leads counted: the engine's decode point, frames heard before, known places, repeated hint tries, Fast and Turbo live (2026-12-02) [S191] to [S195]

Rob (2026-12-02): "in order", for the five leads of that day's list. Reading, counting and one test copy; nothing in `src` changed. Decoder for every run: the working tree (js8core-plus `f28d30c` plus the dead-start retry of [S190], `/tmp/b_built`, same `legacy_decoder.cpp` and `engine.cpp` by sha256). Gains are frames on all 1,420 saved live periods with the heard lists the live engine would have passed (with times), each frame counted once per period.

| Lead | Gain | Processor | Verdict |
|---|---:|---:|---|
| 1. One decode at the period end instead of at 13.64 s (Normal) | +0.14% (20 gained, 13 lost) | 0% | Results come 1.36 s later |
| 1. A second decode at the period end, keeping the first | +0.41% | about +100% in Normal (a full second decode; not measured) | Poor value |
| 2. A list of frames heard before (whole-message matching beyond heartbeat replies) | not tested; pool counted below | - | Pool small in the live log |
| 3. Decoding at a frequency and time known from the period before or after | not tested; pool counted below | - | Pool small in the live log |
| 4. No callsign-hint tries inside the local-noise retry | -0.12% Normal; -0.14% Deep (and -0.28% with none in Deep's second fit) | -3.3% live Normal; -31% crowded Normal with 16 heard; -44% crowded Deep | Rob's call |
| 5. Fast and Turbo gain less live than in the lab | - | - | Closed: since `f28d30c` they gain as much; the gain follows the share of weak frames |

### Lead 1: where the engine decodes [S191]

**Our engine** (`src\engine\engine.cpp`, `build_slot_plans`, `slot_ready`): one decode per period once 79 symbols plus 0.5 s plus the mode's start delay are in: Normal 13.64 s, Fast 8.6 s, Slow 26.28 s. Turbo is decoded again every second (`kTurboRetryFrames`) to the period end.

**JS8Call-improved v3.0.3** (`JS8_UI/mainwindow.cpp`, read): `decode()` calls `decodeEnqueueReadyExperiment`, because `JS8_USE_EXPERIMENTAL_DECODE_TIMING` is defined nowhere in the source. For Normal, Fast and Slow it decodes the period from its start to the newest sample: every 1.5 s once 79 symbols are in, and every 1 s from 1.5 s before that point, so the last decode of a Normal period comes between about 14 and 15 s. Turbo once, when 79 symbols plus delays are in. With the waterfall's auto-sync on for a mode, it decodes a full period's length ending at the newest sample every second, whatever the period start. Decodes pause for 1 s after each decode start and while transmitting. Our engine's 13.64 s point is the same as v3.0.3's older `isDecodeReady` (`samplesNeeded`).

**Test** (`scorecard\live\late_run.py`): each saved period decoded with the audio after a cut point set to zero.

| Cut point | Normal frames (1,127 periods) | Gained against 13.64 s | Lost | Today's decode plus this one |
|---|---:|---:|---:|---:|
| 13.64 s (the engine today) | 4,634 | - | - | 4,634 |
| 14.14 s | 4,636 | 14 | 12 | 4,648 |
| 14.64 s | 4,639 | 19 | 14 | 4,653 |
| 15.0 s (period end) | 4,641 | 20 | 13 | 4,654 |

- Fast (228 periods: 8.6, 9.1, 9.6, 10 s), Slow (54 periods: 26.28, 28, 30 s): the same 249 and 31 frames at every cut.
- All speeds: 4,921 at the engine's points, 4,928 at the period end (the saved run of [S190], so the offline counts of earlier sections read 7 more frames than the live engine can), 4,941 with both decodes (+0.41%).
- Of the 20 Normal frames gained at 15.0 s, 8 start late (DT 0.6 to 2.19 s); 12 start at DT 0.18 to 0.38 s and were fully inside the 13.64 s window, gained as the start-shift frames of section 22 are (the decoding changes with the audio around them). Of the 13 lost, 7 start late (DT 0.82 to 1.86 s).
- Downside of a later decode: replies and the waterfall come 1.36 s later. Not checked: when the JS8Call Plus app sends its automatic replies against the decode time.
- The five `K4KUS` frames at DT +2.54 s of section 23 end 0.68 s after the period ends; a window past the period end is not possible in the test program (the decoder reads at most one period).

### Lead 2: frames heard before [S192]

Live log `scorecard\live\newclips3\live.jsonl` (21 Nov 16:10 to 30 Nov 14:32 UTC, 214 hours, several js8core-plus builds), frames any decoder but JS8Call v2.2.0 got (v2.2.0-only frames are mostly its wrong frames, section 21), `scorecard\live\repeat_count.py`.

| Normal frames, by kind | Frames | Share | js8core-plus missed |
|---|---:|---:|---:|
| Heartbeat reply (`HEARTBEAT SNR`) | 24,752 | 55.6% | 247 |
| Later frame of a message (no sender) | 10,212 | 22.9% | 38 |
| Other first frame (directed or chat start) | 3,090 | 6.9% | 12 |
| Heartbeat (`@HB HEARTBEAT`) | 3,017 | 6.8% | 21 |
| SNR reply | 1,498 | 3.4% | 14 |
| RR, 73, YES, NO | 654 | 1.5% | 10 |
| CQ | 626 | 1.4% | 4 |
| ACK | 315 | 0.7% | 3 |
| SNR? query | 220 | 0.5% | 3 |
| INFO?, GRID?, STATUS?, HEARING?, QTH? | 89 | 0.2% | 0 |
| Total | 44,519 | | 352 |

- The same 12-character frame heard earlier: within 1 hour 13.4% of Normal frames, 6 hours 20.6%, 24 hours 26.2%, the whole log 32.6%. Of the 352 missed: 29, 45, 69 and 92.
- The 69 missed frames heard within 24 hours: 35 heartbeat replies (whole-message matching, `baf982b`, already lists every heartbeat reply of a heard station to an answered one), 16 heartbeats, 6 later frames, 5 other first frames, 3 CQ, 2 short replies, 2 ACK. Without the heartbeat replies, 34 of 44,519 frames (0.08%) in 214 hours.
- A list of the frames heard in the hour before a period holds a median 241 different Normal frames (largest 556); Fast 41 (131).
- Fast: 5,522 frames, 32 missed, 6 of them heard within 24 hours (4 heartbeats, 2 heartbeat replies).
- Not countable from the log: frames no decoder got. Whole-message matching gained there before ([S172]: +1.8% Normal on heartbeat replies, 55.6% of frames); whether a heard-before list gains on the 6.8% heartbeats in the same way is not tested.

### Lead 3: frames at a known frequency and time [S193]

Same log, `scorecard\live\known_place.py`: a missed frame counts when js8core-plus decoded a frame of the same speed within 3 Hz and 0.3 s in the period just before or just after.

- Normal: 44 of the 352 missed frames (the period before 26, after 33). Of all Normal frames, 23.8% have such a js8core-plus frame the period before.
- Fast: 6 of 32 (before 5, after 3); 26.7% of all Fast frames.
- 44 of 44,519 Normal frames is 0.10%; frames no decoder got at such a place are not countable from the log.

### Lead 4: the callsign-hint tries run again in the local-noise retry [S194]

`attempt_decode` runs the callsign-hint tries at the end of every attempt that fails its passes: the first attempt, Deep's smoothed second fit (`smooth_fit_`) and the local-noise retry (`local_noise_`), so a failing candidate with 14+ sync matches runs them twice in Normal and up to three times in Deep. Test copy `scorecard\live\patch_nohr.py` (`/src/w_nohr`, `/tmp/b_nohr`): `JS8_NOHR=1` skips them in the local-noise retry, `JS8_NOHS=1` also in Deep's second fit. With neither set it gives the same frames as [S190] (Normal 4,928, Deep 5,035).

| | Frames, 1,420 live periods | Lost | Processor, 1,420 live periods | Processor, crowded lab, own call + 16 heard |
|---|---:|---:|---:|---:|
| Normal, today | 4,928 | - | 726.4 s | `crowd60` 6.708 s per file |
| Normal, no hints in the local-noise retry | 4,922 (-0.12%) | 6 | 702.4 s (-3.3%) | 4.599 s (-31.4%) |
| Deep, today | 5,035 | - | not measured | 15.068 s per file |
| Deep, no hints in the local-noise retry | 5,028 (-0.14%) | 7 | not measured | not measured |
| Deep, no hints there or in the second fit | 5,021 (-0.28%) | 14 | not measured | 8.432 s (-44.0%) |

- Crowded lab, Normal mode, own call + 16 heard: Fast `bcrowd` 3.624 → 2.317 s per file (-36.1%), Turbo `ccrowd` 1.863 → 1.193 s (-36.0%), Slow `ecrowd` 6.261 → 4.573 s (-27.0%); the same frames on every file of the 5 sets (426, 1,276, 608, 1,038, Deep 500).
- Found on the way: Deep with hints on takes 15.1 s of processor per 15 s period on `crowd60`, a whole core.
- Processor times are child CPU seconds, the pair run back to back on one file, 8 at a time (`nohr_cpu.py`, `nohr_cpu_live.py`); the PC's other container (`ft8score`) showed 0% before the runs.
- All lost frames are Normal speed: the hint tries in the retry run on the local-noise reading, which reads some weak frames better than the first attempt's.

### Lead 5: Fast and Turbo live against the lab [S195]

Section 15 measured live Fast +9.7% and Turbo +6.3% against the original JS8Core, lab +26.4% and +50.9% (`6012b1e`). Counted again by signal level (`scorecard\live\speed_gap.py`, frames any decoder but v2.2.0 got, level as the first decoder reported it):

| Speed | Log 21-30 Nov (several builds) | VPS log since `f28d30c` went live (21:18 UTC 30 Nov to 15:10 UTC 2 Dec) |
|---|---:|---:|
| Normal | +15.1% (44,519 frames) | +24.0% (10,286) |
| Fast | +16.3% (5,522) | +21.1% (1,041) |
| Turbo | +11.5% (350) | +60.2% (159) |
| Slow | +19.3% (550) | +16.4% (170) |

- The gain sits in frames at -21 dB and below: Normal +60.2% / +93.0%, Fast +54.0% / +53.4%, Turbo +40.0% / +78.4%, Slow +61.6% / +48.5% (the two logs); from -20 dB up it is +0% to +16.5% at every speed. The share of frames at -21 dB and below changed between the logs (Turbo 34.3% → 84.3%, Fast 26.2% → 41.5%), and the overall gain moved with it.
- The lab sends 3 of its 8 levels at -21 dB or below (-21, -24, -27) and nothing above -6 dB; live, 28% to 29% of Normal frames are at -5 dB or above, where every decoder gets nearly all.
- So the live Fast and Turbo gap was the level mix (and older builds), not a fault at those speeds. The VPS log was read in place over SSH.

**Lead 4, Rob's decision (2026-12-02):** not built ("don't give up anything at the moment for 3% less cpu").

## 28. Heartbeats heard before, matched as whole frames (2026-12-02) [S196]

Rob (2026-12-02): "run the heartbeat test". Test copy only; nothing in `src` changed.

**What was tested.** A station's heartbeat (`N7EAL: @HB HEARTBEAT DM03`) is the same frame every time it is sent. The list round of whole-message matching ([S172], `kListMaxShare`) already scores failed candidates with 7+ sync matches against every likely heartbeat reply; the test copy (`scorecard\live\patch_hbl.py`, `/src/w_hbl`, `/tmp/b_hbl`) adds to that list every heartbeat frame in `JS8_HBLIST` (encoded as a one-frame message, type 3, as every heartbeat in the saved runs is), and runs the round when that list is not empty even with no answered station. Same scoring and acceptance as the heartbeat replies (score 0.16 or less, runner-up 1.5 times further), CRC, readability, hint time check and the near-frame rule. With no list set it gives the same frames as [S190] (Normal 4,928, Deep 5,035).

**The lists** (`scorecard\live\hb_lists.py`): for each saved period, the heartbeat frames js8core-plus decoded live (any speed) in the hour or the 24 hours before the period, from `newclips3\live.jsonl`: 504 different heartbeat frames in the log; per period a median of 12 frames (largest 34, 19 periods empty) for 1 hour, 103 (largest 139) for 24 hours. The made-up list: the same frames with the callsign's first letter changed to Q (`scorecard\live\hbfake.cpp`, unpacked and packed again with the same grid), as the made-up heard lists of sections 20 and 24.

| All 1,420 saved live periods | Frames | Gain | Lost |
|---|---:|---:|---:|
| Normal, no list | 4,928 | - | - |
| Normal, 1-hour list | 4,935 | +0.14% | 0 |
| Normal, 24-hour list | 4,938 | +0.20% | 0 |
| Deep, no list | 5,035 | - | - |
| Deep, 24-hour list | 5,043 | +0.16% | 0 |
| Deep, made-up 24-hour list | 5,035 | 0 frames naming a made-up station | 0 |

- The 10 Normal gains (24 hours) are all heartbeats of stations heard 24 to 1,283 times in the live log: `N7EAL: @HB HEARTBEAT DM03` three times (649.5, 799.0, 849.5 Hz, -26 to -27 dB), `N0AAS: @HB HEARTBEAT EM38` (Fast, -25 dB), `KD2UWR: @HB HEARTBEAT FN30` (-6 dB), `KB7ITU: @HB HEARTBEAT DN43`, `KI5PEC: @HB HEARTBEAT EL09`, `KE0BMX: @HB HEARTBEAT DM79`, `VA3OSO: @HB HEARTBEAT EN94`, `F4LPU: @HB HEARTBEAT JN15` (Slow, -8 dB). 9 of them sit between 492.8 and 849.5 Hz; JS8Call-improved v3.0.3 sends heartbeats on a free frequency between 500 and 1,000 Hz unless the heartbeat-anywhere setting is on (`JS8_UI/mainwindow.cpp`, `findFreeFreqOffset(500, 1000, 50)`). Live, 2 were decoded by another decoder (v2.2.0 and v3.0.3), 8 by none. Deep gains 8 of the same 10.
- Noise only (1,600 files, every speed, Deep, the largest real list and its made-up list, 139 frames each): 0 frames.
- Processor time, Normal, pair run back to back per period, 16 at a time: 1,420 live periods with their 24-hour lists 820.5 s → 829.5 s (+1.1%); `crowd60` (30 files, own call + 16 heard, the 139-frame list) 263.0 s → 252.0 s (-4.2%, within run-to-run variation: no cost seen). Deep, same method: 1,420 live periods 1,551.1 s → 1,554.6 s (+0.2%); `crowd60` 444.4 s → 425.3 s (-4.3%, within run-to-run variation).
- **Label: Normal +0.20% for +1.1% processor; Deep +0.16% for +0.2%.**
- To build it the list has to reach the decoder: the engine's heard list (`CallsignHints`) keeps callsigns for 10 minutes, not frames for 24 hours, and JS8Call Plus fills its own hints (`plusHints()` in its `JS8_Mode/JS8.cpp`). Not tested: CQ frames (1.4% of Normal frames, the same frame type) in the same list.

**Built (2026-12-02), committed `928b364` [S197].** Rob: "build heartbeat matching". In `src`:
- `DecodeState::hint_heard_heartbeats` (`include/js8core/decoder_state.hpp`): the heartbeat frames heard, newest first, 12 characters each. Empty turns heartbeat matching off.
- Decoder (`src/decoder/legacy_decoder.cpp`): the list round runs when there is an answered station or a heartbeat list; each heartbeat frame, at most `kListMaxHeartbeats` 150, is encoded as a one-frame message (type 3) and added to the whole-message list. Scoring and acceptance unchanged.
- Engine (`src/engine/callsign_hints.hpp`): `note()` keeps every decoded heartbeat frame (compound frame type 0 without the CQ flag); `fill()` drops frames older than `kHeartbeatHours` 24 and hands at most `kMaxHeartbeats` 150, newest first, to each decode. A frame heard again moves to the front.
- `tools/wav_decode_test.cpp`: option `--hint-heartbeats FRAME[,FRAME...]`.
- `tools/callsign_hints_test.cpp`: the engine list (kept newest first, CQ and directed frames not kept, 24-hour expiry, at most 150) and a decode test: `N7EAL: @HB HEARTBEAT DM03` at -23 and -24 dB, 16 noise seeds: 0 of 16 decoded without the list, 3 of 16 with it, 0 wrong. The noise check now also runs with the heartbeat list.

Checks of the built decoder (working tree, with the dead-start retry of [S190] also in it):

| Check | Result |
|---|---|
| Unit tests (`ctest`) | 19 of 19 pass; `callsign_hints_test` 31.4 s (28.0 s before) |
| Build warnings | none |
| 9 fixtures, records | identical to before (36 frames) |
| 1,420 saved periods, Normal, no list / 24-hour list | 4,928 / 4,938, the same frames as the test copy in every period |
| 1,420 saved periods, Deep, no list / 24-hour list / made-up list | 5,035 / 5,043 / 5,035, the same frames as the test copy in every period |
| Noise, 1,600 files, Deep, real and made-up 139-frame lists | 0 frames |

`928b364` holds heartbeat matching only; the dead-start retry of [S190] stays uncommitted. A build of exactly `928b364`: 19 of 19 unit tests pass, no warnings, the 9 fixtures give their expected 36 frames.

JS8Call Plus: the same decoder, header and engine changes put into `vendor/js8core-plus` (on top of `f28d30c`, without the dead-start retry of [S190]); `vendor/js8core-plus/SOURCE.txt` says so. Its Windows build compiles (55 s, no new warnings); not run. JS8Call Plus passes the hints only when its **Enable Callsign Hints** setting is on (`plusCallsignHints()` in `JS8_Mode/JS8.cpp`), so heartbeat matching follows that setting; the Raspberry Pi build has it unticked by default, so on the Pi heartbeat matching is off by default. The live VPS is not changed (still `f28d30c`).

**Label: Normal +0.20% for +1.1% processor; Deep +0.16% for +0.2%.**

## 29. Change-by-change measurement on recorded live audio: problems found so far, open (2026-12-02) [S198]

Measurement in progress: 38 builds (the original `cba17f3`, the 36 commits after it, the working tree with the dead-start retry of [S190]) decode the same audio, recorded by the live test on the VPS from 18:44 UTC 2 December (7.078 MHz, W3HFU KiwiSDR). Round 3 (cut-off 19:48:09 UTC, 1,390 periods, 20 left out for audio gaps): the original 223 frames; js8core-plus Normal mode 259 (+16.14%), Deep 260 (+16.59%). One frame is 0.45% at this size. Processor figures still include the test program's start-up (about 50 s of the original's 80.4 s) and are not used yet.

Rob (2026-12-02): "note that problem and we'll look into it later". Open, not looked into:

| Frame (speed, period start UTC, Hz, dB, DT) | Found by | Problem |
|---|---|---|
| `KC3TZA/AG HEARTBEAT SNR -03` (Normal, 19:26:15, 495.8 Hz, -5 dB, +0.18 s) and `KC3TZA/AG HEARTBEAT SNR -17` (Normal, 19:26:15, 501.0 Hz, -10 dB, +0.29 s) | Last try `6a85ca0`, both; kept by every later build | One station, one period, 5 Hz apart, two different SNR values: both cannot be real. Not checked which one is wrong. |
| `KC3TZA/AG HEARTBEAT SNR -15` (Fast, 19:39:10, 379.0 Hz, -31 dB, +0.15 s) | Dead-start retry (working tree) in Normal mode; Deep from `4f21eb5` | A copy of the real `KC3TZA/AG HEARTBEAT SNR -12` (701.5 Hz, -6 dB) with a different SNR value. It is the dead-start retry's only Normal-mode gain in this sample. |
| `2 NB AT U BEBINGTON I` (Fast, 19:42:20, 1509.5 Hz, -40 dB, +2.90 s) | Reading the whole frame `4e9ecd2`, Normal and Deep | -40 dB and DT +2.90 s; not checked whether real. |
| `N3IDR: @HB HEARTBEAT FN10` (Fast, 19:36:10, 800.5 Hz, -24 dB, +0.17 s) | Second start time `6bc3bb0` | Lost by the wrong-time neighbour rule `e515ba6`, in Normal and Deep; no later build decodes it again. |
| `VE3VCG: @HB HEARTBEAT EN94` (Fast, 19:23:50, 1742.5 Hz, -16 dB, +3.29 s) | Heartbeat matching `928b364` | Beside N4TH (+1 dB, 1696 Hz). Rob: the station is near him and real, and the grid is correct. |
| - | Heartbeat matching `928b364` | No time check for heartbeats from plain callsigns (the hint time check uses the heard dt of callsigns only). |
| `LA8UU: @HB HEARTBEAT JO59` (Fast, 20:08:10, 498.0 Hz, -9 dB, +3.10 s) | Heartbeat matching `928b364` (round 4) | DT +3.10 s, like VE3VCG's +3.29 s: both Fast heartbeat-matching gains so far start 3 s late. Not checked. |
| `N0AAS: KD3CAQ HEARTBEAT SNR -18` (Fast, 20:01:30, 380.5 Hz, -34 dB), `N0AAS: KI5WTH HEARTBEAT SNR +03` (Fast, 20:07:50, 380.0 Hz, -30 dB), `N0AAS: @HB HEARTBEAT EM38` (Fast, 20:15:10, 379.5 Hz, -29 dB, Deep) | Neighbour rule `e515ba6`; second start time `6bc3bb0` (round 4) | N0AAS sends Fast at about 380 Hz. The doubtful `KC3TZA/AG HEARTBEAT SNR -15` above sits at 379.0 Hz, Fast, -31 dB: possibly a wrong reading of N0AAS's signal. Not checked. |

Round 4 (cut-off 20:23:10 UTC, 2,152 periods, 28 left out for audio gaps): the original 339 frames; Normal mode 391 (+15.34%), Deep 394 (+16.22%). The dead-start retry's Normal-mode gain is still only the `KC3TZA/AG HEARTBEAT SNR -15` frame.

Round 5 (cut-off 20:53:10 UTC, 2,795 periods, 45 left out for audio gaps): the original 447 frames; Normal mode 522 (+16.78%), Deep 525 (+17.45%). New open point: N0AAS's Fast frames at 394 to 395 Hz show -33, -35, -43 and -60 dB (`N0AAS: N3YFO HEARTBEAT SNR +02`, 20:38:20, -60 dB; first found by `2ea88b2`, lost by `4f21eb5`, found again by whole-message matching `baf982b`, Deep by `d049bdf`). -60 dB cannot be a real signal level at Fast speed, while the frames (N0AAS answering heartbeats of stations heard in the same hour) look real: the SNR figure may be wrong at this frequency. Not checked.

Audio not from W3HFU 7.078 MHz: the live test was moved to K1HTV-4 (Amissville, VA, 7.078 MHz) at 20:38:56 UTC, to W3HFU 14.078 MHz at 20:48:22, and back to W3HFU 7.078 MHz at 21:31:34 (Rob: looking for traffic while 40 m was quiet). Round 5's figures above include 14 minutes of it. From round 6 on, periods touching 20:38:56 to 21:31:34 are left out (a copy of the period list with their audio set to 0, `/tmp/cp/periods_clean.jsonl` in `js8chain`); the end stays 00:44 UTC (Rob), giving 5 hours 8 minutes of W3HFU 7.078 MHz audio.

Round 6 doubts, added (Rob 2026-12-02: "keep track of the doubts, we'll go over them later"):
- `KD0MQO: KE2DMC HEARTBEAT SNR -01` (Normal, 21:40:15, 1994.8 Hz, -38 dB, DT +0.43 s), found by subtraction at the nearest sample `f28d30c`. -38 dB is below what Normal speed decodes; KD0MQO's other frames at 1995 Hz show -26 and -30 dB (`KD0MQO: N0AAS HEARTBEAT SNR +22`, 21:35:30, -30 dB, a +22 report from a -30 dB signal). The same low-SNR pattern as N0AAS. Not checked.
- `WA8WQU: KD3CAQ HEARTBEAT SNR +11` (Fast, 21:42:30, 882.5 Hz, -8 dB, DT +2.22 s), found by the neighbour rule `e515ba6`: a Fast frame starting 2 s late, as LA8UU and VE3VCG. Not checked. Round 7: two more WA8WQU frames (`WA8WQU: KO4CBI HEARTBEAT SNR +05`, 21:50:20, and `WA8WQU: K1TWH HEARTBEAT SNR +01`, 21:52:10, both found by the last try `6a85ca0`) start at DT +2.21 s: the same delay on 3 frames points to WA8WQU's clock running 2.2 s late, a real station.

Round 7 (cut-off 21:53:11 UTC, W3HFU 7.078 MHz audio only: 2,956 periods counted): the original 514 frames; Normal mode 601 (+16.93%), Deep 605 (+17.70%).

Round 8 (cut-off 22:28:12 UTC, W3HFU 7.078 MHz audio only, 2 h 52 min: 3,720 periods counted): the original 708 frames; Normal mode 820 (+15.82%), Deep 828 (+16.95%). KD0MQO's 4 new frames at 1994 Hz show -23 to -26 dB, so the -38 dB frame of round 6 stands alone. KA1MF's heartbeat (found by heartbeat matching `928b364`) came twice at DT -0.67 s, and WA8WQU's 5 new Fast frames all at DT +2.23 to +2.27 s: steady clock offsets of real stations. No new doubts.

Round 9 (cut-off 22:58:12 UTC, W3HFU 7.078 MHz audio only, 3 h 22 min: 4,366 periods counted): the original 931 frames; Normal mode 1,066 (+14.50%), Deep 1,079 (+15.90%). New doubts: `KL7UT: @HB HEARTBEAT DN35` (Fast, 22:37:00, 914.5 Hz, -20 dB, DT -3.23 s, heartbeat matching `928b364`), 3.2 s early; `9A3SWO: @HB HEARTBEAT JN76` (Normal, 22:56:45, 1091.6 Hz, -32 dB, heartbeat matching), -32 dB. A real-looking frame lost: `KI4HDU: N0POO HEARTBEAT SNR -06` (Normal, 22:41:30, 533.9 Hz, -21 dB), found by `f1e6ca9`, lost by subtraction at the nearest sample `f28d30c`, not decoded again. The chain loop stopped after this round (the PC's session ended; `js8chain` exited); the recording on the VPS ran to 00:44:13 UTC as planned.

## 30. Heartbeat frames missed live since `f28d30c`, sorted; the near-frame rule refuses replies that share a frequency (2026-12-03) [S199]

Rob (2026-12-02): "lets focus on heartbeats for a while"; "Start with 1" (sort the missed heartbeat frames).

**Share of traffic.** Live log on the VPS since the reset at 21:18 UTC 30 November (`f28d30c` live, about 53 hours, audio-gap frames left out). Heartbeat reply = a directed frame such as `N0POO: KB7ITU HEARTBEAT SNR -11`; heartbeat = `N7EAL: @HB HEARTBEAT DM03`.

| Normal speed | Frames | Share | js8core-plus decoded | Only js8core-plus | Missed, main/v303/orig got it | Missed, only v2.2.0 got it |
|---|---:|---:|---:|---:|---:|---:|
| Heartbeat reply | 7,125 | 53.6% | 7,099 | 1,117 | 9 | 17 |
| Heartbeat | 1,112 | 8.4% | 1,103 | 33 | 3 | 6 |
| CQ | 153 | 1.2% | 152 | 3 | 0 | 1 |
| Other | 4,894 | 36.8% | 4,850 | 136 | 7 | 37 |
| Total | 13,284 | 100% | 13,204 | 1,289 | 19 | 61 |

At all speeds 14 heartbeat or reply frames were missed that JS8Call-improved v3.0.3 (bug fixed or as released) or the original got. The log's `checked` field lists which decoders looked at a period; it is not a check that a frame is right.

**The 14 replayed** (clips from the VPS, `scorecard\live\hbclips\`; heard list as the live engine had it: stations js8core-plus decoded in the 10 minutes before, with their time offsets; heartbeat list: heartbeat frames it decoded in the 24 hours before). "As live" = audio after the engine's decode point (Normal 13.64 s, Fast 8.6 s, Slow 26.28 s) set to zero.

| Frame (speed, period UTC, other decoder's dB, Hz) | `f28d30c` as live | `928b364` as live | `928b364` whole period | `928b364` Deep | Why |
|---|---|---|---|---|---|
| `KI5WTH: KD0MQO HEARTBEAT SNR +05` (Normal, 12-01 21:50, -60, 500.0) | yes | yes | yes | yes | Live side: decoded offline, missed live |
| `KU4B: K9JVA HEARTBEAT SNR -15` (Normal, 12-02 01:55, -25, 799.5) | yes | yes | yes | yes | Live side |
| `9A3SWO: @HB HEARTBEAT JN76` (Normal, 12-02 01:35, -23, 1051.5) | no | yes | yes | yes | Heartbeat matching |
| `N5NDC: @HB HEARTBEAT EM22` (Normal, 12-02 20:46, -27, 881.2) | no | yes | yes | yes | Heartbeat matching |
| `K0NEO: @HB HEARTBEAT EM48` (Normal, 12-02 23:18, -27, 632.2) | no | yes | yes | yes | Heartbeat matching |
| `W5SDR: KB2BYU HEARTBEAT SNR +05` (Normal, 12-02 01:29, -27, 795.8) | no | no | yes | yes | Starts 1.1 s late: needs the decode at the period end (section 27, lead 1) |
| `KU4B: KD2UWR HEARTBEAT SNR -04` (Normal, 12-01 00:03, -22, 598.5) | no | no | no | yes | Deep only |
| `KU4B: AG7AB HEARTBEAT SNR -09` (Normal, 12-01 04:19, -19, 849.1) | no | no | no | yes | Deep only |
| `VE4SS: KB1CAD HEARTBEAT SNR -16` (Normal, 12-02 00:20, -16, 840.6) | no | no | no | yes | Deep only |
| `KI5WTH: KD2UWR HEARTBEAT SNR -12` (Normal, 12-02 10:46, -28, 500.0) | no | no | no | yes | Deep only |
| `WD4U: KD3CAQ HEARTBEAT SNR -05` (Normal, 12-02 20:01, -13, 895.9) | no | no | no | no | Near-frame rule (below) |
| `KB8JEP: N3YFO HEARTBEAT SNR -06` (Fast, 12-01 20:08, -6, 802.5) | no | no | no | no | Another signal, decoded by no one, on its top 3 tones (851-871 Hz: 9 to 11 dB against 3 to 5 dB on the other 5 tones) |
| `KM4PVB: N3FKR HEARTBEAT SNR -20` (Normal, 12-01 18:56, -26, 599.0) | no | no | no | no | Weak: 5 of 21 sync and 17 of 58 data symbols on their tone (`frame_probe`); sender not in the heard list |
| `NO1ZE: KE2DMC HEARTBEAT SNR -09` (Slow, 12-02 23:10, -27, 692.7) | no | no | no | no | Weak: 9 of 21 sync, 44 of 58 data; last eighth of the frame at -0.2 dB (end missing) |

The dead-start retry of [S190] (working tree) gets the same frames as `928b364`, Normal and Deep. Totals: `928b364` as live gets 5 of 14; the whole period 6; Deep 10.

**Near-frame rule.** `WD4U: KD3CAQ HEARTBEAT SNR -05` (-13 dB, 895.9 Hz) sits 1.5 Hz from `KB1MCT: KD3CAQ HEARTBEAT SNR -05` (+10 dB, 897.4 Hz) in the same period: two stations answered KD3CAQ's heartbeat at almost the same audio frequency. `different_frame_near` (`kLastTryNearHz` 3 Hz, `kLastTryNearSeconds` 0.05 s) refuses a frame with different text that close to a reported frame in the last try, the tone-noise retry, the list round and the answered-only hint round. Test copy of `928b364` with the rule switched off by `JS8_NONEAR` (`/src/w_nonear`, `/tmp/b_nonear`): the frame decodes, Normal and Deep (-13 dB, 895.9 Hz); nothing else in the 14 periods changes.

| All 1,420 saved live periods, 24-hour heartbeat lists | Rule on | Rule off | Gain | Lost |
|---|---:|---:|---:|---:|
| Normal | 4,941 | 4,944 | +3 (+0.06%) | 0 |
| Deep | 5,053 | 5,055 | +2 (+0.04%) | 0 |
| Deep, made-up heard and heartbeat lists | 4,187 | 4,194 | +7 | 0 |

- The 3 Normal gains: `WB7TSQ: NV8P HEARTBEAT SNR -14` (694.4 Hz, -27 dB, 3.0 Hz from `KD6FLM: NV8P` at 697.4 Hz), `KF4OFI: KE2DMC HEARTBEAT SNR +01` (748.9 Hz, -21 dB, 1.1 Hz from `KQ4DNM: KE2DMC` at 750.0 Hz), `W0WLY: KD9MZP HEARTBEAT SNR +06` (949.0 Hz, -9 dB, 1.1 Hz from `WD4U: KD9MZP` at 947.9 Hz). Each sender is in that period's heard list with a time within 0.06 s of the frame's. No decoder got them live. Deep gains the last two.
- Made-up lists: 0 frames name a made-up station with the rule on or off. The 7 frames the rule-off copy adds are all heartbeat replies that the real-list run decodes too (through the hints): real frames the rule refuses when no hint finds them.
- Every frame the rule refused in these runs is a heartbeat reply beside another reply to the same heartbeat. Replies to one heartbeat go out in the same period, and stations sit on the same audio frequencies (KF4OFI 749.5 Hz, KQ4DNM 750.0 Hz, KN6OEH 749.5 Hz in other periods), so replies land on top of each other.
- Live log since the reset: 1 of the 26 frames js8core-plus missed and another decoder got sits within 3 Hz of a frame js8core-plus decoded (this one).
- Not run: noise files (the rule only acts beside a decoded frame, which noise files do not have) and the 48 lab sets (the rule came from the last-try wrong-message work, section 14, `6012b1e`; about 52 minutes for both rule settings at 26 minutes per decoder run).
- What the rule stops (section 14, built `6012b1e`): on the 48 saved lab sets wrong frames 21 → 12, on 24 fresh sets Normal 14 → 8 and Deep 53 → 35, 0 right frames lost. Switching it off for every frame would bring those back.
- **Label, rule off: Normal +0.06% frames, Deep +0.04%; processor not measured.**

**Removed (2026-12-03), committed `e32cb68` (pushed to the fork; the removal alone, built from `b1df0b3`, 19 of 19 unit tests, the 14 clips as `928b364` plus `WD4U: KD3CAQ`).** Rob: "didn't the lab tests create this in the first place?" (yes: the junk it stops was found, and its limits chosen, on real-style test sets only), then "remove the near frame rule". In `src/decoder/legacy_decoder.cpp`: `different_frame_near`, its four calls (list round, tone-noise retry, last try at passes 8 to 11, answered-station hint round) and `kLastTryNearSeconds` removed. Kept: `kLastTryNearHz` and the reported-frame list for the re-subtraction round, which skips a candidate within 3 Hz and `kResubtractSkipSeconds` of a frame already reported (it skips a candidate; it does not refuse a decoded frame). The working tree also holds the dead-start retry of [S190].

| Check | Result |
|---|---|
| Unit tests (`ctest`) | 19 of 19 pass, no build warnings |
| 9 fixtures | expected counts (36 frames) |
| The 14 missed heartbeat frames | `WD4U: KD3CAQ HEARTBEAT SNR -05` now decoded, Normal and Deep; nothing else changed |

Recorded band audio (the change-by-change measurement's recording of section 29, W3HFU 7.078 MHz, 18:44 to 23:58 UTC 2 December, 3,731 periods after audio gaps and the K1HTV-4 / 20 m hour are left out; heard and heartbeat lists built from each build's own decodes, in the engine's order). Before = the working tree with the rule (`wt`, the same program as `/tmp/b_hb`, md5 c7a70bf3); after = rule removed. Processor: both builds run side by side under the same load, start-up included:

| Mode | Frames before | After | Gain | Lost | Processor |
|---|---:|---:|---:|---:|---:|
| Normal | 822 | 823 | +1 (+0.12%) | 0 | 562.8 s → 566.2 s (+0.6%) |
| Deep | 830 | 831 | +1 (+0.12%) | 0 | 971.9 s → 974.1 s (+0.2%) |

The gained frame both times: `WD4U: KD3CAQ HEARTBEAT SNR -05` (895.9 Hz, -13 dB, DT +0.16 s) beside `KB1MCT: KD3CAQ HEARTBEAT SNR -05` (897.4 Hz, +9 dB, DT +0.16 s). The rerun of the before build gave exactly the frames of the measurement's own run.

**Label: Normal adds 0.12%; Deep adds 0.12%.** The processor figures are one side-by-side run. The two builds decoded the same frames in 5,590 of 5,591 periods, and the extra time sits in those periods, so +0.6% and +0.2% are most likely run-to-run variation, not a cost of the removal (not checked: Rob, no processor check).

The period list `/tmp/cp/periods_clean.jsonl` in `js8chain` was rewritten at 13:56 on 3 December (container clock; not by this work). With it, the same runs count 4,366 periods: Normal 1,066 → 1,067, Deep 1,079 → 1,080, the same gained frame, 0 lost.

## 31. Heartbeat-list senders in the list round: tested on recorded band audio (2026-12-03) [S200]

Rob: "test heartbeat list senders". Not built into the decoder.

**Why.** Two of the 4 heartbeat frames of section 30 that only Deep gets, `VE4SS: KB1CAD HEARTBEAT SNR -16` and `KI5WTH: KD2UWR HEARTBEAT SNR -12`, come from Deep's full hint round (Deep part 6 of section 19). The other two come from reading scale 6.0, or the smoothed second attempt (part 0) for `KU4B: KD2UWR`. Neither sender was in the heard list (stations decoded in the 10 minutes before), but each had its own heartbeat in the 24-hour heartbeat list. The list round (whole-message matching, `baf982b`) tries heartbeat replies only from heard stations.

| Normal heartbeat replies, live log 21 to 30 November (`scorecard\live\newclips3\live.jsonl`, one per frame and period, v2.2.0-only frames left out) | Replies | Share | js8core-plus missed |
|---|---:|---:|---:|
| Sender in the heard list (16 newest, 10 minutes) | 18,465 | 75.2% | 145 |
| Sender not heard, its heartbeat in the 24-hour list | 2,232 | 9.1% | 20 |
| Neither | 3,866 | 15.7% | 81 |
| Total | 24,563 | 100% | 246 |

**Test copy** (`scorecard\live\hbsend\patch_hbsend.py` on `e32cb68`): after the heard stations, the list round adds the station of every frame in the heartbeat list (`DecodeState::hint_heard_heartbeats`, at most 150) as a sender, skipping one already heard, the own callsign, and a callsign that does not fit a directed frame (compound or group call). Answered stations and the 62 SNR values unchanged; acceptance limits unchanged (`kListMaxShare` 0.16, `kListMinRunnerUp` 1.5). The list of guessed replies grows from at most 16 senders to at most about 166. Unit tests 19 of 19.

**The 14 clips of section 30:** Normal now gets `VE4SS: KB1CAD` and `KI5WTH: KD2UWR`, and one more frame in the `KU4B: AG7AB` period: `KB1MCT: AG7AB HEARTBEAT SNR -21` at 848.4 Hz, which `e32cb68` Deep decodes by itself at 845.9 Hz with the same SNR (a real frame, found on the spot of the overlapping `KU4B: AG7AB` signal and reported 2.5 Hz off). Nothing else changed.

**Recorded band audio** (W3HFU 7.078 MHz, 18:44 to 23:58 UTC 2 December, the period list rewritten 3 December, audio-gap periods left out, 4,366 periods; heard and heartbeat lists from each build's own decodes in the engine's order; `scorecard\live\hbsend\`). Both builds run side by side, processor one run, start-up included:

| Mode | Frames `e32cb68` | Test copy | Gain | Lost | Processor |
|---|---:|---:|---:|---:|---:|
| Normal | 1,066 | 1,073 | +7 (+0.66%) | 0 | 664.4 s → 680.3 s (+2.4%) |
| Deep | 1,079 | 1,084 | +5 (+0.46%) | 0 | 1,152.7 s → 1,163.6 s (+0.9%) |

| Gained frame (speed, period) | Hz, dB, time | `e32cb68` has it in |
|---|---|---|
| `WA8WQU: KD3CAQ HEARTBEAT SNR +05` (Fast, 1796248970) | 634.0, +0, +2.23 s | Deep |
| `KI5WTH: KF0FSV HEARTBEAT SNR -15` (Normal, 1796248650) | 500.0, -29, +0.14 s | none (gained in Deep too) |
| `KI5WTH: N7UWX HEARTBEAT SNR -19` (Normal, 1796249370) | 500.0, -30, +0.14 s | none (gained in Deep too) |
| `N0EVH: KD3CAQ HEARTBEAT SNR -21` (Normal, 1796249565) | 797.4, -26, +0.29 s | none (gained in Deep too) |
| `KI5WTH: N0EVH HEARTBEAT SNR -05` (Normal, 1796249700) | 549.5, -24, +0.16 s | none (gained in Deep too) |
| `KI5WTH: KO4CAA HEARTBEAT SNR -17` (Normal, 1796250285) | 550.0, -26, +0.15 s | Deep |
| `KI5WTH: VA3CLN HEARTBEAT SNR -20` (Normal, 1796251845) | 500.5, -26, +0.15 s | none (gained in Deep too) |

- **Right or wrong.** A wrong match would sit on another station's signal, at that station's frequency and time. Every gained frame sits at its sender's own: `e32cb68` decodes KI5WTH's other replies at 500.0 to 501.0 Hz and 550.0 Hz, +0.09 to +0.16 s, and N0EVH's other frames at +0.28 s. 5 of the 7 are KI5WTH, which replies to heartbeats on 500 and 550 Hz all evening.
- The false-match limits were tested (section 13) with lists of 64 senders × 3 answered stations; this list reaches about 166 senders. No false match was seen here; a test at this list size was not run.
- Processor: one side-by-side run, not checked against run-to-run variation.

**Label: Normal adds 0.66% for +2.4% processor; Deep adds 0.46% for +0.9%.**

## 32. The SNR is never guessed; 32 heard stations (2026-12-03) [S201]

Rob: "SNR is never guessed", then "SNR fix first, then 32". Built in `src` (not committed), on top of the uncommitted dead-start retry; measured as builds of `e32cb68` plus each change only.

**The SNR fix.** The list round (whole-message matching, `baf982b`) scored a weak signal against every heartbeat reply a heard station could send to an answered station, one whole frame per SNR value, and took the SNR of the frame that scored best. Nothing read the SNR from the audio, and the CRC could not check it (every listed frame is a valid frame). Now the heartbeat replies leave the list. In their place a reply hint round (`reply_hints_`, `reply_only_`) tries the list round's candidates with one hint per heard station and answered station: frame type, both callsigns, the command HEARTBEAT SNR and the flags fixed (69 of 87 bits); the SNR number and the CRC bits decoded from the audio by belief propagation (Deep: and the last try), with the answered-station hint's checks (keeps the hint, CRC, readable, `kHintMaxDiscrepancy`, hint time check). A candidate whose new fit has fewer than `kOsdMinSyncMatches` (9) sync matches is not tried, as for every hint try. Heartbeats stay in the list round as before (Rob: "lets leave the grid in"); the 24-hour heartbeat memory is unchanged.

**32 heard stations.** `CallsignHints::kMaxHeard` (engine) and `kHintMaxHeard` (decoder) 16 → 32. It also sets the stroked-callsign list (same constant). In the live log (21 to 30 November) the stations decoded in the 10 minutes before a period were median 19, 90% 31, 99% 43, at most 71; 63% of periods had more than 16. The unit test of the limit fed only 21 stations; it now feeds the limit plus 4.

**Recorded band audio** (W3HFU 7.078 MHz, 2 December, 4,377 periods after the audio-gap ones are left out; heard and heartbeat lists from each build's own decodes in the engine's order, `scorecard\live\snrfix\chain_run.py` with `MAXHEARD`). The three builds run side by side; processor = user plus system seconds, start-up included, one run.

| Mode | `e32cb68` | SNR fix | SNR fix + 32 |
|---|---:|---:|---:|
| Normal frames | 1,056 | 1,057 (+0.09%, lost 0) | 1,064 (+0.66% on the SNR fix, lost 0) |
| Normal processor | 728.5 s | 733.1 s (+0.6%) | 766.0 s (+4.5% on the SNR fix) |
| Deep frames | 1,070 | 1,070 (+1, −1) | 1,074 (+0.37% on the SNR fix, lost 0) |
| Deep processor | 1,227.7 s | 1,224.6 s (−0.2%) | 1,289.1 s (+5.3% on the SNR fix) |

- **SNR fix, gained:** `W0WLY: N3YFO HEARTBEAT SNR -02` (Normal and Deep; 900.5 Hz, +0.20 s; W0WLY's other frames at 498 to 799 Hz, +0.14 to +0.28 s). **Lost (Deep only):** `KE8SNO: KO4JJW HEARTBEAT SNR -04`, 601.5 Hz; the live decoders heard the same frame with the same SNR, so it was a real frame the list round had matched.
- **Fake signal reports:** every frame gained or lost was looked up in the VPS live log for the same hours (`vps_hbreplies.jsonl`, `snr_check.py`): no frame where the live decoders heard the same sender and answered station with a different SNR. On this recording the list round produced no fake signal report that can be seen; frames no live decoder got cannot be checked.
- **Reply hint round from 7 sync matches** (first build, the list round's limit): the same frames, Normal processor +15.3% on `e32cb68` (788.4 s against 684.1 s, an earlier side-by-side run); from 9, the same frames for 17.6% less. Kept at 9.
- **32 stations, gained** (Normal 7, Deep 4 of the same): `N0AAS: VA3OSO HEARTBEAT SNR -05` (Fast), `WA8WQU: KD3CAQ HEARTBEAT SNR +05` (Fast), `KB4KGB: N3YFO HEARTBEAT SNR -14`, `N0EVH: KD3CAQ HEARTBEAT SNR -21`, `KI5WTH: KK4CJO SNR -21`, `KI5WTH: VA3CLN HEARTBEAT SNR -20`, `WB5BNV: VA3CLN HEARTBEAT SNR -11`. None is in the live log. Each sits at its sender's usual time offset, within 0.05 s of the sender's other frames (WA8WQU +2.23 s against +2.21 to +2.33 s; KB4KGB +0.53 against +0.49 to +0.52), and on a frequency that sender uses (`sender_place.py`). A wrong frame would sit on another station's signal.
- **32 stations, busiest periods:** the 5% of periods with the most frames (280) +8.8% processor Normal, +7.0% Deep; the slowest Normal-speed period 1.34 → 1.97 s (Normal mode). This recording's band is not crowded; a crowded band was not measured.
- 19 of 19 unit tests pass on both builds and on `src` as it is (with the dead-start retry); the 9 CI fixture recordings give the same records as `e32cb68`.

**Label: the SNR fix adds 0.09% in Normal for +0.6% processor, 0.00% in Deep for −0.2%; 32 heard stations add 0.66% in Normal for +4.5% processor, 0.37% in Deep for +5.3%.**

## 33. Heartbeat memory 1 hour (2026-12-03) [S202]

Rob: "make the heartbeat memory 1 hour". `CallsignHints::kHeartbeatHours` 24 → 1, in `src` (not committed), with the SNR fix and 32 heard stations of section 32. Why: a remembered heartbeat carries its grid, and the list round shows it whole. In the live log (21 to 30 November, 214 hours, 3,548 heartbeats from 494 stations) one station changed grid: KE2DVI, FN30 at 14:43 UTC on 27 November, FN22 at 21:15 UTC, 6.5 hours later. 13 more heartbeats came from 5 stations that send some heartbeats with a grid and some without; 7 of those within an hour of the other kind.

The unit test of the expiry uses `kHeartbeatHours` itself and passes at 1 hour; 19 of 19 tests pass on `src`.

**Recorded band audio** (as section 32, 4,377 periods; the recording is 5.2 hours long, so the two memories differ only for heartbeats heard 1 to 5 hours before), the `snr9_32` build, heartbeat list kept 24 hours or 1 hour (`chain_run.py` `HBHOURS`), side by side:

| Mode | 24 hours | 1 hour | Processor |
|---|---:|---:|---:|
| Normal | 1,064 | 1,064 (0 gained, 0 lost) | 732.4 s → 732.3 s |
| Deep | 1,074 | 1,074 (0 gained, 0 lost) | 1,246.7 s → 1,245.6 s |

**Label: 1-hour heartbeat memory: Normal 0.00%, Deep 0.00%, processor no change on this recording.** Frames that need a heartbeat heard more than 5 hours before cannot show on a 5.2-hour recording.

## Sources

| ID | Source | How far I checked it |
|---|---|---|
| S1 | S. Franke, B. Somerville, J. Taylor, "The FT4 and FT8 Communication Protocols", QEX, July/August 2020, pages 7 to 17. https://wsjt.sourceforge.io/FT4_FT8_QEX.pdf | Read in full |
| S2 | K. Goba, ft8_lib (MIT license). https://github.com/kgoba/ft8_lib (files `ft8/decode.c`, `ft8/ldpc.c`, `common/monitor.c`, `demo/decode_ft8.c`, `README.md`) | Read |
| S3 | Our saved test results: `scorecard\records-synth.tsv`, `records-dsynth.tsv`, `records-dsynth2.tsv`, `records-dsynth3.tsv`, and `truth.tsv` in folders `synth`, `dsynth`, `dsynth2`, `dsynth3`. Test audio generator: `scorecard\synth_gen.cpp` | Counted |
| S4 | M. C. Valenti, S. Cheng, "Iterative demodulation and decoding of turbo-coded M-ary noncoherent orthogonal modulation", IEEE Journal on Selected Areas in Communications, vol. 23, no. 9, September 2005, pages 1739 to 1747. https://community.wvu.edu/~mcvalenti/documents/ValentiChengJSAC2005.pdf | Read in full 2026-11-19 (text; the equations are images) |
| S5 | Y. Wu, C. N. Hadjicostis, "Soft-Decision Decoding of Linear Block Codes Using Preprocessing and Diversification", IEEE Transactions on Information Theory, vol. 53, no. 1, January 2007, pages 378 to 393. DOI 10.1109/TIT.2006.887478. Copy read: `docs/Soft_Decision_Decoding_of_Linear_Block_C.pdf` (17 pages) | Read in full |
| S6 | Our decoder: `src\decoder\legacy_decoder.cpp` and `src\decoder\decoder_tables.hpp` (lines 19 to 29: 174 coded bits, 58 data tones, 79 tones, 8 tone frequencies), commit b85d0af | Read |
| S7 | Recommendation ITU-R F.1487, "Testing of HF modems with bandwidths of up to about 12 kHz using ionospheric channel simulators", ITU, 2000. https://www.itu.int/rec/R-REC-F.1487-0-200005-I/en | Read in full |
| S8 | Li and Yu, "Sliding Window-Aided Ordered Statistics Decoding for Short LDPC Codes", arXiv 2404.14165, 2024. https://arxiv.org/html/2404.14165v2; version 5 (2025, published in IEEE Communications Letters as "Boosting Ordered Statistics Decoding of Short LDPC Codes with Simple Neural Network Models") | v2 read (main text; conclusion only as a summary); v5 read in full 2026-11-19 |
| S11 | WSJT-X user guide, Decode menu (Fast, Normal, Deep). https://sources.debian.org/src/wsjtx-improved/3.0.0%2B250924%2Brepack-1/doc/user_guide/en/menus.adoc | Read as a search summary |
| S12 | M. K. Simon, D. Divsalar, "Maximum-Likelihood Block Detection of Noncoherent Continuous Phase Modulation", IEEE Transactions on Communications, vol. 41, no. 1, January 1993 (cited by S1 as [15]) | Not read: paywalled; abstract only, via search |
| S13 | 2-tone reading and Deep option test, 2026-11-19: sets `scorecard\noise4`, `ffade`, `fflat`, `crowd60` (60 signals per file, seed 31, generator option `signals=`), decoders `scorecard\bin\dec-head` (b85d0af), `dec-deep` (Normal), `dec-deepon` (Deep), scripts `scorecard\.run_stop.py`, `.speed.py`, `.reach_count.py`, `.diag_reach.py`, `.diag_osd.py`, `.diag_wrong.py` | Run and counted |
| S10 | Deeper last-try test, 2026-11-19: `src\decoder\ldpc.cpp` (filtered search), check program `scorecard\.osdcheck.cpp`, noise set `scorecard\noise4` (400 files, seed 21), new decoder `scorecard\bin\dec-osd4`, limit diagnostics `scorecard\.diag_gate.py`, `.gate_count.py`, `.gate_noise.py` | Run and counted |
| S14 | S. Cheng, M. C. Valenti, D. Torrieri, "Turbo-NFSK: Iterative Estimation, Noncoherent Demodulation, and Decoding for Fast Fading Channels", MILCOM 2005 (https://community.wvu.edu/~mcvalenti/documents/Milcom2005.pdf), and "Robust Iterative Noncoherent Reception of Coded FSK over Block Fading Channels", IEEE Transactions on Wireless Communications, vol. 6, no. 9, September 2007, pages 3142 to 3147 (https://community.wvu.edu/~mcvalenti/documents/J13ChengValentiTorrieriTWireless2006.pdf) | Both read in full |
| S15 | WSJT-X `lib/ft8/ft8b.f90`, SourceForge master. https://sourceforge.net/p/wsjt/wsjtx/ci/master/tree/lib/ft8/ft8b.f90 | Read (metric, `normalizebmet`, `scalefac`) |
| S16 | Rhizomatica mercury, pull request 359, "Ldpc decoder". https://github.com/Rhizomatica/mercury/pull/359 | Read in part; two comment ranges and the linked design record and data files could not be fetched |
| S17 | T. A. Summers, S. G. Wilson, "SNR mismatch and online estimation in turbo decoding", IEEE Transactions on Communications, vol. 46, no. 4, 1998, pages 421 to 423. https://ieeexplore.ieee.org/abstract/document/664291 | Not read: abstract and citing papers only, via search |
| S18 | H. Saeedi, A. H. Banihashemi, "Performance of belief propagation for decoding LDPC codes in the presence of channel estimation error", IEEE Transactions on Communications, vol. 55, no. 1, January 2007, pages 83 to 89 | Not read: ResearchGate refused the connection; no free copy found |
| S19 | Scaling and try-limit tests, 2026-11-19: sets `scorecard\ffade`, `fflat`, `crowd60`, `noise4`; scripts `scorecard\.patch_scale.py` (scale settable by `JS8_SCALE_A`, `JS8_SCALE_L`), `.patch_cap.py` (try limit settable by `JS8_MAXITER`, counts tries per success), `.patch_reach.py`, `.patch_bpcount.py` (diagnostic copies, never the repo file), `.scale_run.py` (`DEEP=1` runs with Deep on, `CTL` picks the control decoder), `.noise_reach.py`; control decoder `scorecard\bin\dec-deep`; decoder after the change `scorecard\bin\dec-scale6` | Run and counted |
| S20 | J. Taylor, "Re: [wsjt-devel] FT8 notes", wsjt-devel mailing list, 30 June 2017. https://sourceforge.net/p/wsjt/mailman/message/35921298/ | Read |
| S21 | T. Mohsenin, H. Shirani-mehr, B. Baas, "Low Power LDPC Decoder with Efficient Stopping Scheme for Undecodable Blocks", ISCAS 2011. http://vcl.ece.ucdavis.edu/pubs/2011.05.ISCAS.LDPC/ldpc.iscas.pdf | Read in full |
| S22 | E. Amador, R. Knopp, V. Rezard, R. Pacalet, "Hybrid Iteration Control on LDPC Decoders" (Eurecom). https://www.eurecom.fr/en/publication/3166/download/cm-publi-3166.pdf | Read in full |
| S23 | M. Lian, F. Carpi, C. Häger, H. D. Pfister, "Learned Belief-Propagation Decoding with Simple Scaling and SNR Adaptation", arXiv 1901.08621, 2019 | Read in full |
| S24 | J. Wu, B. R. Vojcic, J. Sheng, "Stopping Criteria for Iterative Decoding based on Mutual Information", arXiv 1302.1461, 2013. Also read and found not to bear on this: S. Kudekar, T. Richardson, A. Iyengar, "The Effect of Saturation on Belief Propagation Decoding of LDPC Codes", arXiv 1403.3678 | Read in full |
| S25 | WSJT-X `lib/ft8/ft8b.f90` and `lib/ft8_decode.f90`, GitHub mirror master. https://github.com/WSJTX/wsjtx/blob/master/lib/ft8/ft8b.f90 | Read (sync minimum, last-try acceptance, false-decode rule, quality figure); research only, nothing copied |
| S26 | A. Sauter, A. O. Kislal, G. Durisi, G. Liva, B. Matuz, E. G. Ström, "Undetected Error Probability in the Short Blocklength Regime: Approaching Finite-Blocklength Bounds with Polar Codes", arXiv 2503.02782, 2025 | Read (introduction, Forney's rule, threshold test, mismatch results, conclusions) |
| S27 | P. Yuan, M. Médard, K. Galligan, K. R. Duffy, "Soft-output (SO) GRAND and Iterative Decoding to Outperform LDPCs", arXiv 2310.10737v5, 2024 | Read (sections on Forney's approximation and Theorem 1 / Corollary 1) |
| S28 | N. Weinberger, N. Merhav, "Simplified Erasure/List Decoding", arXiv 1412.1964, 2014 | Abstract and introduction only (theory of error exponents; no practical rule beyond Forney's) |
| S29 | JS8Core frame unpacking: `src\protocol\varicode_frames.cpp`, `include\js8core\protocol\varicode.hpp` | Read (function list and reject points) |
| S30 | Wrong-message tests, 2026-11-19: sets `scorecard\ffade`, `fflat`, `crowd60`, `noise4` and fresh `ffade2`, `fflat2`, `crowd2`; scripts `scorecard\.patch_lasttry.py` (per result: pass, sync, hard errors, discrepancy, CRC, reported SNR), `.patch_gap.py` (runner-up gap), `.patch_gaprule.py` (gap test settable by `JS8_GAP`), `.lasttry_run.py`, `.gap_run.py`, `.gap_e2e.py`, `.cmp_bins.py`, `.formatcheck.cpp` (random frames through JS8Core's unpackers); decoders `scorecard\bin\dec-scale6` (before), `dec-forney` (Deep only), `dec-forney2` (Normal and Deep) | Run and counted |
| S31 | Fast and Turbo tests, 2026-11-19: `scorecard\synth_gen.cpp` (`speed=` option), `tools\wav_decode_test.cpp` (modes B and C); sets `scorecard\bflat`, `bfade`, `bnoise`, `bcrowd`, `cflat`, `cfade`, `cnoise`, `ccrowd` (seeds 51 to 56) and fresh `bcrowd2`, `ccrowd2`, `bcrowd3`, `ccrowd3` (seeds 57 to 60); scripts `.run_stop.py`, `.speed.py`, `.lasttry_run.py` (each now takes `MODE=`); decoders `scorecard\bin\dec-orig` (cba17f3 plus modes B and C in the test program), `dec-bc` (7231c03 plus modes B and C) | Run and counted |
| S32 | Speed tests, 2026-11-19: timing patches `scorecard\.patch_passtime.py` (per pass, per subtraction round), `.patch_osdtime.py` (parts of the last try), summaries `.passtime_sum.py`, `.round_sum.py`; identical-output check `.cmp_exact.py`; timing `.speed.py`; decoders `scorecard\bin\dec-orig`, `dec-bc` (before), `dec-fast1` (after), wrappers `dec-bcdeep`, `dec-fast1deep` | Run and timed |
| S33 | M. P. C. Fossorier, "Iterative reliability-based decoding of low-density parity check codes", IEEE Journal on Selected Areas in Communications, vol. 19, no. 5, May 2001, pages 908 to 917. DOI 10.1109/49.924874. Copy from academia.edu (uploaded by the author), downloaded by Rob | Read in full |
| S34 | W. Zhang, C. Yue, Y. Li, B. Vucetic, "Efficient Near Maximum-Likelihood Reliability-Based Decoding for Short LDPC Codes", arXiv 2306.00443v3, 2023 | Read in full |
| S35 | Ma Zhuo, Du Shuanyi, "Improved Reliability-Based Iterative Decoding of LDPC Codes Based on Dynamic Threshold", ETRI Journal, vol. 37, no. 4, August 2015. DOI 10.4218/etrij.15.0113.1265 | Read the parts on accumulated values and the threshold |
| S36 | Refine tests, 2026-11-19: all Normal-speed sets (`ffade`, `fflat`, `ffade2`, `fflat2`, `crowd60`, `crowd2`, `noise4`) and Fast/Turbo sets (`bflat`, `bfade`, `bnoise`, `bcrowd`, `cflat`, `cfade`, `cnoise`, `ccrowd`); patch `scorecard\.patch_refine.py` (settable `JS8_RR`, `JS8_RF`, `JS8_GAP`, `JS8_NO4`; COPY only), scripts `.refine_run.py`, `.refine_reach.py`, `.osdtime_sum.py`, `.cmp_exact.py`, `.speed.py`; decoders `scorecard\bin\dec-fast1` (before), `dec-refine` (test build), `dec-zhang` (built code), wrapper `dec-refinedeep` | Run, counted and timed |
| S37 | wsjt-devel mailing list, 2017: S. Franke, https://sourceforge.net/p/wsjt/mailman/message/35921321/ ; B. Somerville quoting J. Taylor, https://sourceforge.net/p/wsjt/mailman/message/35921283/ | Read |
| S38 | R. Morris, ft8mon, `ft8.cc` (lines 69 to 70, 2209). https://github.com/rtmrtmrtmrtm/ft8mon | Read (last-try gate); research only, nothing copied |
| S39 | Sync-rule test, 2026-11-19: patch `scorecard\.patch_sync10.py` (Normal's pass-10 sync minimum settable by `JS8_SYNC`; COPY only) on top of `.patch_refine.py` and `.patch_lasttry.py`; script `.refine_reach.py` on the Normal-speed sets and `bflat`, `bfade`, `bcrowd`, `bcrowd2`, `bcrowd3`, `bnoise`, `cflat`, `cfade`, `ccrowd`, `ccrowd2`, `ccrowd3`, `cnoise` | Run and counted |
| S40 | Fading-condition tests, 2026-11-19: sets `scorecard\itu_mq`, `itu_lq`, `itu_mm`, `itu_mv`, `itu_lm`, `itu_ld`, `itu_hm`, `itu_hd` (seeds 61 to 68, generator option `fade=`) and `noise4`; script `.refine_reach.py` (`SETS=`, `BIN=`); decoders `scorecard\bin\dec-orig` (original) and the counting build of a9b146b (`.patch_refine.py` + `.patch_lasttry.py`) | Run and counted |
| S9 | Our fading test, 2026-11-19: `scorecard\synth_gen.cpp` (fading option), sets `scorecard\ffade` and `scorecard\fflat` with their `truth.tsv`, results `scorecard\records-ffade.tsv` and `records-fflat.tsv`, decoder at commit b85d0af | Run and counted |
| S41 | Stage check, 2026-11-19: patch `scorecard\.patch_stagediag.py` (prints candidates, fitted frequency and sync count, and pass results; COPY only), script `.stagediag_run.py`; 10 files at 0 dB, seed 77, `fade=3,2` and `fade=10,3` | Run and counted |
| S42 | mfsk-core 0.4.3, `src/fec/qra/fast_fading.rs` (GPL-3.0-or-later Rust port of WSJT-X Q65 `q65_intrinsics_fastfading`, Palermo and Taylor). https://docs.rs/crate/mfsk-core/0.4.3/source/src/fec/qra/fast_fading.rs | Read as a description of the method; nothing copied |
| S43 | T. Ferrett, M. C. Valenti, "Noncoherent Analog Network Coding using LDPC-coded FSK", arXiv 1703.01432, 2017; and "Noncoherent LDPC-Coded Physical-Layer Network Coding using Multitone FSK", arXiv 1801.10370, 2018 | 2017 read in full 2026-11-20 (PDF text); 2018 read for mapping, iteration and results |
| S44 | A. Guillén i Fàbregas, A. Grant, "Parameter Free Iterative Decoding Metrics for Non-Coherent Orthogonal Modulation", draft 2006. https://www.upf.edu/documents/221459052/223029041/letter_ncfsk.pdf | Read in full 2026-11-20 |
| S45 | Spread-reading test, 2026-11-19: patch `scorecard\.patch_spread.py` (settable by `JS8_SPREAD`; COPY only) on top of `.patch_refine.py` and `.patch_lasttry.py`; scripts `.refine_reach.py`, `.level_count.py`; new sets `scorecard\itu_hm_s`, `itu_ld_s`, `itu_hd_s` (seeds 71 to 73, 25 files per level, 0 to -12 dB) | Run and counted |
| S46 | Decode-stage test, 2026-11-19: patch `scorecard\.patch_spreadmode.py` (`JS8_SPREADMODE` bits 1, 2, 4; COPY only) on top of `.patch_spread.py`; scripts `.refine_reach.py`, `.level_count.py`; sets `itu_hm_s`, `itu_ld_s`, `itu_hd_s`, `noise4` | Run and counted |
| S52 | mfsk-core 0.4.3, `src/q65/search.rs` and `src/q65/sync_pattern.rs` (GPL Rust port of WSJT-X Q65). https://docs.rs/crate/mfsk-core/0.4.3/source/src/q65/search.rs | Read for the search method; nothing copied |
| S53 | J. Taylor et al., "Quick-Start Guide to Q65". https://wsjt.sourceforge.io/Q65_Quick_Start.pdf; WSJT-X User Guide 2.6.0. https://wsjt.sourceforge.io/wsjtx-doc/wsjtx-main-2.6.0.pdf | Search summaries only (submode use for Doppler spread) |
| S51 | Wide spread reading test, 2026-11-20: patch `scorecard\.patch_wide.py` (`JS8_SPWIDE`, `JS8_SPWG`, `JS8_SPK`, `JS8_SPLOG`; COPY only) on top of `.patch_lasttry.py`; scripts `.refine_reach.py`, `.level_count.py`, `.speed.py`; new fresh sets `scorecard\itu_hm_g`, `itu_ld_g` (seeds 85, 86, 25 files per level, 0 to -12 dB); decoders `scorecard\bin\dec-widetest` (test copy) with wrappers `dec-w0`, `dec-w2`, and `dec-wide` (built version) with wrapper `dec-widedeep` | Run, counted and timed |
| S50 | Last-try ordering test, 2026-11-20: patch `scorecard\.patch_lt.py` (`JS8_LT` 0 to 3; COPY only) on top of `.patch_lasttry.py`; script `.refine_reach.py`, `.speed.py`; decoders `scorecard\bin\dec-ltdemap` (built version) and wrappers `dec-iddeep`, `dec-ltdeep` | Run, counted and timed |
| S49 | Iterative demapping test, 2026-11-20: patch `scorecard\.patch_id.py` (`JS8_ID` 0 to 4, `JS8_IDIT` round cap, `JS8_IDSYNC` sync minimum, `JS8_IDLOG`; COPY only) on top of `.patch_lasttry.py`; scripts `.refine_reach.py`, `.level_count.py`, `.speed.py`; decoders `scorecard\bin\dec-idtest` (test copy) with wrappers `dec-id0` to `dec-id4`, `dec-id2s10`, `dec-id2s12`, `dec-id2i30`, and `dec-iddemap` (built version) | Run, counted and timed |
| S48 | Fast-fading fix at Fast and Turbo, 2026-11-20: counting copies (`.patch_lasttry.py`) of a962669 (before) and 5ad9bbc (after); scripts `.refine_reach.py`, `.level_count.py` (now honours `MODE`; before this it always decoded as Normal), `.speed.py`; generator compiled fresh from `scorecard\synth_gen.cpp` (the copy in `scorecard\bin` ignores `files=` and `levels=`); new sets `scorecard\bhm_f`, `bld_f`, `bhd_f` (Fast; seeds 91, 92, 95) and `chm_f`, `cld_f`, `chd_f` (Turbo; seeds 93, 94, 96), 25 files per level, 0 to -12 dB | Run, counted and timed |
| S54 | Slow-speed test, 2026-11-19: generator `scorecard\synth_gen.cpp` (new `speed=slow`: 3,840 samples per tone, 30 s, start 0.5 s, Slow sync pattern); sets `scorecard\eflat`, `efade`, `emm`, `ehm`, `ecrowd`, `enoise` (seeds 111 to 116); counting copies (`.patch_lasttry.py`) of 5ad9bbc (before) and 847f8aa (after); scripts `.refine_reach.py`, `.speed.py` (`MODE=E`); wrappers `scorecard\bin\dec-sl0`, `dec-sl1`, `dec-sl0d`, `dec-sl1d` | Run, counted and timed |
| S55 | Slow 10 Hz stage check, 2026-11-19: test-container copies only (nothing in the repo): 847f8aa with `scorecard\.patch_stagediag.py`; a true-frequency-and-time copy (`JS8_TRUTH`, `JS8_ORACLE`, `JS8_OTIME`, `JS8_NOGATE`; patch kept in Claude's scratchpad, not in `scorecard\`); counting copies (`.patch_lasttry.py`) with `kWideReach` 2, 4, 5, 6; fresh sets `/tmp/ehm2`, `/tmp/eld2` (seeds 121, 122, deleted with the container); scripts `.refine_reach.py`, `.level_count.py`, `.speed.py` (`MODE=E`); wrappers `scorecard\bin\dec-r2`, `dec-r4` | Run, counted and timed |
| S56 | WSJT-X `lib/qra/q65/q65.c`, `fadengauss.c`, `fadenlorentz.c`, `q65_subs.c`, `lib/q65_decode.f90`, GitHub mirror master (https://github.com/WSJTX/wsjtx/tree/master/lib/qra/q65); mfsk-core 0.4.3 `src/fec/qra/fading_tables.rs`, `src/fec/qra/q65.rs`, `src/q65/rx.rs` (end of the file as a summary only), `src/q65/protocol.rs`, `src/q65/search.rs` (https://docs.rs/crate/mfsk-core/0.4.3/source/) | Read for the fast-fading window width; research only, nothing copied |
| S57 | WSJT-X `lib/qra/q65/q65.f90` (subroutines `q65_dec0`, `q65_symspec`, `q65_dec_q3`, `q65_dec_q012`, `q65_ccf_22`), `lib/qra/q65/q65_loops.f90`, `lib/q65_decode.f90`, `lib/smo121.f90`, GitHub mirror master (https://github.com/WSJTX/wsjtx) | Read; research only, nothing copied |
| S58 | J. Taylor et al., "Quick-Start Guide to Q65". https://wsjt.sourceforge.io/Q65_Quick_Start.pdf | Search summary only |
| S59 | G. Jourdain, G. Tziritas, Signal Processing 1984 (https://www.csd.uoc.gr/~tziritas/papers/SP-1984.pdf) and ICASSP 1982 (https://www.csd.uoc.gr/~tziritas/papers/ICASSP-1982.pdf); R. Kurth, MIT 1969 (filter-squarer-integrator receiver for Doppler-spread channels); R. S. Kennedy, "Fading Dispersive Communication Channels" (not found); searches on noncoherent MFSK timing and frequency estimation under Doppler spread, 2026-11-20 | Search summaries and abstracts only |
| S60 | Fit smoothing and weak-sync rescue test, 2026-11-20: test-container copies of 3fbf2c3 + `.patch_lasttry.py` with `patch_fsmo.py` (`JS8_FSMO`, `JS8_FSMOSPEED`), `patch_fgate.py` (`JS8_FGATE`, `JS8_FLOG`), `patch_wsync.py` (`JS8_WSYNC`, `JS8_WLOG`) and `patch_oracle.py` (true frequency and time), kept in Claude's scratchpad; sets as in S54 plus `/tmp/ehm2`, `/tmp/eld2`, `/tmp/ehm3`, `/tmp/eld3` (seeds 121, 122, 131, 132; deleted with the container), the Normal-speed sets, `itu_*_s/_f/_g`, Fast and Turbo sets; scripts `.refine_reach.py`, `.level_count.py`, `.speed.py`; wrappers `scorecard\bin\dec-cb0`, `dec-cb1`, `dec-cb5` | Run, counted and timed |
| S61 | Retry design test, 2026-11-20: test-container copy of 3fbf2c3 + `.patch_lasttry.py` + `patch_fsmo.py`, `patch_fgate.py`, `patch_wsync.py`, `patch_fretry.py` (`JS8_FRETRY`; Claude's scratchpad); sets as in S60; original decoder `scorecard\bin\dec-orig` for the time ratio; wrappers `scorecard\bin\dec-rt0`, `dec-rt5`, `dec-rta`, `dec-rt3` | Run, counted and timed |
| S62 | Original-vs-ours test, 2026-11-20: `scorecard\bin\dec-orig` (cba17f3) against 798e6ce (Normal and `--deep`) on 44 sets, every speed; scripts `scorecard\.level_count.py` (counts), `.speed.py` (crowded time, one file at a time); results page `docs\decoder-vs-original.html` | Run, counted and timed |
| S63 | Deep retry timing and skip test, 2026-11-20: timed copy (`patch_pt2.py`, `patch_same.py`, `patch_same2.py`, Claude's scratchpad; time per pass, first attempt against retry, retries landing on the first attempt's fit); counting copies (`.patch_lasttry.py`) of 798e6ce and the change; `.refine_reach.py`, `.cmp_exact.py`, `.speed.py` on the Normal- and Slow-speed sets | Run, counted and timed |
| S64 | Give-up rule test, 2026-11-20: logging copy (`patch_bplog.py`, Claude's scratchpad: failed checks per round for every decoding call, 134,512 calls, Deep, `crowd60 ffade2 fflat2 ecrowd efade`); rule copy (`patch_gu.py`: `JS8_GU_R`, `JS8_GU_T`) + `.patch_lasttry.py`; `.refine_reach.py`, `.speed.py`. Paper text extracted locally from the saved PDF of [S21] | Run, counted and timed |
| S65 | Damping test, 2026-11-20: copy with `patch_damp.py` (Claude's scratchpad; `JS8_DAMP` = γ, both message directions) + `.patch_lasttry.py`; every Normal-, Slow-, Fast- and Turbo-speed set; fresh sets made for this test, seeds 151 to 155 (`/tmp` in the test container, not kept: fading 1 Hz/2 ms, fade-free, 10 Hz/3 ms, 60 signals per file, Fast fading); `.refine_reach.py`, `.speed.py`. Damping form read from [S23] section II-A (ar5iv HTML) | Run, counted and timed |
| S66 | M. Fossorier, R. Palanki, J. Yedidia, "Iterative Decoding of Multi-step Majority Logic Decodable Codes", MERL TR2003-107 (Turbo Codes symposium 2003), https://www.merl.com/publications/docs/TR2003-107.pdf ; revised as R. Palanki, M. Fossorier, J. Yedidia, IEEE Transactions on Communications, vol. 55, no. 6, June 2007, pages 1099 to 1102, MERL TR2007-038, https://www.merl.com/publications/docs/TR2007-038.pdf | Read in full (both) |
| S67 | M. G. Stepanov, M. Chertkov, "Improving Convergence of Belief Propagation Decoding", arXiv cs/0607112, 2006. https://ar5iv.arxiv.org/html/cs/0607112 | Text read in full; figures are images, captions and text only |
| S68 | M. Pretti, "Lowering the error floor of Gallager codes: a statistical-mechanical view", arXiv 1407.0521, 2014. https://ar5iv.labs.arxiv.org/html/1407.0521 | Text read in full |
| S69 | V. Garcia Satorras, M. Welling, "Neural Enhanced Belief Propagation on Factor Graphs", AISTATS 2021, PMLR vol. 130. https://proceedings.mlr.press/v130/garcia-satorras21a/garcia-satorras21a.pdf | Read in full |
| S70 | WSJT-X 2.7.0 (Debian wsjtx 2.7.0+repack-1), `lib/ft8/bpdecode174_91.f90` and `lib/ft8/decode174_91.f90`. https://sources.debian.org/src/wsjtx/2.7.0%2Brepack-1/lib/ft8/bpdecode174_91.f90 | Both files read in full; `platanh` and `osd174_91` not read |
| S71 | Damping build check, 2026-11-20: working tree with `kDamping = 0.1f` in `belief_propagation` + `.patch_lasttry.py` (counting), the same without the patch (tests, timing), and HEAD 7850950 (before damping, timing); `.refine_reach.py` on all six groups in both modes, `.speed.py` on `bcrowd` (`MODE=B`) and `ccrowd` (`MODE=C`) with `bin/dec-orig`; ctest 19 tests | Run, counted and timed |
| S72 | Original-vs-ours re-run, 2026-11-20: 2428ff6 (Normal and `--deep`) on the 44 sets of [S62] with `.level_count.py` (via a copy of the S62 script without the original); crowded time `.speed.py` on `crowd60`, `bcrowd`, `ccrowd`, `ecrowd` with `bin/dec-orig` | Run, counted and timed |
| S47 | Built spread reading, 2026-11-19: patch `scorecard\.patch_spreadgate.py` (`JS8_SPMIN`, `JS8_SPSYNC`; COPY only), `.patch_lasttry.py` (now also for 11 passes); scripts `.refine_reach.py`, `.speed.py`; fresh sets `scorecard\itu_hm_f`, `itu_ld_f` (seeds 81, 82); decoders `scorecard\bin\dec-gap25` (before), `dec-spread` (first version), `dec-spread2` (built) | Run, counted and timed |
| S73 | T. Sokcevic (CE3TSK), "Deterministic Ensemble Decoding for FT8 and FT4: Re-Reading the Same Audio, and the Runtime Split That Pays for It", August 2026. https://ce3tsk.com/download/JTDX_CONTEST_DECODER_PAPER.pdf (derivative of JTDX, GPL) | Read in full (text extracted locally with pdftotext) |
| S74 | F. Krieg, J. Clausius, M. Geiselhart, S. ten Brink, "A Comparative Study of Ensemble Decoding Methods for Short Length LDPC Codes", arXiv 2410.23980, 2024. https://arxiv.org/html/2410.23980 | Text read in full; gains are in figures only |
| S75 | LogLab (K9KSU), pull request #71, "FT8 decoder: follow drift, validate by differential coherence, gate deep decodes by evidence". https://github.com/ckarc/LogLab/pull/71 (AGPL-3.0) | Description and commit messages read; code and linked write-up (404) not read |
| S76 | LogLab pull requests #68, "FT8 decoder stage 3, a coherent lock and a phase-coherence check", and #73, "classify the channel, combine symbols to suit it, and lock through fading". https://github.com/ckarc/LogLab/pull/68 , https://github.com/ckarc/LogLab/pull/73 (AGPL-3.0) | Descriptions and commit messages read; code not read |
| S77 | A. I. Vila Casado, M. Griot, R. D. Wesel, "Informed Dynamic Scheduling for Belief-Propagation Decoding of LDPC Codes", arXiv cs/0702111, 2007. https://ar5iv.labs.arxiv.org/html/cs/0702111 | Text read in full; figures not read |
| S78 | WSJT-X user guide, `doc/user_guide/en/decoder_notes.adoc` (AP decoding), GitHub mirror master. https://raw.githubusercontent.com/WSJTX/wsjtx/master/doc/user_guide/en/decoder_notes.adoc | Read in full |
| S79 | Search summaries only, 2026-11-20: S. Franke, J. Taylor, JT65 soft-decision decoder, QEX May/June 2016; C. Yue et al., "A Revisit to Ordered Statistics Decoding", arXiv 2004.04913; C. Herzet, N. Noels et al., "Code-Aided Turbo Synchronization", Proc. IEEE 2007; T. Hehn et al., multiple-bases BP, arXiv 0905.0079; BP-LED, arXiv 1705.09507; A. Buchberger et al., pruned neural BP, arXiv 2001.07464; A. Savard group, LDPC under impulsive noise (WCNC 2019, PIMRC 2018); ft8coder 0.5.0 documentation (docs.rs); Rhizomatica hermes-radio-daemon pull request #74; arXiv 2003.11233 (CRC-aided hybrid decoding, OSD distance threshold); MIL-STD-188-141 ALE summaries | Search summaries only |
| S80 | L. Quesada, "The LQ Digital Mode Family: Protocol Architecture and Reference Specification for Weak-Signal Communications", arXiv 2609.06427v4, 2026 | Receiver sections searched in the extracted text |
| S81 | Fit tests, 2026-11-20: copies of 4124f83 with `scorecard\.patch_oracle2.py` (`JS8_TRUTH`, `JS8_ORACLE`, `JS8_OTIME`: true frequency and start time) and `scorecard\.patch_fitdiag.py` (`JS8_FSTEP` frequency step, `JS8_TWIN` time window, `JS8_REFIT` 1 = time again then frequency again, 2 = WSJT-X version), plus `.patch_lasttry.py` for counting; `scorecard\.orpar.py` (true-signal runs), `.refine_reach.py` (`SETS=`, `MODE=`) on the Normal-speed, Fast, Turbo, Slow and 10 Hz sets, `.speed.py` on `crowd60`, `bcrowd`, `ccrowd`, `ecrowd` with `bin/dec-orig` | Run, counted and timed |
| S82 | WSJT-X `lib/ft8/ft8b.f90`, GitHub mirror master (https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8/ft8b.f90), lines 102 to 152 (time search, frequency search, second time search) | Read; research only, nothing copied |
| S83 | WSJT-X `lib/ft8/sync8.f90`, GitHub mirror master (https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8/sync8.f90), lines 28 to 50 and 123 (candidate spectra: one symbol of audio in a two-symbol FFT; candidate time) | Read; research only, nothing copied |
| S84 | Heartbeat-hint test, 2026-11-20: generator copy `scorecard\.patch_hbgen.py` (`heartbeat` mode; seeds 9101 Normal speed, 9121 Fast, 9122 Turbo, 9123 Slow; noise 9102, 9103 (2,000 files), 9211, 9212, 9213); decoder copy of both fit fixes plus `scorecard\.patch_hbhint.py` (`JS8_HBHINT`; prints `HREACH`, `HOK`); runner `scorecard\.hb_run.py` (`MODE=`, `SETTINGS=`, `NOISE_ONLY=`); crowded time on the first 5 files of `crowd60`, `bcrowd`, `ccrowd`, `ecrowd` with wrappers `scorecard\bin\dec-hb1`, `dec-hb2`, `dec-hb1d`, `dec-hb2d` | Run, counted and timed |
| S85 | Time-fit build check, 2026-11-21: `scorecard\.wrong_list.py` (each wrong message with its result line) on the Slow sets and fresh `eflat3`, `efade3`, `emm3`, `ecrowd3`, `enoise3` (seeds 131 to 135) with `.refine_reach.py`; 4f21eb5's working tree built and ctest (19 tests); counting copy (`.patch_lasttry.py`) on all five groups in both modes; `scorecard\.vs44.py` (the 44 sets of [S62], both modes); `.speed.py` on `crowd60`, `bcrowd`, `ccrowd`, `ecrowd` with `bin/dec-orig` | Run, counted and timed |
| S86 | Harsh-audio test, 2026-11-21: generator `scorecard\synth_gen.cpp` with new `drift=` and `clock=` options (identity check: `ecrowd3`, `ffade` remade byte for byte); sets `scorecard\<base>_d`, `_c`, `_dc` for the 12 bases (same seeds as the bases); runner `scorecard\.harsh.py`; decoders `bin\dec-orig` (cba17f3), 2428ff6 and 4f21eb5. Web sources: G4WJS, wsjt-devel 2018-04-06 (https://sourceforge.net/p/wsjt/mailman/message/36286016) and the reply in the same thread (https://sourceforge.net/p/wsjt/mailman/message/36286180); Hermes-Lite drift thread (https://groups.google.com/g/hermes-lite/c/vD_hmoyAa9A); FT8 operating tips on DT (https://www.scribd.com/document/626669820/FT8-Hinson-Tips-for-HF-DXers); wsjt-devel 2025-05-25 (https://sourceforge.net/p/wsjt/mailman/message/59187698); baudline sample-rate page (https://baudline.com/solutions/sample_rate/index.html) | Search summaries read; run and counted |
| S87 | Live KiwiSDR test, 2026-11-21: kiwiclient v1.11 (https://github.com/jks-prv/kiwiclient, master), KiwiSDR server source (https://github.com/jks-prv/Beagle_SDR_GPS: `config.h`, `rx/rx_sound.cpp`, `CHANGE_LOG`), station list http://rx.linkfanel.net/kiwisdr_com.js (843 active stations), KiwiSDR web client `kiwisdr.min.js` (websocket address), JS8Call-improved `JS8_Main/FrequencyList.cpp` (band dial frequencies) and `JS8_Mode/DecodedText.cpp` (frame-to-text order); tool `scorecard\live\` | kiwiclient netcat, resampler and redirect code read; Kiwi source read in part; live run and counted |
| S88 | Real-traffic test, 2026-11-21: generator `scorecard\real_gen.cpp` (700 messages built by `build_message_frames` in `src\protocol\varicode_frames.cpp`; seed 2101), run script `scorecard\.real_gen_all.sh`, 48 sets `scorecard\r[nfts]_*`; decode script `.real_dec.py` (decoded frames in `scorecard\real_out\`), counting scripts `.real_count.py`, `.real_sum.py`, `.real_level.py`; decoders `scorecard\bin\dec-orig` (cba17f3) and 4f21eb5 | Run and counted |
| S89 | Desktop decoder on the real-traffic test, 2026-11-21: JS8Call-improved commit `0130e04` (fetched in the test container, not kept), test program `scorecard\desk_ref.cpp` built to `scorecard\bin\dec-desk`; run with `.real_dec.py desk bin/dec-desk` (env `BATCH=20`, `EST_MULT=1.2`, crowded Normal/Fast/Turbo re-run with `EST_MULT=3`); counts `scorecard\real_out\count3.txt`, summary `.real_sum3.py` to `real_out\sum3.txt`, page tables `.real_html3.py` | Run and counted |
| S90 | JS8Call-improved v3.0.3 release on the real-traffic test, 2026-11-21: tag `v3.0.3` (commit `4c592bd`, published 2026-07-13), fetched in the test container, not kept; test program `scorecard\desk_ref.cpp` built to `scorecard\bin\dec-v303`; run with `.real_dec.py v303 bin/dec-v303` (env `BATCH=20`, `EST_MULT=1`); counts `scorecard\real_out\count_v303.txt`, summary `.real_sum3.py` (env `DESK=v303 COUNT=real_out/count_v303.txt`) to `real_out\sum_v303.txt`, page `.real_html3.py`, `.real_splice5.py` | Run and counted |
| S91 | Decoder audit and v3.0.3 subtraction fix, 2026-11-22: JS8Call-improved tag `v3.0.3` (commit `4c592bd`) files `JS8_Mode/JS8.cpp`, `JS8_Mode/soft_combiner.h`, `JS8_Mode/ldpc_feedback.h`, `JS8_Mode/JS8Submode.cpp`, `JS8_UI/mainwindow.cpp`, `JS8_UI/WideGraph.cpp`; JS8Call-improved commit `691bdb4` (https://github.com/JS8Call-improved/JS8Call-improved/commit/691bdb4), pull request 372 (https://github.com/JS8Call-improved/JS8Call-improved/pull/372), release list and `master` commit list for `JS8_Mode/JS8.cpp` (GitHub API, 2026-11-22); saved live results `scorecard\live\results\live.jsonl` (PC) and the VPS copy; saved audio `/tmp/live_dump.bin` in the js8live machine; test copies in that machine's `/tmp` (`v303_plain`, `v303_fix`, `v303_theirs`); `scorecard\live\v303-fix-691bdb4.diff`, `setpass.py`, `patch_page_fix.py` | v3.0.3 files read at the lines named; commit 691bdb4 read in full (204 lines); counts made from the saved results; decodes run |
| S92 | Live test results, VPS copy: `/home/w3bguru/js8live/results/live.jsonl` (8,600 lines; rows after the last `reset` line, 2026-11-22 02:05:47 UTC, to 14:21 UTC), copied read-only over SSH 2026-11-22; live counts from https://floople.ca/js8core-testing/api/state. Counting scripts `an1.js`, `an2.js`, `an3.js` in Claude's scratchpad (not kept). Code read: `src\decoder\legacy_decoder.cpp` (`build_hints`, hint retry), `src\engine\callsign_hints.hpp`, `include\js8core\decoder_state.hpp` | Counted |
| S93 | WSJT-X `lib/ft8/ft8_a7.f90` and `lib/ft8_decode.f90`, GitHub mirror master (https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8/ft8_a7.f90, https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8_decode.f90) | Both fetched in full and read through a fetch report; `sync8d`, `genft8`, `ft8_params.f90` not read; research only, nothing copied |
| S94 | JS8Call-improved: commit list for `JS8_Mode/JS8.cpp` (https://github.com/JS8Call-improved/JS8Call-improved/commits/master/JS8_Mode/JS8.cpp), releases page, commits `d1555d4`, `9451a65`, `dab17d6`, `a867d22`, `691bdb4`, `873784e`; file check at `0130e04` and `v3.0.3` (raw.githubusercontent.com, HTTP 200 / 404) | Six commit pages read through a fetch report (title-only messages; methods taken from the diffs and code comments); 8 later commits not opened; pull request 372 not opened; GPL, idea only |
| S95 | WSJT-X `lib/ft8/decode174_91.f90`, `lib/ft8/osd174_91.f90`, `lib/ft8/ft8b.f90`, GitHub mirror master | All three fetched in full and read through a fetch report (`Keff`, `maxosd`, `zsave`, `ndeep` table, acceptance tests); research only, nothing copied |
| S96 | W. Zhou, M. Lentmaier, "Improving Short-Length LDPC Codes with a CRC and Iterative Ordered Statistic Decoding", CISS 2019, DOI 10.1109/CISS.2019.8693053. https://lup.lub.lu.se/search/files/64662934/ciss_2019_final_upload.pdf | Text read in full (extracted locally with pdftotext); figures not read |
| S97 | J. Liang, X. Ma, "A Random Coding Approach to Performance Analysis of the Ordered Statistic Decoding With Local Constraints", arXiv 2401.16709, 2024; T. Akyıldız, H. Mahdavifar, "Cost-Aware Neural Early Stopping for Local Constraint OSD Decoders", arXiv 2603.20385, 2026; G. Li, X. Yu, "Deep learning based enhancement of ordered statistics decoding of short LDPC codes", arXiv 2307.06575, 2023 | Read through a fetch report: first paper to its section III-A, later parts as a summary; figure values not readable in any of the three |
| S98 | L. Szczecinski, "Linear Correction of Mismatched L-values in BICM receivers", arXiv 1111.7265, 2011; J. Wu, M. El-Khamy, J. Lee, I. Kang, "BICM Performance Improvement via Online LLR Optimization", arXiv 1303.4452 (IEEE WCNC 2013); T. T. Nguyen, L. Lampe, "Bit-Interleaved Coded Modulation With Mismatched Decoding Metrics" (https://people.ece.ubc.ca/lampe/Preprints/BICM_mismatch.pdf) | Wu et al. read in full except figures; Szczecinski to its section III-B, later parts as a summary; Nguyen and Lampe not read |
| S99 | "Joint Iterative Detection and Decoding in the Presence of Phase Noise and Frequency Offset", IEEE Transactions on Communications, vol. 55, no. 1, January 2007 (https://www.tlc.unipr.it/colavolpe/papers/j31.pdf); G. Colavolpe, A. Modenini, "Iterative carrier synchronization in the absence of distributed pilots for low SNR applications" (University of Parma repository); "Carrier and Timing Synchronization of BPSK via LDPC Code Feedback" (UCLA, https://escholarship.org/uc/item/7hq4m54) | Result sentences only, searched in locally extracted text; author list of the first and third not checked |
| S100 | Y. Mestrah, A. Savard, A. Goupil, G. Gelle, L. Clavier, "Robust and Simple Log-Likelihood Approximation for Receiver Design" and "Blind Estimation of an Approximated Likelihood Ratio in Impulsive Environment" (https://pro.univ-lille.fr/fileadmin/user_upload/pages_pros/anne_savard/publi/wcnc_2019.pdf, .../pimrc_2018.pdf); H. Barka et al., "An LLR-Based Receiver for Mitigating Bursty Impulsive Noise With Unknown Distributions", IEEE Open Journal of the Communications Society, vol. 5, 2024, DOI 10.1109/OJCOMS.2024.3467385 | Mestrah et al.: result sentences only, searched in locally extracted text; Barka et al.: title and reference details only |
| S101 | WSJT-X release notes (https://sources.debian.org/src/wsjtx/2.6.1%2Brepack-1/Release_Notes.txt; 2.6.0-rc1 and rc5 entries on 'a7') and wsjt-devel announcements 37668555, 37683856, 37696766; web searches 2026-11-22 for a7 gain figures, Q65 list decoding gain, and coherent FT8 decoding gain | Release-note a7 lines read as a summary only (wording not verified); the three announcements read, nothing on a7; searches found no gain figure |
| S102 | JS8Call-improved tag `v3.0.3` `JS8_Mode/JS8.cpp` (file-level `NP2 = 2812` line 197; per-speed `NP2 = NN * NDOWNSPS`; `DecodeMode` symbol reading and sync check lines 1150 to 1445; `m_enableFreqTracking`/`m_enableTimingTracking` default true lines 1082 to 1083), raw.githubusercontent.com; WSJT-X `lib/ft8/ft8b.f90`, `sync8d.f90`, `ft8_downsample.f90`, GitHub mirror master; upstream JS8Core `main` `src/decoder/legacy_decoder.cpp` and `decoder_tables.hpp` | Fetched 2026-11-22 to Claude's scratchpad, the lines named read; GPL, idea only, nothing copied |
| S103 | Read-length test, 2026-11-22, in the test machine (`js8score`, removed after): clips `20261122-021200_...` and `20261122-023900_...` copied from the VPS; scratchpad scripts `clip2wav.py`, `patch_stage2.py`, `patch_wsmin.py`, `patch_rows.py`, `blockfit.py`, `patch_readn.py` (Normal-speed runs), `patch_readn2.py` (v3.0.3 rule, other speeds), `cmp2.py`, `findlost.py`, `dtbias.py`, results `syn_results.txt`, `rn_results.txt`, `other_results.txt`, `other_chances.txt` (scratchpad, not kept); `scorecard\.patch_lasttry.py` and `.lasttry_run.py` for chances | Run and counted |
| S104 | Real-traffic re-run, 2026-11-22: 4e9ecd2 built in the test machine; `scorecard\.real_dec.py ours`, `.real_count.py orig v303 ours ours_old`, `.real_sum3.py` (env `DESK=v303`) run from a test-machine folder linking the 48 `scorecard\r[nfts]_*` sets and the saved `real_out\*.orig.tsv`, `*.v303.tsv`, `*.ours.tsv` (as `ours_old`); new decodes, counts and summary kept as `real_out_4e9ecd2\ours_new.tar` in Claude's scratchpad (not in `scorecard\real_out\`) | Run and counted |
| S105 | Live switch and replay, 2026-11-22: `js8live` container, `/opt/js8live_ours_4e9ecd2` (sha256 e05576c9...0bba) copied to the VPS `~/js8live/bin/js8live_ours`; `scorecard\live\replayclip.py` on the clips of [S103]; `src\engine\engine.cpp` `slot_ready` and `build_slot_plans`, `src\protocol\submode.cpp` `kDefaults`; JS8Call-improved tag `v3.0.3` `JS8_UI/mainwindow.cpp` (`isDecodeReady`, the `JS8_USE_EXPERIMENTAL_DECODE_TIMING` switch, `decodeEnqueueReadyExperiment`) and `JS8_Mode/JS8Submode.cpp` (`samplesNeeded`), read in the `/src/v303` copy | own run and source reading |
| S106 | Heartbeat-reply test, 2026-11-22, test machine `js8kf` (removed after), decoder `4e9ecd2`. Tools in `scorecard\` (not committed): `.patch_kfgen.py` (generator copy: `hbreply`, `heard=`, `answered=`, `allunheard`), `.patch_kf.py` (decoder copy: `JS8_KF` list matching, `JS8_KF_HINT` answered-station hint, `JS8_KF_LOG`), `.patch_kfat.py` (`JS8_KF_AT` added tries at a known frequency and time), `.kf_run.py`, `.kf_sweep.py`, `.kf_tail.py`, `.kf_score.py`. Sets made in the test machine and not kept: 16 × 2 set seed 201, 64 × 3 set seed 203, 5,000 not-listed replies seed 203 `allunheard`, 50,000 not-listed replies seed 204, 2,000 noise files seed 301; kept sets used: `noise4`, `rn_flat`, `crowd60`. Real-reply facts: scratchpad `an4.js` on the VPS `live.jsonl` copy of [S92]; frame types from the 7 Normal-speed clips in `scorecard\live\results\clips` decoded with `js8core-wav-decode-test --records` | own runs |
| S107 | Reading-scale test, 2026-11-22, test machine `js8kf`, decoder `4e9ecd2`. Tools in `scorecard\` (not committed): `.patch_sc.py` (prints readings × true bit sign, `JS8_SC_TRUTH`), `.sc_run.py`, `.sc_fit.py` (best factor per group of bits); `.patch_spf.py` (`JS8_SPF` plain spread reading factor, `JS8_SPFW` wide), `.set_count.py` (right, wrong, wrong-message chances and time per set; `GLOB`, `MODE`, `PAR`), with `.patch_lasttry.py` for the chances. Fresh sets `fflat4` (seed 14), `ffade4` (seed 14, fade=1,2), `crowd4` (seed 34, 60 signals) made in the test machine and not kept | own runs |
| S108 | CRC-inside test, 2026-11-22, test machine `js8kf`, decoder `4e9ecd2`. Tools in `scorecard\` (not committed): `.patch_crcin.py` (`JS8_CRCIN` = CRC bits inside the last-try search, on a copy of `src\decoder\ldpc.cpp`), `.patch_ltlim.py` (`JS8_LTD`, `JS8_LTGAP` acceptance limits), `.patch_lasttry.py`, `.set_count.py`; 2,000 fresh noise files seed 301 | own runs |
| S109 | Real-traffic re-run, 2026-11-22: 803477b built in the test machine `js8rt` (removed after); `scorecard\.real_dec.py ours`, `.real_count.py orig v303 ours`, `.real_sum3.py` and `.real_html3.py` (env `DESK=v303`) run from a test-machine folder linking the 48 `scorecard\r[nfts]_*` sets and the saved `real_out\*.orig.tsv`, `*.v303.tsv`; page tables put in by `.real_splice6.py`; new decodes, counts, summary and page tables kept in `scorecard\real_out_803477b\` (not committed) | Run and counted |
| S110 | Live switch, 2026-11-22: `js8live` container, `/opt/js8live_ours_803477b` (sha256 51c7538e...f591) copied to the VPS `~/js8live/bin/js8live_ours`; `scorecard\live\replayclip.py` on the two clips of [S103], copied from the VPS `results/clips/`; the VPS page's `api/state` 90 s after the restart | own run |
| S111 | T. Sokcevic (CE3TSK), "The FT8 decoder of the JTDX CE3TSK fork: How it works, what changed, the presets", 6 September 2026. https://ce3tsk.com/FT8_DECODER.pdf (derivative of JTDX, GPL) | Text extracted locally with pdftotext (1,435 lines): lines 1 to 720 read in full, the rest searched by keyword; idea only |
| S112 | T. Sokcevic (CE3TSK), "JTDX CE3TSK fork: Improvements for WW Digi 2026", 3 November 2026. https://ce3tsk.com/IMPROVEMENTS_WW_DIGI_2026.pdf ; document list at https://ce3tsk.com/download/index.html | Text extracted locally (2,185 lines): items 1 to 36, 46, 47, 54, 71 and 75 read in full; the other items by title only; the "project notes" it cites are not published |
| S113 | WSJT-X `lib/ft8/subtractft8.f90` and `lib/ft8/ft8b.f90` (the call to it), GitHub mirror master. https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8/subtractft8.f90 | Both fetched in full and read through a fetch report; `peakup` not read; research only, nothing copied |
| S114 | WSJT-X `lib/wsprd/wsprd.c` (K9AN, K1JT), GitHub mirror master. https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/wsprd/wsprd.c | Fetched in full (58,332 characters) and read through a fetch report; `fano`, `osdwspr_`, `unpk_` not read; research only, nothing copied |
| S115 | R. Morris (AB1HL), ft8mon, `ft8.cc` and `README.md`. https://raw.githubusercontent.com/rtmrtmrtmrtm/ft8mon/master/ft8.cc | Fetched in full (84,766 characters) and read through a fetch report; the LDPC, last-try and Python parts are in other files, not read; no licence stated, idea only |
| S116 | A. Jiang, Y. Li, J. Bruck, "Error Correction through Language Processing", ITW 2015 (https://people.engr.tamu.edu/ajiang/Publications/2015/ITW2015.pdf); P. Upadhyaya, A. Jiang, "On LDPC Decoding with Natural Redundancy", Allerton 2017 (.../2017/Allerton_LDPC_NR.pdf); A. Jiang, "Machine Learning and Algorithmic Techniques for Error Correction", ITA 2018 (.../2018/ITA_2018.pdf) | Text extracted locally; only the lines matching search words were read (setup, word-list method, the 438,128-to-4 example); result figures not read |
| S117 | C. Yue, B. Vucetic, Y. Li, "Semantic Ordered Statistics Decoding", arXiv 2605.02296, May 2026; Hao, Yue, Liu, Vucetic, Li, "Semantic Error Correction and Decoding for Short Block Codes", arXiv 2604.22269v2, April 2026 | Read through a fetch report: method sections in full; result sections and timings as a summary only |
| S118 | Our code at `adecb72`: `src\decoder\legacy_decoder.cpp` (`build_subtraction_filter` lines 422 to 449, `find_candidates` lines 622 to 764, `subtract_reference` lines 1559 to 1599), `src\decoder\decoder_tables.hpp` (lines 28, 31, 33), `src\protocol\varicode_frames.cpp` (lines 514 to 541) | Read at the lines named |
| S119 | Y. Tsukuura (JP1LRT), "Understanding FT8 Decoder Settings in WSJT-X 3.1 improved", March 2026, corrected April 2026. https://www.asahi-net.or.jp/~vj5y-tkur/ft8/wsjtx_31improved_article_en.html | Read in full through a fetch report; settings and timing only, no decoder methods or measurements |
| S120 | D. Torrieri, S. Cheng, M. C. Valenti, "Robust Frequency Hopping for Interference and Fading Channels", IEEE Transactions on Communications, vol. 56, no. 8, August 2008, from page 1343, DOI 10.1109/TCOMM.2008.060549. Copy from Rob: `docs\torrieri2008.pdf` | Text extracted locally with pdftotext and read in full; figures (images) not read: pdftoppm is not installed |
| S121 | D. Gündüz, M. A. Wigger, T.-Y. Tung, P. Zhang, Y. Xiao, "Joint Source-Channel Coding: Fundamentals and Recent Progress in Practical Designs", arXiv 2409.17557v1, September 2024. https://arxiv.org/html/2409.17557v1 (link from Rob) | Read through two fetch reports: abstract, section II-E3 to the end of section III, section V and references 2 to 268 in full; section I, section II-A to II-E2 and most of section IV not read |
| S122 | S. Heinen, P. Vary, "Source-Optimized Channel Coding for Digital Transmission Channels", IEEE Transactions on Communications, vol. 53, no. 4, April 2005 (first page 592). Copy from Rob: `docs\heinen05.pdf` | Text extracted locally; abstract, introduction and the comparison with source-controlled channel decoding read; the code design sections searched by keyword only |
| S123 | J. Hagenauer, "Source-controlled channel decoding", IEEE Transactions on Communications, vol. 43, no. 9, September 1995, pages 2449 to 2457 (not read: no free copy; abstract through a search summary only); J. Hagenauer, US patent 5,511,081, "Method for source-controlled channel decoding by expanding the Viterbi algorithm", filed 1993, published 1996. https://patents.google.com/patent/US5511081 | Patent read through a fetch report: first 39,948 of 63,079 characters in full, the rest as a summary; several formulas not displayed |
| S124 | A. Abrardo, "Performance bounds and codes design criteria for channel decoding with a-priori information", arXiv 0711.1986. https://ar5iv.labs.arxiv.org/html/0711.1986 | Read through a fetch report: first 39,948 of 76,344 characters in full (model, decoder formula, the no-code case); the convolutional, turbo and long-code results as a summary only |
| S125 | Lead 4 count, 2026-11-22: VPS `/home/w3bguru/js8live/results/live.jsonl` (17,128 row lines, copied read-only with scp at about 23:06 UTC) and PC `scorecard\live\results\live.jsonl` (3,796 row lines; the same live test, earlier hours, so not independent); script `scorecard\.lead4_bits.py` (copy of the scratchpad script; 0.8 s) | Counted |
| S126 | Lead 1 test, 2026-11-22: test copy of 803477b with `scorecard\.patch_fl.py` + `.patch_lasttry.py`, counter `scorecard\.set_count.py`, table `scorecard\.fl_sum.py`; container `js8fl` (removed); new crowded sets from `synth_gen` seeds 401 to 403, 411 to 413, 421 to 428 (not kept) | Tested |
| S127 | Live-vs-replay check, 2026-11-23: the 10 VPS clips (local copies), replayed in the `js8live` container with a scratchpad copy of `replayclip.py` that moves every stamp by a set number of ms and prints DT (`replay_shift.py`; 147 replays, about 75 s each, limit 95 s, all finished); programs `/opt/js8live_ours` (= 4f21eb5), `/opt/js8live_ours_4e9ecd2`, `_803477b`, `_f1e6ca9`, `/opt/js8live_orig`; VPS `results/live.jsonl` (21,549 lines, read-only copy) and clip stamps read over SSH; `src\engine\engine.cpp` `submit_capture`, `align_ring`, `slot_ready`, `enqueue_decode`, `decode_loop`, `src\decoder\legacy_decoder.cpp` `ChannelDecoder`, `scorecard\live\server.py` `SampleClock`, `audio_pump`, `v303_feeder`, read | Own run and source reading |
| S128 | Period timing, 2026-11-23: JS8Call-improved tag `v3.0.3` (4c592bd) `JS8_Mode/Detector.cpp` (`clear`, `resetBufferPosition`, `writeData`, `secondInPeriod`), `JS8_Include/commons.h`, `JS8_UI/mainwindow.cpp` (`onDriftChanged`, `setTRPeriod`), `JS8_Mainwindow/UI_Constructor.cpp`, read in the `js8live` container's `/src/v303`; our `src\engine\engine.cpp` (`submit_capture`, `align_ring`, `set_time_drift_ms`); test feed scratchpad `stamp_test.py` through `/opt/js8live_ours_f1e6ca9` on `scorecard\rn_flat\S-06_0.wav` to `S-06_5.wav`; VPS `journalctl -u js8live` 23:10 to 23:45 UTC 2026-11-22 | Own run and source reading |
| S129 | Live test time-line fix, 2026-11-23: `scorecard\live\server.py` (`audio_pump`, `FEED_TOL_S`, `FEED_JUMP_S`), checked with scratchpad `feed_test.py` (old and new `audio_pump`, 4 made-up arrival patterns, under 2 s each) and `replay_shift.py` through `/opt/js8live_ours_f1e6ca9` in the `js8live` container; uploaded to the VPS `~/js8live/server.py` 02:33:46 UTC, service restarted with `pkill`, back at 02:33:51 | Own run |
| S130 | Real-traffic re-run, 2026-11-23: `f1e6ca9` (working tree at `afdd9f4`, decoder source identical to `f1e6ca9`) built in the test machine `js8rt` (removed after); `scorecard\.real_dec.py ours` (second pass `EST_MULT=1.3` for the 34 sets not done), `.real_count.py orig v303 ours`, `.real_sum3.py` and `.real_html3.py` (env `DESK=v303`), page tables put in by `.real_splice6.py`; comparison with the `803477b` run and the wrong-frame list by scratchpad `cmp_runs.py` and a one-off script; decodes, counts, summary, page tables and both run logs kept in `scorecard\real_out_f1e6ca9\` (not committed) | Run and counted |
| S131 | The 9 new wrong frames, 2026-11-23: test copies of `f1e6ca9` and `803477b` (`legacy_decoder.cpp` from `git show`, with `decoder_tables.hpp` for 803477b) patched by scratchpad `patch_accept.py` (based on `scorecard\.diag_wrong.py`: an ACCEPT line with outer pass, decoder pass, hard errors, sync, frequency, offset, ratio and runner-up gap), built in the test machine `js8dg` (removed after); scratchpad `wrong_pass.py` (nearest real signals) and `wrong_pass2.py` (exact match of each decode to its accept line) on the 21 files; both copies reproduce the saved decodes on all 42 file runs | Run and counted |
| S132 | Other decoders, 2026-11-23: WSJT-X `lib/ft8_decode.f90`, `lib/ft8/ft8b.f90`, `lib/ft8/sync8.f90`, GitHub mirror master (https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8_decode.f90 and the same folder); ft8_lib `demo/decode_ft8.c` [S2]; JS8Call-improved tag `v3.0.3` `JS8_Mode/JS8.cpp` and `JS8_Mode/soft_combiner.h` (https://raw.githubusercontent.com/JS8Call-improved/JS8Call-improved/v3.0.3/JS8_Mode/soft_combiner.h; `soft_combiner.cpp` does not exist, HTTP 404; the header holds every method); CE3TSK [S112] items 34 and 46 | Read through fetch reports (CE3TSK from the local text copy); research only, nothing copied |
| S133 | Last-try position rule, 2026-11-23: test copies of `f1e6ca9` patched by scratchpad `patch_accept.py` (count), `patch_near.py` (first rule) and `patch_near2.py` (text-aware rule, `JS8_NEAR=2`, refusal log `JS8_NEARLOG`), built in the test machine `js8near`; scratchpad `acc_run.py` + `on_decoded.py` (count), `near_run.py` (decodes per set, limit per set = estimate × 1.1), `near_count.py` (right, wrong, whole messages, differences), `fresh_run.sh` (fresh sets seed 2102: made by `scorecard\real_gen.cpp`, decoded four ways, audio deleted; 5 sets made again with higher limits after another project's container took up to 23 of 24 cores); counts in scratchpad `saved_count.txt` and `fresh_count.txt` | Run and counted |
| S134 | Subtraction window on live audio, 2026-11-23: test copies of `6012b1e` in the local `js8live` container: `patch_win.py` (window length from `JS8_FLEN` samples or `JS8_FSYM` symbols), `patch_wdiag.py` (per-symbol strength and phase of each subtracted signal, `JS8_WINLOG=1`), `patch_endc.py` (WSJT-X frame-end correction, `JS8_ENDC=1`); scratchpad scripts `win_sweep.py` + `win_count.py` (51 VPS clips at 6 lengths, original and v3.0.3), `dump_sweep.py` (continuous recording), `wdiag_run.py` + `wdiag2.py` (steadiness figures), `set_sweep.py` (100 files per set), `endc_sweep.py`, `near_run.py` + `near_count.py` (2 symbols on 36 saved sets and on 6 fresh sets, counts in `win2_count.txt` and `fresh_win_count.txt`); fresh sets made by `scorecard\real_gen.cpp` in the container's `/tmp` (seeds 2201 and 2301), not kept; live counts read over SSH from the VPS `results/live.jsonl` (read only); WSJT-X `lib/ft8/subtractft8.f90`, https://sourceforge.net/p/wsjt/wsjtx/ci/master/tree/lib/ft8/subtractft8.f90?format=raw (read through a fetch report) | Run and counted |
| S135 | Lab against live, 2026-11-23: VPS `/home/w3bguru/js8live/results/live.jsonl` (49,080 lines), read in place over SSH; scratchpad `snrbands2.py` (frames by level, all speeds: the server's `load_results` rule, last line per frame, cleared at each reset line, audio-gap periods left out; totals equal the page's `api/state` counts at the same moment) and `snrbands3.py` (the same, one speed); receivers counted by a one-off script; lab per-speed gains worked out from the per-level table in `docs\decoder-vs-original.html` | Counted |
| S136 | 300-candidate limit, 2026-11-23: test copy of the current decoder (`6012b1e`; source copied at `2615da5`) built in the test machine `js8cand`, patched by `scorecard\.patch_cand.py` (each `find_candidates` call prints kept and cut counts); `scorecard\.cand_run.py` (counts per set) and `scorecard\.cand_live.py` (cuts live `.bin` audio into 15 s or 30 s WAV windows); audio: `scorecard\rn_crowd*`, `rn_fade`, `rn_fade_c`, `rn_fade_d`, `rs_crowd*`, `ecrowd*`, all 105 VPS clips (`results/clips`, copied over SSH, read only), `/tmp/live_dump.bin` from the stopped `js8live` container; per-level check on 16 `rs_crowd` files (4 per level); "most candidates that fit" worked out from `decoder_tables.hpp` (`kOversample`, `ModeProfile` `az`) | Run and counted |
| S137 | Live misses sorted by cause, 2026-11-23: test machine `js8miss` with `f1e6ca9` and `6012b1e` test programs built from git (the decoder files of `f1e6ca9` from `git show`), `scorecard\bin\dec-orig` and `dec-v303`, a window-length test copy of `6012b1e` (`patch_win.py` of [S134], `JS8_FLEN`); VPS, read only over SSH: `results/clips` (101 of ours, 9 `v303miss_`), `results/live.jsonl` (51,493 lines), the live programs `bin/js8live_ours` (sha256 b4dbfc0e...) and `bin/js8live_ours.bak-f1e6ca9` (6143b364...), `journalctl -u js8live` since 02:33 UTC 2026-11-23 (decoder-feed and time-reference lines); `scorecard\.miss_offline.py` (each period offline, 4 decoders), `.miss_dt.py` (live against offline DT per period), `.feed_hit.py` (frames with a feed correction during their audio); scratchpad `clip_hit.py`, `corr_sizes.py`, `tail_test.py` (audio after the engine's decode point zeroed), `sim_live.py` (live period start plus zeroed tail, start swept -0.15 to +0.15 s), `hint_test.py` (hint list rebuilt from ours' live decodes of the 10 minutes before), `state_test.py` (30 earlier periods through the same decoder objects), `rp_check.py` with `scorecard\live\replayclip.py` (real-speed replay through the live programs; 8 of the `f1e6ca9`-time replays ran through the `6012b1e` program by a script error, the two builds agreeing offline on all 101 clips), `other_period.py`, `same_freq.py`, `grpB_test.py`, `near_live.py`, `dt_live.py` | Run and counted |
| S138 | Feed corrections between periods, 2026-11-23: VPS `results/live.jsonl` read in place over SSH by scratchpad `quiet.py` (frames over each 10 ms point of the 30 s cycle); correction sizes from the `journalctl -u js8live` lines of [S137]; scratchpad `feed_test2.py` (fake clock and made-up Kiwi arrivals through `audio_pump` of the VPS `server.py` and of the changed `scorecard\live\server.py`; four cases) | Run and counted |
| S139 | Why v3.0.3 decodes less than the original live, 2026-11-24: VPS `/home/w3bguru/js8live/results/live.jsonl` read in place over SSH at about 00:00 UTC (the server's `load_results` rule); scratchpad `v303miss.py`, `v303miss2.py`, `v303miss3.py` (strong frames missed by v3.0.3 by DT, speed, kind, frequency and crowding; DT against ours per 10 minutes), `prevfreq.py` (frame on the same frequency the period before), `fastlist.py` (Fast frames in time order); v3.0.3 source `JS8_Mode/soft_combiner.h` and `JS8_Mode/JS8.cpp` copied from `/src/v303fix` in the test machine `js8live`; `combtest.py` (`scorecard/bin/dec-v303 --records` on `scorecard\rf_flat` in period order, `JS8_SOFT_COMBINING=0` for off, scored against `truth.tsv`; its printed level label is off by 10 dB: "-5" is -15 dB, "-2" is -12 dB); VPS `results/clips` listing at 01:48 UTC (23 `v303miss_` clips) | Run and counted |
| S140 | Lead 3, 2026-11-24: test copies of `6012b1e` built in the test machine `js8l3`, patched by `scorecard\.patch_lead3.py` (`JS8_TWO`, `JS8_TWOSEP`, `JS8_LEFT`), `.patch_lead3_nolt.py` (`JS8_LEFTLT`), `.patch_lasttry2.py` (REACH lines for wrong-message chances), `.patch_lead3_dbg.py` (candidate start times per bin, decodes per outer pass) and `.patch_lead3_reach.py` (outer pass and sync on REACH lines); `scorecard\.real_dec.py` (48 sets, `EST_MULT=3`; results `real_out\<set>.l3two/.l3left/.l3both.tsv`; `.l3leftnolt` and `.l3bothnolt` worked out from the logs), `.lead3_count.py` (counts against `real_out_f1e6ca9` minus the 9 frames `6012b1e` removes), `.lead3_starts.py` (start times of the 467 Fast fading gains, `real_out\dbg\starts.tsv`), `.lead3_left_feat.py` + `.lead3_left_rules.py` (leftover-pass decodes logged, `real_out\feat`, `real_out\feat_both`), `.set_count.py` (noise-only and crowded sets), `.lead3_timing.py` (alternating timing); first runs slowed by another project's container using 13 of 24 cores (limits only; the timing run had no other test load) | Run and counted |
| S141 | Lead 8, 2026-11-24: VPS `/home/w3bguru/js8live/results/live.jsonl` (76,318 lines, copied over SSH at 00:14 UTC 2026-11-25) counted by `scorecard\.lead8_overlap.py` (the server's `load_results` rule; `--all` ignores the reset lines; frame time and tones as in `scorecard\real_gen.cpp`); speeds per test set from `scorecard\real_gen.cpp` and `scorecard\.real_gen_all.sh` | Run and counted |
| S142 | Lead 6, 2026-11-24: test machine `js8l6` (removed after) with the library and `js8core-wav-decode-test` built from `6bc3bb0`; `scorecard\.lead6_text.cpp` (frame text as `scorecard\live\js8live.cpp` `frame_text`; 200,000 random frames, seed 6, to `real_out\lead6_random.tsv`), `.lead6_real.py` (live frames with 2+ decoders from the VPS `results/live.jsonl` copied at 00:14 UTC 2026-11-25, type bits found by matching the logged text, all 18,500 matched), `.lead6_wrong.py` (the 38 wrong frames of `real_out\<set>.built.tsv` and `.deepbuilt.tsv` decoded again for their type bits), `.lead6_count.py` (checks F, C, T), `.lead6_rightF.py` (right frames of `rn_crowd`, `rf_crowd`, `rt_crowd`; `rn_fade` cut off by its 66 s limit, not counted) | Run and counted |
| S143 | Readable check test, 2026-11-25: test machine `js8rd` (removed after) with the library and `js8core-wav-decode-test` built from `6bc3bb0` plus `scorecard\.patch_read.py` (env `JS8_READ` turns the check on); `scorecard\.real_dec.py` on the 48 sets, Normal to `real_out\<set>.rd.tsv`, Deep to `real_out\<set>.deeprd.tsv` (Slow and Turbo sets run again with `FILE_S=60` after a 20 s per-file limit stopped the first Deep run); `scorecard\.deep_count.py built rd` and `deepbuilt deeprd` | Run and counted |
| S144 | Readable check built, 2026-11-25: `src\decoder\legacy_decoder.cpp` (`frame_readable`), test machine `js8b` (removed after), `ctest` 19 tests; `scorecard\.read_verify.py` (runs a decoder on each file whose frames differ between two saved runs and compares with the expected run: `built rd`, `deepbuilt deeprd`); `scorecard\.real_dec.py` names `src` and `deepsrc` on `rn_crowd`, `rt_crowd`, compared sorted with `rd` and `deeprd` | Run and compared |
| S145 | Next 65 live misses sorted by cause, 2026-11-25: VPS `results/clips` (65 of ours after the 101 of [S137], copied over SSH to `scorecard\live\vps_clips\`, md5 checked), `results/live.jsonl` (83,449 lines), `journalctl -u js8live` since 01:00 UTC 2026-11-24 (805 decoder-feed and time-reference lines), live programs `bin/js8live_ours.bak-6012b1e` (md5 cb6f42f4...) and `bin/js8live_ours` (`149b046`, md5 a32993db...); test machine `js8m65` (removed after) with `6012b1e` and `149b046` test programs (decoder file from `git show`), each also as a window-length test copy (`patch_win.py` of [S134], `JS8_FLEN`), `scorecard\bin\dec-orig` and `dec-v303`; scratchpad `m65\miss_offline.py` (copy of `scorecard\.miss_offline.py` with `149b046`), `m65\causes.py` (feed corrections, zeroed tail, live start shift, 1,400-sample window, Deep), `m65\replay12.sh` (`scorecard\live\replayclip.py`), `m65\nf.py`, `m65\other_period.py` | Run and counted |
| S146 | Decode time and processor use, 2026-11-25: test machine `js8tm2` (ubuntu:24.04, Docker `--security-opt seccomp=unconfined`; removed after) with `js8core-wav-decode-test` built from `149b046`, `scorecard\bin\dec-orig`, `dec-v303`; counting wrapper `scorecard\.cpu_pecount.c`; scripts `scorecard\.cpu_startup.py`, `.cpu_run.py`, `.cpu_all.sh`, `.cpu_sum.py`; results `scorecard\cpu_out\` (`startup.tsv`, `crowd60_r1.tsv`, `crowd60_r2.tsv`, `bcrowd.tsv`, `ccrowd.tsv`, `ecrowd.tsv`, `rn_flat.tsv`, `noise4.tsv`, Windows load `winload.csv`); sets `crowd60`, `bcrowd`, `ccrowd`, `ecrowd`, `rn_flat`, `noise4` | Run, counted and timed |
| S147 | Upstream checks, 2026-11-25: `JS8Call-improved/JS8Core` main `feaec6f` (`git archive`), its `.github/workflows/ci.yml`, `.github/workflows/desktop-interoperability.yml`, `tools/wav_decode_test.cpp`, `tools/reference/compare_wav_results.py`; test machine `js8ck` (removed after) with `js8core-wav-decode-test` built from `feaec6f` and from `149b046`; `scorecard\bin\dec-desk` (`0130e04`), `dec-v303`, `dec-orig`; recordings `scorecard\wav0\` | Run and compared |
| S148 | Timing-fix pull request, 2026-11-25: branch `timing-fixes` (`80bd1a0`, `7a31bbd`) in `scorecard\pr1-timing`; test machines `js8pr`, `js8pr2` (removed after); measurement copies of `js8core-wav-decode-test` from `feaec6f` and the branch with modes B and C added; `scorecard\.real_dec.py` (names `prup`, `prfix`, `prupT`, `prfixT`), `.real_count.py`; counts `scorecard\real_out\count_pr1.txt`, `count_pr1_dc.txt`; processor time `scorecard\cpu_out_pr1\`; their CI steps from `.github/workflows/ci.yml` | Run, counted and timed |
| S149 | Last-try pull request, 2026-11-25: branch `last-try` (`9397c52`) in `scorecard\pr2-lasttry`; test machine `js8pr2`; measurement copies of `js8core-wav-decode-test` from `feaec6f` and the branch with modes B and C added; `scorecard\.real_dec.py` (names `prup`, `prlt`, `prupT`, `prltT`), `.real_count.py`; counts `scorecard\real_out\count_pr2.txt`, `count_pr2_dc.txt`; processor time `scorecard\cpu_out_pr2\` (`.pr2_cpufull.py`); lost-frame check `scorecard\.pr2_lostcheck.py`; their CI steps `scorecard\.pr2_ci.sh` | Run, counted and timed |
| S150 | PR #6 split, 2026-11-25: branches `coarse-timing-bias` and `second-fine-timing` (`scorecard\pr3-bias`, `pr4-retime`); test machine `js8split` (removed after) with measurement builds `bias`, `retime`, `both`, `up` (`feaec6f`), modes B and C added by `.pr1_patch_bc.py`; `scorecard\.split_setup.sh`, `.split_chain.sh`, `.split_ci.sh`, `.split_cpurun.py`, `.split_cpusum.py`; `.real_dec.py` names `prbias`, `prretime`, `prboth`, `prbiasT`, `prretimeT` against saved `prup`, `prupT`, `prfix`; `.real_count.py`, `.pr1_sum48.py`, `.pr1_lost.py`; desktop records `scorecard\.split_desk.tsv` (copy of `/tmp/desk.tsv` from test machine `js8pr2`, desktop `0130e04` output, 28 records); processor time `scorecard\cpu_out_split\` | Run, counted and timed |
| S151 | Overnight tests on upstream `621d6de`, 2026-11-26: test machine `js8dmp` (removed after); damping and spread-reading patches `patch_damp.py`, `patch_spread.py` (session scratchpad, not kept); `.real_dec.py`, `.real_count.py`, `.pr1_sum48.py`, `.level_count.py`, `.pr1_patch_bc.py` | Run, counted and timed |
| S152 | Spread-reading pull request, 2026-11-26: branch `spread-reading` in `scorecard\pr5-spread`; test machine `js8sp`; patches `patch_spread2.py` (`a2c01d2`) and `patch_spread3.py` (`5071418`), chains `chain5.sh`, `chain6.sh`, gained/lost count `gainlost.py` (session scratchpad); validation `docs/spread-reading-validation.md` in the branch; PR text `scorecard\pr5-pr-text.md` | Run, counted and timed |
| S153 | Research for section 17, 2026-11-26: JS8Call-improved v3.0.3 source (`JS8_Mode/whitening_processor.h`, `JS8_Mode/soft_combiner.h`, GPL, read for the idea only); [S115], [S120]; search summaries of erasure tests for coded MFSK under partial-band interference (Viterbi's ratio threshold test, Baum and Pursley, Yang and Hanzo's output threshold test; the Southampton and Illinois copies answered 403) | Read; erasure papers from summaries only |
| S154 | Tests for section 17, 2026-11-26: VPS `/home/w3bguru/js8live/results/clips` (708 clips copied over SSH), `results/live.jsonl`; test machine `js8m86` (removed after) with `js8core-wav-decode-test` built from `149b046` and test copies; scripts, patches and results in `scorecard\nodecode-2026-11-26\` (diagnostic patches `patch_diag.py`, `patch_prof.py`, `patch_raw.py`, `patch_syn.py`; local noise `patch_whiten.py`, `patch_wretry.py`, `patch_wrnolt.py`, `patch_wrmin.py`, `patch_wrbudget.py`, `patch_winpass.py`; counts `pool.py`, `pool2.py`, `pool3.py`, `prof2.py` → `prof2_out.tsv`, `rawall.py`, `ft8sync.py`, `retrym.py`; live comparison `cmpw.py`; frame text `unpack.cpp`; crowded time `crowdtime.py`); 48 sets with `scorecard\.real_dec.py` (names `rtw`, `rg14`, `rg14b`, `EST_MULT=4`) and `.real_count.py` → `count_rtw.txt`, `count_rg14.txt`, `count_rg14b.txt`; built code: names `built`, `deepbuilt` → `count_built.txt`, `count_deepbuilt.txt`, outputs, logs and the lost-frame diagnostic patch `diag_deeplost.diff` in `built_out`; test machine `js8lnb` (removed after) | Run, counted and timed |
| S155 | PR #10 rebuild, 2026-11-26/27: review comment https://github.com/JS8Call-improved/JS8Core/pull/10#issuecomment-7204632030; branch `spread-reading` in `scorecard\pr5-spread` on `c4c6f53` (`62a855c` + `9b798b5`); test machine `js8sp2`; test copies `patch_tune.py`, `patch_tune2.py`, `patch_t3.py`, scripts `tries.py`, `t0dist.py`, `cpuprobe.py`, `search.cpp`, chains `ci.sh`, `ci_rel.sh`, `fade.sh`, `chain7.sh`, `rest.sh`, `rest2.sh`, `noosd.sh`, results `fade.txt`, `count7.txt`, `sum7.txt`, `count_trk7.txt`, `cpusum7.txt`, `noosd.out`, all in `scorecard\pr5-rebuild-2026-11-27\`; validation `docs/spread-reading-validation.md` in the branch; PR text `scorecard\pr5-pr-text.md` | Run, counted and timed |
| S156 | Hints-on cost of the local-noise retry, 2026-11-26: test machine `js8cpu` (ubuntu:24.04, Docker `--security-opt seccomp=unconfined`; removed after) with `js8core-wav-decode-test` built from `3b929d4` (`/tmp/b`) and from `149b046` (`/tmp/b149`); counter wrapper `scorecard\.cpu_pecount.c`; two-decoder copies of `.cpu_startup.py` and `.cpu_run.py` (v3.0.3 and ours with hints) → `scorecard\cpu_out_3b929d4\` (every crowded set stopped at its time limit inside its 5th batch; batches 0 to 3 complete); same-files comparison of the two builds, first 5 files per crowded set, one program each, pinned to cores 5, 7, 9, 11; `bcrowd` all 80 files, both builds, hints off and on, one file per program start | Run, counted and timed |
| S157 | Fork check fix, 2026-11-27: GitHub runs https://github.com/VA3OSO/JS8Core/actions/runs/45920887140 and https://github.com/VA3OSO/JS8Core/actions/runs/45920887257 (logs read signed in); upstream `621d6de`; fixtures `scorecard\wav0`; test machine `js8ex` (removed after) with `js8core-wav-decode-test` built from `f02a22b`; desktop `scorecard\bin\dec-desk` (`0130e04`), release `scorecard\bin\dec-v303`; tools `unpack.cpp`, `tonematch.cpp`, `tonesplit.cpp`, `tonesub.cpp`, pass log `patch_log.py`, local checks `ci.sh`, records `core-records.tsv`, all in `scorecard\fork-ci-extras-2026-11-27\` | Run and counted |
| S158 | Next 37 live misses sorted by cause and all 203 decoded with `3b929d4`, 2026-11-27: VPS `results/clips` (the 138 clips not yet on the PC copied over SSH to `scorecard\live\vps_clips\`, now 203), `results/live.jsonl` (36,430,221 bytes, 03:31 UTC), `journalctl -u js8live` since 16:00 UTC 2026-11-25 (196 decoder-feed lines); test machine `js8live` (stopped after) with test programs built from `/src/ours_149b046` and `/src/ours_3b929d4`, each also as a window-length test copy (`patch_win.py` of [S134]), the test programs of `4e9ecd2`, `803477b`, `f1e6ca9` and `6012b1e` in `/tmp/b_ours_<rev>`, `scorecard\bin\dec-orig` and `dec-v303`; live program `/opt/js8live_ours_149b046` with `scorecard\live\replayclip.py`; scratchpad `m37\clip_all.py` (every clip, every build), `m37\sum_all.py`, `m37\prep37.py` (rows and `causes37.py`, a copy of [S145]'s `causes.py` with these builds) | Run and counted |
| S159 | Live scoreboard and count reset, 2026-11-27: page https://floople.ca/js8core-testing/ read 14:55 UTC; VPS `api/state` at 14:56:08 UTC saved as `results/scoreboard-before-reset-20261127.json`; per-build split from `results/live.jsonl` (scratchpad `perbuild.py`, read-only); reset line in `results/live.jsonl`; `journalctl -u js8live` 14:56:08 to 14:56:18 UTC | Read and counted |
| S160 | JS8Core main in the live test, 2026-11-27: upstream https://github.com/JS8Call-improved/JS8Core (tags: `v0.1.0` = `cba17f3` only; main `c4c6f53`); `js8live` machine `/src/main_c4c6f53`, `/tmp/b_main`, `/opt/js8live_main_c4c6f53`; replay `scorecard\live\replayclip.py` on `vps_clips\20261127-002545_Normal_1598Hz_…`; page patch scratchpad `page\patch4.py`; test copy `/tmp/t4` in `js8live` (stopped after); VPS `api/state` and `journalctl -u js8live` 15:20 to 15:21 UTC | Built, run and checked |
| S161 | JS8Call v2.2.0 and processor use in the live test, 2026-11-27: source https://github.com/JS8Call-improved/JS8Call-improved/archive/refs/tags/v2.2.0.tar.gz (its `CMakeLists.txt`, `commons.h`, `lib/decoder.f90`, `lib/jt9.f90`, `lib/jt9a.f90`, `lib/js8a_decode.f90`, `mainwindow.cpp`, `Configuration.cpp`, `widegraph.cpp`); `js8live` machine `/src/v220`, `/tmp/b220/libv220.a`, `/opt/js8live_v220`, reference `/tmp/ref220/js8`; scratchpad `v220\build_v220.sh`, `v220\build_ref.sh`, `v220\cmp220.py` (all 203 clips), `v220\seq220.py`; VPS `lscpu`, `/proc/cpuinfo`, `/proc/<pid>/task/*/stat`, `api/state` 15:32 to 16:04 UTC | Built, run and checked |
| S162 | Answered-station hint learned inside the period, 2026-11-27: test machine `js8hint` (Ubuntu 24.04, removed after); baseline = working-tree `src` (`3b929d4`), test copy = the same plus `scorecard\.patch_ahint.py` (`JS8_AH`, `JS8_AH_LOG`, `JS8_AH_OSD`, `JS8_AH_BPB`, `JS8_AH_LIM`, `JS8_AH_FAKE`); generator copy = `scorecard\synth_gen.cpp` plus `.patch_kfgen.py` and `.patch_ahgen.py` (`hbmix`, `same=`, `strong=`; seeds 401, 402, 411, 501); VPS `results/clips` (962 clips, copied 17:40 UTC to `scorecard\hint-2026-11-27\vclips\`) and `results/live.jsonl` (41,016,102 bytes); scripts and saved decodes in `scorecard\hint-2026-11-27\` (`build.sh`, `cut.py`, `ahrun.py`, `livecmp.py`, `mixsum.py`, `real_ah.py`, `live.*`, `mix*`, `ctl501.*`, `livecmp_*.txt` with every gained frame); the build: `src\decoder\legacy_decoder.cpp`, `tools\wav_decode_test.cpp`, `tools\reference\expected_core_only.tsv`, compared with the saved test-copy decodes by `cmp`, fixture frame checked with `scorecard\fork-ci-extras-2026-11-27\tonematch.cpp`, fork checks as in [S157] with desktop records `scorecard\.split_desk.tsv` | Run and checked |
| S164 | Live misses, 2026-11-28: VPS `/home/w3bguru/js8live/results/live.jsonl` read in place over SSH (the server's `load_results` rule: last line per frame, cleared at the reset line of 16:02:24 UTC 2026-11-27, audio-gap frames out, frames up to 04:35:00 UTC 2026-11-28), session scratchpad `cnt.py` and one-off scripts (neighbours within 60 Hz, W4MSI/P's frames) | Counted |
| S165 | Lab against JS8Core main, 2026-11-28: saved decodes `scorecard\real_out\<set>.c3b929d4.tsv` and `<set>.c4up.tsv` (how `c4up` was built and run: `scorecard\pr5-review2-2026-11-27\setup.sh`, `chain1.sh`), `truth.tsv` of the 48 sets; counted by one-off scripts (Windows Python 3.13) | Counted |
| S166 | Reading, 2026-11-28: WSJT-X release notes https://wsjt.sourceforge.io/wsjtx-doc/Release_Notes.txt; WSJT-X `lib/ft8/ft8_a8d.f90`, `lib/ft8_decode.f90`, `lib/ft8/ft8c.f90`, `ft8d.f90`, `ft8q3.f90`, `lib/qra/q65/q65.f90` (GitHub mirror master, https://raw.githubusercontent.com/WSJTX/wsjtx/master/lib/ft8/ft8_a8d.f90 and the same folders); G4WJS on FT8 drift, wsjt-devel 2018, https://sourceforge.net/p/wsjt/mailman/message/36286016; erasure tests from search summaries (Yang and Hanzo, https://eprints.soton.ac.uk/256178/1/globecom01-lly.pdf); Li and Yu, https://arxiv.org/html/2509.25580v1; PyFT8 https://github.com/G1OJS/PyFT8; upstream JS8Core commits `6b30813` to `c4c6f53` (commit messages and headers) | Read (WSJT-X files in full; erasure papers, G4WJS and Li and Yu from summaries only); research only, nothing copied |
| S167 | 12-clip check, 2026-11-28: VPS `results/clips` (the 12 main-only clips, copied over SSH to `scorecard\live\vps_clips\`, md5 checked); test machine `js8live` (stopped after) with `/src/main_c4c6f53` and `/tmp/b_main/libjs8core.a`; test copy of `scorecard\live\js8live.cpp` with `JS8_OFF` (additions to switch off) and `JS8_BUDGET` (session scratchpad `m12\js8live_sw.cpp`, built by `m12\build.sh` as `/opt/m12/main_sw`; the config line it prints checked in each log); replay `scorecard\live\replayclip.py` through `m12\run.py` (12 clips at once, 92 s limit each; logs in `/w12/out`); control `/opt/js8live_ours_d049bdf`; main's `bcea46c` and `2d18cac` diffs and README read | Run and counted |
| S168 | Per-tone noise reading, 2026-11-28: Torrieri, Cheng and Valenti 2008 (Rob's `docs\torrieri2008.pdf`); Li, UVic thesis 2018 (PDF, read in part); arXiv 2026 narrow-band interference demapper paper (PDF, read in part); Souryal et al. 2005 (PDF, read in full); Lee et al. 1984, DTIC ADA147766 (archive.org scan, read in part); WSJT-X `lib/ft8/ft8b.f90`, `sync8.f90`, `get_spectrum_baseline.f90` (read in full); section 17 of this note; JS8Core `bcea46c` | Read; research only, nothing copied |
| S169 | Phase, whole-message and drift reading, 2026-11-28: Cheng dissertation (PDF, read in part); WB2FKO, Synchronization in FT8, TAPR DCC 2019, https://tapr.org/wp-content/uploads/2019-4-WB2FKO.pdf; LogLab #68 and #71 descriptions, https://github.com/ckarc/LogLab/pull/71; WSJT-X user guide 3.0 (downloaded, a-priori and Q65 parts read); mfsk-core #468, https://github.com/jl1nie/mfsk-core/pull/468, and #463 (descriptions read through the GitHub API); CE3TSK, The FT8 decoder of the JTDX CE3TSK fork, https://ce3tsk.com/FT8_DECODER.pdf (read in part); WSJT-X `lib/qra/q65/q65.f90` (read: drift parts); Doppler-rate estimation for burst digital transmission (summary only); Hermes-Lite drift thread https://groups.google.com/g/hermes-lite/c/vD_hmoyAa9A and IC-7000 drift https://sm6vfz.wordpress.com/2019/11/16/ic-7000-short-term-frequency-stabilization/ (forum and blog) | Read; research only, nothing copied |
| S170 | Live drift count, 2026-11-28: VPS `/home/w3bguru/js8live/results/live.jsonl` read in place over SSH (whole file, last line per frame, ours' frequency, else main's, else the original's), one-off script given on standard input (nothing written on the VPS): chains of one station in consecutive periods within 2 Hz, 4 or more frames, straight-line fit | Counted |
| S171 | Noise level per tone, 2026-11-28: build in `src\decoder\legacy_decoder.cpp` on `69ca536`; test machine `js8live` (stopped after) with `/src/ours_tn` and `/tmp/b_ours_tn` (new), `/tmp/b_ours_tnu` (no try limit), `/tmp/b_ours_d049bdf` (control), counting copy `/tmp/b_ours_tnc` (`scorecard\live\patch_tncount.py`), trace copies (`patch_tndiag.py`, `patch_spotdiag.py`); 173 more VPS clips copied to `scorecard\live\newclips\` (md5 checked) beside `scorecard\hint-2026-11-27\vclips\` and `scorecard\live\vps_clips\`; `scorecard\live\clip_ab.py` (results `scorecard\live\tn_out\normal.jsonl` first version, `normal2.jsonl`, `deep.jsonl`), `clip_count.py`, `clip_cut.py`; gained frames looked up in VPS `live.jsonl` over SSH; lab `scorecard\.real_dec.py` (names `d049bdf`, `tn` in `scorecard\real_out\`); fixtures `scorecard\wav0`; `ctest` in `/tmp/b_ours_tn` | Run and counted |
| S172 | Whole-message matching, 2026-11-28: build in `src\decoder\legacy_decoder.cpp` on `7ced39b`; test machine `js8live` (stopped after) with `/src/ours_wm`, `/tmp/b_ours_wm` (new), `/tmp/b_ours_tn` (control `7ced39b`); heard lists from VPS `live.jsonl` senders (`scorecard\live\tn_out\senders.txt`, made-up copy `senders_fake.txt`) through `scorecard\live\clip_ab.py` (`HEARD=`); results `scorecard\live\tn_out\wm_normal.jsonl`, `wm_deep.jsonl`, `wm_fake.jsonl`, counted with `scorecard\live\ab_diff.py`; gained frames named and placed with `scorecard\live\wm_check.py` on the VPS `live.jsonl` over SSH; processor time `scorecard\live\clip_cpu.py`; fixtures `scorecard\wav0`; `ctest` in `/tmp/b_ours_wm` | Run and counted |
| S173 | Phase-matched reading, 2026-11-28: build on `baf982b` (diff `scorecard\live\phase_round.patch`, source taken out again); JS8Core `2d18cac` `src/decoder/soft_likelihoods.cpp` read with `git show` (idea only, not run); test machine `js8live` (stopped after) with `/src/ours_ph`, `/tmp/b_ours_ph`, no-limit copy `/tmp/b_ours_phu`, tracing copy `/tmp/b_ours_phd` (`scorecard\live\patch_phdiag.py`: `PH` lines, `PHV` reading-alone check, `PLV` power score on the same attempts, `PHT` phase wander on accepted frames); `scorecard\live\clip_ab.py`, `ab_diff.py`, `clip_trace.py`, `pht_sum.py`; results `scorecard\live\tn_out\ph_normal.jsonl`, `ph2_normal.jsonl`, `phv_normal.jsonl`, `phv2_normal.jsonl`, `plv_normal.jsonl`, `ph_trace.txt`, `ph2_trace.txt`, `pht_trace.txt`, `pht2_trace.txt`; gained frame looked up with `wm_check.py` on the VPS `live.jsonl` | Run and counted |
| S174 | Live misses and unheard frames, 2026-11-29: VPS `results/live.jsonl` (00:32 UTC 29 Nov copy), 204 new clips and the feed-correction log lines in `scorecard\live\newclips2\`; test machine `js8live` (stopped after) with `/tmp/b_ours_d049bdf` (live build), `/tmp/b_ours_wm` (`baf982b`), window copy `/tmp/b_w_baf` (`patch_flen.py`), diagnostic copy `/tmp/b_d_baf` (`patch_diag2.py`), profile copy `/tmp/b_p_baf` (with `nodecode-2026-11-26\patch_prof.py`), raw copy `/tmp/b_r_baf` (with `patch_raw.py`), `/tmp/unpack`; scripts `scorecard\live\sort_new.py`, `sort_show.py`, `nobody_new.py`, `nobody_sum.py`, `nobody_try.py`, `nobody_trysum.py`, `nobody_raw.py`; results `scorecard\live\tn_out\sort_new.jsonl`, `nobody_new.jsonl`, `nobody_try.jsonl`, `nobody_raw.txt`; search summaries: US patent 7,990,874, arXiv 1111.3163, arXiv 1912.02223, Debian sources `wsjtx 2.6.1 lib/ft8_decode.f90` | Run and counted; papers not read in full |
| S175 | Neighbour re-subtraction, 2026-11-29: `src\decoder\legacy_decoder.cpp` on `baf982b` (uncommitted); test machine `js8live` (stopped after) with `/tmp/b_ours_wm` (`baf982b`), first version `/tmp/b_ours_rsd` (`scorecard\live\patch_rsdiag.py`), second version `/tmp/b_ours_rs`, third version `/tmp/b_ours_rs3`, timing copy of the second version `/tmp/b_ours_rsprof` (`patch_rsprof.py`, `rs_prof.py`); scripts `scorecard\live\clip_ab.py`, `ab_diff.py`, `gain_check.py`, `clip_cpu.py`, `rs_why.py`, `scorecard\.real_dec.py`, `.real_count.py`, `tools\reference\compare_wav_results.py`; results `scorecard\live\tn_out\rs_normal.jsonl`, `rs_t99.jsonl`, `rs_l99.jsonl`, `rs2_normal.jsonl`, `rs2_deep.jsonl`, `rs2_fake.jsonl`, `rs3_normal.jsonl`, `rs3_deep.jsonl`, `rs3_fake.jsonl`, `scorecard\real_out\*.rs3.tsv`, `*.t_wm.tsv`, `*.t_rs.tsv`, `*.t_rs3.tsv`; search summaries: US patents 8,737,550 and 8,422,955 | Run and counted; patents not read in full |
| S176 | Deep's parts, 2026-11-29: Debian sources `wsjtx 2.6.1 lib/ft8_decode.f90` and https://www.asahi-net.or.jp/~vj5y-tkur/ft8/wsjtx_31improved_article_en.html (read by a fetch helper, its summary used); test machine `js8live` (stopped after) with `/tmp/b_ours_rs3` (`e63f511`), switchable copy `/tmp/b_ours_dp` (`scorecard\live\patch_deepparts.py`), wrappers `/tmp/dp/on0.sh` to `on6.sh`; scripts `scorecard\live\clip_ab.py` (`RESUME`), `ab_diff.py`, `deep_targets.py`, `deep_unheard.py`, `clip_cpu_multi.py`; results `scorecard\live\tn_out\dp_parts.jsonl` | Run and counted; article not read by me in full |
| S177 | Hint callsign fix (a callsign heard cannot be guessed as a different callsign) and time check, 2026-11-29: user report screenshot from JS8Call Plus 1.0.1 (Rob); code read: `src\engine\callsign_hints.hpp`, `src\protocol\varicode_frames.cpp`, `varicode_callsign.cpp`, `src\engine\clock_math.hpp`, JS8Call Plus `JS8_Mode\Detector.cpp`, `JS8_Main\DriftingDateTime.h`, `JS8_Mainwindow\processDecodeEvent.cpp`, `JS8_Mode\JS8.cpp`; test machine `js8live` (stopped after) with `/tmp/b_ours_rs3` (`e63f511`), `/tmp/b_ht` (this change), `/tmp/b_ht2` (with the same-period shift), debug copy `/tmp/b_dbg` (`scorecard\live\patch_htdbg.py`); scripts `scorecard\live\make_senders_dt.py`, `clip_ab.py` (`HEARD_DT=1`), `ht_check.py`, `fake_check.py`, `noise_hint.py`, `clip_cpu_multi.py`, `patch_hinttest.py`, `tools\reference\compare_wav_results.py`; results `scorecard\live\tn_out\ht_normal.jsonl`, `ht_deep.jsonl`, `htp_normal.jsonl`, `ht2_normal.jsonl`, `ht2_deep.jsonl`, `fk_old.jsonl`, `fk_new.jsonl`, 1 s build `/tmp/b_h1`: `h1_normal.jsonl`, `h1_deep.jsonl`, `fk_h1.jsonl`, heard lists `senders_dt.txt`, `senders_fake2_dt.txt`; stroked-callsign build `/tmp/b_sc` (code read: `varicode_frames.cpp` line 383, `pack_alphanumeric50`, `pack_compound_frame`; `scorecard\live\patch_hinttest2.py`, `noise_hint.py` with `STROKED=1`): `sc_normal.jsonl`, `sc_deep.jsonl`, `fk_sc.jsonl`, `st_sc.jsonl`, heard list `senders_stroke16.txt` | Run and counted |
| S163 | PR #10 second review, 2026-11-27/28: punk-kaos's comment https://github.com/JS8Call-improved/JS8Core/pull/10#issuecomment-7229719110 (read through the GitHub API, 22:54 UTC); upstream `c4c6f53` (`git archive`); branch `spread-reading` worktree `scorecard\pr5-spread`; test machine `js8rv2` (Ubuntu 24.04, removed after) with builds `c4up` (upstream), `rv2` (retry last, old OSD limits, plus `patch_osdlog.py`), `rv3` (final, measured), `rv4` (final code with the smaller diff, compared with `rv3` by `cmp`); scripts, logs and summaries in `scorecard\pr5-review2-2026-11-27\` (`chain1.out`, `chain2.out`, `calib1.txt`, `check4.out`, `ci3.out`, `ci_rest.out`, `count*.txt`, `sum*.txt`, `gl*.txt`, `fade2.txt`, `cpusum2.txt`); 48 real-traffic sets and fading/noise sets in `scorecard\` as in [S152] and [S155] | Run and checked |
| S178 | PR #10 third review, 2026-11-29: punk-kaos's comment 7260430028 on https://github.com/JS8Call-improved/JS8Core/pull/10 (18:22 UTC); upstream `c4c6f53`; branch `spread-reading` worktree `scorecard\pr5-spread`; test machine `js8r3` (Ubuntu 24.04, GCC 13.3.0, glibc 2.39) with builds `c4up` (upstream), `rv5` (stage), `rv5L` (`rv5` plus OSD log, same frames); sets `scorecard\v2sets\`, zips `scorecard\v2zips\`; scripts and outputs in `scorecard\pr5-review3-2026-11-29\` | Run and checked |
| S179 | Live misses 29-30 Nov, 2026-11-30: VPS `results/live.jsonl` (14:30 UTC 30 Nov copy), 206 clips and the feed-correction log copied to `scorecard\live\newclips3\`; `scorecard\live\sort_new3.py` (copy of `sort_new.py`, fork step `/tmp/b_sc` = `62168de`), `sort3_sum.py`, `sort3_v220.py`; result `scorecard\live\tn_out\sort3.jsonl`; test machine `js8live` (stopped after) | Run and counted |
| S180 | Strong missed frames and the neighbour clearing, 2026-11-30: `src\decoder\legacy_decoder.cpp` `find_candidates` read; JS8Call v2.2.0 `lib/js8/syncjs8.f90` and `js8a_params.f90`/`js8b_params.f90` read (`/src/v220` in the test machine, not run); test machine `js8live` (stopped after): diagnostic copies `/tmp/b_bd` (`62168de`), `/tmp/b_kpd` (test), test copy `/tmp/b_kp`; scripts in the session scratchpad (sync search, score recompute); `/tmp/clip_ab3.py` and `/tmp/cpu3.py` (`clip_ab.py`, `clip_cpu_multi.py` plus `newclips3`), heard list `scorecard\live\tn_out\senders_dt3.txt`, `ht_check.py`, `noise_hint.py`; result `scorecard\live\tn_out\kp_all.jsonl` | Run and counted |
| S181 | Neighbour-clearing rule built into js8core-plus, 2026-11-30 (not committed): `src\decoder\legacy_decoder.cpp`; test machine `js8live` (stopped after), build `/tmp/b_nk`, ctest; fixtures `scorecard\wav0` with `--records` against `/tmp/b_sc` (`62168de`); `scorecard\live\clip_ab.py` + `fake_check.py`, result `scorecard\live\tn_out\fk_nk.jsonl` (`62168de`: `fk_sc.jsonl`); `scorecard\.real_dec.py nk`, `scorecard\.nk_lab_sum.py rs3 nk`, results `scorecard\real_out\*.nk.tsv` | Run and counted |
| S182 | Live-side misses and the start shift, 2026-11-30: `newclips3` clips and `live.jsonl`; `scorecard\live\nf_hint.py`, `nf_replay.py` (`replayclip.py`, `/opt/js8live_ours_d049bdf`), `patch_wdump.py` + `nf_wdump.py` (`/opt/js8live_wd`), `nf_shift.py`, `sus3.py`, `ab_sum.py`, `scorecard\.phase_lab.py`, `.patch_subref.py` (`/tmp/b_sr`), `.patch_frac.py` (`/tmp/b_fr`), `clip_ab3.py`, `cpu3.py`, `noise_hint.py`, `fake_check.py`, `.real_dec.py sr`, `.nk_lab_sum.py nk sr`; code read: `src\engine\engine.cpp` (`slot_ready`, `decode_loop`), `src\decoder\legacy_decoder.cpp` (`attempt_decode`, `subtract_reference`, `extract_channel`), `scorecard\real_gen.cpp`; results `scorecard\live\tn_out\nf_hint.jsonl`, `nf_replay_d049.jsonl`, `nf_shift_d049.txt`, `nf_shift_sr.txt`, `nf_shift_fr.txt`, `sr_all.jsonl`, `fr_all.jsonl`, `fk_sr.jsonl`, `scorecard\real_out\*.sr.tsv`; test machine `js8live` (stopped after) | Run and counted |
| S183 | Exact-sample subtraction built into js8core-plus, 2026-11-30 (not committed): `src\decoder\legacy_decoder.cpp`; test machine `js8live` (stopped after), build `/tmp/b_xs`, ctest, fixtures `scorecard\wav0` against `/tmp/b_nk` (`e515ba6`), `clip_ab3.py` result `scorecard\live\tn_out\xs_all.jsonl` against `sr_all.jsonl` | Run and counted |
| S184 | The 206 clips of [S179] decoded with js8core-plus `f28d30c`, 2026-11-30: test machine `js8live` (stopped after), `/tmp/b_ours_f28d30c/js8core-wav-decode-test` (source `/src/ours_f28d30c`, `legacy_decoder.cpp` sha256 equal to `git show f28d30c:`); `scorecard\live\sort_f28.py` (run 48 s), `sort_f28_sum.py`; result `scorecard\live\tn_out\sort_f28.jsonl`; the 7 live-decoded frames checked with `/tmp/b_ours_d049bdf`, `/tmp/b_sc` (`62168de`) and `f28d30c`, with and without the heard list | Run and counted |
| S185 | The frames `f28d30c` still misses, traced, 2026-11-30: diagnostic copies in `js8live` only: `scorecard\live\patch_ora.py` (`/src/ours_f28ora`, `/tmp/b_f28ora`), `patch_erase.py` (`/src/ours_f28er`, `/tmp/b_f28er`); scripts `ora_run.py`, `ora_sum.py`, `ora_all.py`, `ora_all_sum.py`, `erase_run.py`, `erase_sum.py`; results `scorecard\live\tn_out\ora_f28.jsonl`, `ora_sum.txt`, `ora_all.jsonl`, `ora_all_sum.txt`, `erase_f28.jsonl`; dropped first try `frame_probe.cpp`, `probe_run.py`, `probe_sum.py`; code read: `src\decoder\legacy_decoder.cpp` (`attempt_decode`, the pass loop, `legacy_encode`), JS8Call Plus `JS8_Mode\Modulator.cpp` lines 66 to 107, JS8Call v2.2.0 `Modulator.cpp` lines 74 to 110 and `lib/js8/js8dec.f90` lines 356 to 410 (`/src/v220` in the test machine, read, not run) | Run and counted; the two JS8Call sources read in part |
| S186 | Dead-start test, 2026-11-30/12-01: search summaries on Viterbi's ratio threshold test (Yang and Hanzo's papers at eprints.soton.ac.uk, a NASA/JPL record ntrs.nasa.gov/citations/20060035609; not read in full); test machine `js8live`: `scorecard\live\patch_orb.py` (`/tmp/b_f28orb`), `ora_all2.py`, `ds_fit.py` (result `tn_out\ora_all2.jsonl`); test copy `scorecard\live\patch_ds.py` on the working tree's source (`/src/w_f28ds`, `/tmp/b_wds`; env `JS8_DS=1 JS8_DS_K=5 JS8_DS_SYNC=9 JS8_DS_ALIVE=24`, `JS8_DS_NOHINT=1` for the variant without hints), control `/tmp/b_xs` (`f28d30c`, built from the working tree); `ds_run.py`, `ds_sum.py` (results `tn_out\ds1.jsonl` to `ds4.jsonl`, made with the old test program and names-only heard lists); `/tmp/clip_ab3.py` with `tn_out\senders_dt3.txt` (results `tn_out\ds_all_a24.jsonl` with hints, `ds_all_nh.jsonl` without), `ab_sum.py`; `clip_ab.py` + `fake_check.py` with `tn_out\senders_fake2_dt.txt` (results `tn_out\fk_ds24.jsonl`, `fk_dsnh.jsonl`); `noise_hint.py`; `scorecard\.real_dec.py ds` (`EST_MULT=3.5`) and `.nk_lab_sum.py sr ds` (results `scorecard\real_out\*.ds.tsv`); `/tmp/cpu3.py` | Run and counted; the papers from summaries only |
| S187 | Decode time and processor use, 2026-12-01: test machine `js8cpu` (ubuntu:24.04, Docker `--security-opt seccomp=unconfined`; removed after) with `js8core-wav-decode-test` built from the working tree at `f28d30c` (`/tmp/b`), `scorecard\bin\dec-orig`, `dec-v303`; counting wrapper `scorecard\.cpu_pecount.c`; copies of `scorecard\.cpu_startup.py` and `.cpu_run.py` writing to `scorecard\cpu_out_f28d30c\` (estimates crowd60 318 s, ecrowd 369 s, bcrowd 150 s, ccrowd 75 s, rn_flat 26 s, noise4 16 s, start-up 16 s; limits 10% over); `scorecard\.cpu_sum.py` on a copy with `ccrowd` batch 5 left out | Run and counted |
| S188 | Hint retry from 30 live symbols, repeats counted, Deep sync count traced, 2026-12-01: test machine `js8live` with `/tmp/b_wds` and `/tmp/b_xs` of [S186] (wrappers `/tmp/al_*.sh`), runner `alive_run.py` (each saved period with its stored clip and heard list from `tn_out\ds_all_nh.jsonl`; results `/tmp/al_out.jsonl`, `al_deepall.jsonl`, `al_fk_out.jsonl` from `tn_out\fk_ds24.jsonl`), `al_sum.py`; `noise_hint.py`; `/tmp/cpu3.py` with `tn_out\senders_dt3.txt`; repeat count `repeats2.py` on `scorecard\live\newclips3\live.jsonl`; trace `six_trace.py` with `/tmp/b_f28ora` of [S185] on the 6 Normal-only frames of `tn_out\ds_all_nh.jsonl`; scripts in the session scratchpad | Run and counted |
| S189 | Three ideas in one test copy, 2026-12-01: `scorecard\live\patch_three.py` (env `JS8_SYNCFIX`, `JS8_SBP`, `JS8_COMB`) on a copy of the working tree at `8dda518` (decoder = `f28d30c`), `/src/w_three`, `/tmp/b_three` (match log `JS8_COMB_LOG` added for the mechanism check); runners `alive_run.py`, `comb_run.py` (results `/tmp/t3_sbp_out.jsonl`, `t3_deep_all.jsonl`, `t3_fk_out.jsonl`, `t3_comb_out.jsonl`), `noise_hint.py`, `cpu3.py`; F. Krieg et al., arXiv 2410.23980 [S74], section III-E (read through a fetch helper); Li and Yu, "Boosting Ordered Statistics Decoding of Short LDPC Codes with Simple Neural Network Models", arXiv 2404.14165v5 (read through a fetch helper); P. Schläfer et al., AEECT 2015 (cited by Krieg et al., not read) | Run and counted; papers read through fetch reports |
| S190 | Dead-start retry built, 2026-12-02: `src\decoder\legacy_decoder.cpp` in the working tree, copied to `/src/w_built` in `js8live`, built Release with tests in `/tmp/b_built` (19 test programs built by name; `ctest`); fixtures `scorecard\wav0\A_*.wav`, `E_*.wav`; `alive_run.py` (results `/tmp/bt_out.jsonl`, `/tmp/bt_fk.jsonl`) compared with `tn_out\ds_all_nh.jsonl`, `tn_out\fk_dsnh.jsonl`, `/tmp/al_out.jsonl` and `/tmp/t3_fk_out.jsonl` of [S188] [S189]; `noise_hint.py`; `/tmp/cpu3.py` | Run and counted |
| S191 | Engine decode point, 2026-12-02: `src\engine\engine.cpp` (`build_slot_plans`, `slot_ready`, `kTurboRetryFrames`) read; JS8Call-improved tag v3.0.3 (https://github.com/JS8Call-improved/JS8Call-improved, shallow clone in the scratchpad) `JS8_UI/mainwindow.cpp` (`decode`, `isDecodeReady`, `decodeEnqueueReadyExperiment`), `JS8_Mode/JS8Submode.cpp`, `JS8_Mode/JS8.cpp` (window copy) read, `JS8_USE_EXPERIMENTAL_DECODE_TIMING` searched (defined nowhere); test machine `js8live`, `scorecard\live\late_run.py` with `/tmp/b_built` on the rows of `/tmp/al_rows.jsonl` (results `/tmp/late1all.jsonl`) | Read; counted |
| S192 | Frames heard before, 2026-12-02: `scorecard\live\newclips3\live.jsonl`, `scorecard\live\repeat_count.py` (run in `js8live`) | Counted |
| S193 | Known frequency and time, 2026-12-02: the same log, `scorecard\live\known_place.py` | Counted |
| S194 | Repeated hint tries, 2026-12-02: `src\decoder\legacy_decoder.cpp` (`attempt_decode` hint tries, the retries in the candidate loop) read; test copy `scorecard\live\patch_nohr.py` (`/src/w_nohr`, `/tmp/b_nohr`, wrappers `/tmp/nh_*.sh`); `alive_run.py` (results `/tmp/nh_n.jsonl`, `/tmp/nh_dall.jsonl`); `scorecard\live\nohr_cpu.py` on `crowd60`, `bcrowd`, `ccrowd`, `ecrowd`; `scorecard\live\nohr_cpu_live.py` on the 1,420 periods | Tested; counted |
| S195 | Fast and Turbo live, 2026-12-02: `scorecard\live\speed_gap.py` on `newclips3\live.jsonl` and, over SSH, on the VPS `~/js8live/results/live.jsonl` from 21:18:42 UTC 30 Nov (read in place); section 15's figures | Counted |
| S196 | Heartbeat list test, 2026-12-02: test copy `scorecard\live\patch_hbl.py` on a copy of the working tree (`/src/w_hbl`, `/tmp/b_hbl`); lists `scorecard\live\hb_lists.py` from `newclips3\live.jsonl` (`/tmp/hb_lists.jsonl`), made-up frames `scorecard\live\hbfake.cpp` (`/tmp/hbfake`); runner `scorecard\live\hb_run.py` (results `/tmp/hb_n.jsonl`, `/tmp/hb_d.jsonl`), `hb_sum.py`; noise `/tmp/hb_noise.py` (`noise4`, `bnoise`, `cnoise`, `enoise`, `enoise3`); processor `/tmp/hb_cpu.py`; `src\engine\callsign_hints.hpp` read; JS8Call Plus `JS8_Mode/JS8.cpp` (`plusHints`) searched | Tested; counted |
| S197 | Heartbeat matching built, 2026-12-02: `include/js8core/decoder_state.hpp`, `src/decoder/legacy_decoder.cpp`, `src/engine/callsign_hints.hpp`, `include/js8core/engine.hpp`, `tools/wav_decode_test.cpp`, `tools/callsign_hints_test.cpp`; `ctest`; fixtures; `scorecard\live\hb_run2.py` (BIN = built decoder) against the [S196] results; `/tmp/hb_noise.py` on `/tmp/b_hb`; JS8Call Plus `vendor/js8core-plus` patched, `js8call-plus-build\build.ps1 -Step build` | Built; checked |
| S198 | Change-by-change measurement, 2026-12-02: recordings from the VPS live test (`server.py` recording, `recordings/YYYYMMDD-HH.bin`), copied to `scorecard\chain\rec\`; test machine `js8chain` (linux/amd64) with the 38 builds in `/opt/dec/`; `scorecard\chain\chain_prep.py`, `chain_run.py`, `chain_round.sh`, `chain_loop.sh`, `chain_table.py`, frame texts from `/opt/chain_note`; results `scorecard\chain\out\` (round 5, cut-off 20:53:10 UTC) | Running; counted to round 5 |
| S199 | Heartbeat misses, 2026-12-03: VPS `results/live.jsonl` (read over SSH, counting scripts piped in; `/tmp/hbshare.py` copied there), 14 clips copied to `scorecard\live\hbclips\` with per-period lists `rows.jsonl`; test machine `js8live`: builds `/tmp/b_f28` (`f28d30c`), `/tmp/b_hbc` (`928b364`), `/tmp/b_ds3` (working tree with the dead-start retry), `/tmp/b_nonear` (`928b364` + `JS8_NONEAR`); scripts `scorecard\live\hbmiss_run.py`, `hbclips\probe4.py` (`/tmp/frame_probe`), `hbclips\tonepow.py`, `hbclips\nn_text.py`, `nonear_runs.sh` with `hb_run2.py` on `/tmp/al_rows.jsonl` and `/tmp/al_fk.jsonl`, `fake_check.py`; `/tmp/unpack` rebuilt from `hbclips\unpack_tool.cpp`; rule removed: `/tmp/b_ds3` (working tree), recorded audio in `js8chain` with a copy of `scorecard\chain\chain_run.py` in `scorecard\live\hbclips\chainnr\` (build `wtnr`, results `wtnr.*.jsonl`, side-by-side processor runs `cpu\`), `compare.py` | Run and counted; rule removed |
| S200 | Heartbeat-list senders, 2026-12-03: live log `scorecard\live\newclips3\live.jsonl` (sender counts, script in the session scratchpad); test copy `scorecard\live\hbsend\patch_hbsend.py` on `e32cb68`; test machine `js8live`: `/tmp/b_e32`, `/tmp/b_hbs`, Deep parts `/tmp/b_dp` (`scorecard\live\patch_deepparts.py` on `e32cb68`), `/tmp/dp4.py`, `/tmp/hbs_run.py` (from `hbmiss_run.py`), `/tmp/one.py`; recorded audio in `js8chain` with a copy of `scorecard\chain\chain_run.py` in `scorecard\live\hbsend\` (builds `e32`, `hbs`, results `out\`), `compare.py` | Run and counted |
| S201 | SNR fix and 32 heard stations, 2026-12-03: `scorecard\live\snrfix\` (`patch_snrfix.py` on `e32cb68`'s `legacy_decoder.cpp`, `patch_test32.py` on `tools/callsign_hints_test.cpp`, `chain_run.py` with `MAXHEARD`, `compare.py` with `OUT`, `snr_check.py` against `vps_hbreplies.jsonl` (VPS `results/live.jsonl` heartbeat-reply rows, periods 1796237000 to 1796252400), `sender_place.py`; results `out\` first run with builds `e32`, `snr` (from 7 sync), `snr32`, `snr9`; `out2\` side-by-side run `e32`, `snr9`, `snr9_32`); test machine `js8chain`, `/src/snr*`, `/bld/snr*`, `/opt/dec/snr*`, `/tmp/cp` periods; live-log station counts per 10 minutes from `scorecard\live\newclips3\live.jsonl` (script in the session scratchpad); `src` built and tested as `/src/wt2` | Built; run and counted |
| S202 | Heartbeat memory 1 hour, 2026-12-03: `src/engine/callsign_hints.hpp`, `include/js8core/engine.hpp`; `src` built and tested as `/src/wt3` in `js8chain`; `scorecard\live\snrfix\chain_run.py` with `HBHOURS`, build `snr9_32`, results `out3\` (`hb24`, `hb1`), `compare.py`; grid changes from `scorecard\live\newclips3\live.jsonl` (script in the session scratchpad) | Built; run and counted |

# CTAGDRC

A WCLAP port of [CTAGDRC](https://github.com/p-hlp/CTAGDRC) by Phillip Lamp (GPL-3.0, commit c113ccc of 2020-11-24, there are no releases or
version numbers). It is not an official build.

Build: `scripts/build-port.sh ../ctagdrc` in `circuit-forge`. The original has a Projucer file only, `wclap/CMakeLists.txt` stands for it here.

## What works

`check-port.sh` passes. Tried by script in the kit's test page: every knob and button, the meter and its menu, loading a state with the editor
open, reopening, everything also while the host has paused the audio.

The sound is identical to the bit with the unchanged original, built with JUCE 6.0.8 (the oldest with CMake; the original has 5.4.7, whose
parameters and gains are the same), in 131 of 134 settings: every parameter, 44.1 to 192 kHz, blocks of 1 to 1000 and of changing size,
parameters that change while it plays. In the other three AutoRelease is switched off once: JUCE 8 rounds 140 ms differently, 6e-8 at most.
`module.wasm` differs by -147 dB or less.

## What was changed

- The settings are saved. The original forgets all of them when a project is closed.
- Mono crashed the original: it reads a second channel.
- An infinite input sample or an empty block silenced the original until it was loaded again, or broke its automatic makeup. It recovers now.
- A reset by the host clears the envelopes and delays. The original ignores it, and after a very loud sample it stays quiet for a long time.
- `SIMDMath::sum` adds in plain C++ in the order of the original's SSE code.
- The original's power symbol has no known origin: `wclap/images/power_white.svg` is our own.

## As in the original

- A new instance compresses from -20 dB with an attack of 10 ms, though it shows -10 dB and 2 ms, until these knobs are moved for the first
  time. Setting the values that are shown already changes nothing. A saved project keeps this.
- The detector takes the right channel without its negative half (`Compressor::process`).
- Switched off, the signal isn't delayed though the latency of look-ahead (5 ms) is still reported.
- Look-ahead starts with what its delay held when it was last on: a click of up to 5 ms. The power switch clicks, too.
- The automatic makeup and the crest factor work per block, so the sound depends on the host's block size.

Not tested: the page in a native host, long sessions, touch.

# DOOMIFY VST3 — source project

DOOMIFY is a JUCE-based **audio effect** plug-in prototype for Windows and FL Studio.
Put it on an audio/instrument mixer track and it processes the sound coming into it.

## Four styles
- **DOOMify** — strongest glitch/stutter character and abrasive distortion.
- **ETERNALify** — heavier saturation and more noise, reduced glitching.
- **DARKIFY** — sustained dense distortion/noise with very little stutter.
- **DAISYFY** — restrained crunchy distortion and a more groove-friendly tone.

Controls: Drive, Noise, Glitch, Tone, Mix, Output.

## Important sound-design note
This first version is an effect processor, not an automatic guitar synthesizer.
It can distort, filter, crush, stutter and layer noise onto an existing sound. It cannot
reliably turn a piano melody into a perfectly played electric-guitar performance.
For the strongest results, feed it a synth, guitar, bass, or already harmonically rich sound.
The four styles are original sound-design interpretations, not samples or recreations
of copyrighted DOOM soundtrack recordings.

## Build on Windows 11

You need:
1. Visual Studio 2022 (install **Desktop development with C++**).
2. CMake (install with Visual Studio or from cmake.org).
3. An internet connection for the first configure; CMake downloads JUCE 8.0.6.

### Build
1. Extract this folder.
2. Open **x64 Native Tools Command Prompt for VS 2022**.
3. Change directory into this extracted `DOOMIFY_VST3_Source` folder.
4. Run:

```bat
cmake -S . -B build -A x64
cmake --build build --config Release
```

The VST3 should be generated under a path similar to:

```text
build\DOOMIFY_artefacts\Release\VST3\DOOMIFY.vst3
```

Copy `DOOMIFY.vst3` into:

```text
C:\Program Files\Common Files\VST3\
```

Then open FL Studio, go to **Options > Manage plugins**, and scan for plugins.

## Notes
- This is source code, not a precompiled `.vst3` binary.
- The build needs a Windows C++ compiler and JUCE; those are not bundled in this ZIP.
- Test at low monitor volume first. Distortion and noise can create loud peaks.
- This is an initial prototype. The glitch timing and noise are intentionally simple and
  should be refined by listening in FL Studio.

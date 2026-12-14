# Alpha Echo Studio 1.1.0

[Download the Windows x64 package](dist/Alpha-Echo-Studio-1.1.0-Windows.zip?raw=true) · [Setup guide](Install.txt) · [Max for Live companion](Companion/)

![Alpha Echo Studio editor](Studio.png)

Studio installs alongside Alpha Echo 1.0.1. In Live 12 Suite, place Alpha Echo Link immediately after Studio on the same chain. Keep the AMXD and JavaScript file together. The companion provides docked controls and passes stereo audio through.

The Windows VST3 passed native host, timing, preset, automation and audio stress tests. Companion tests use a simulated Live API. In-Live scanning, linking, playback and set recall still need verification.

From the repository root, run `node tests/companion.js` to check the mappings. With NumPy and Pedalboard installed, run `python tests/audio.py "path/to/inner/Alpha Echo Studio.vst3"` for the stress tests and demo render.

Windows ZIP SHA-256 is `7d746a09fd8e9e7ca5bc10d3e36f2e9f5b8bdd91db5d7f8a083976a4e8935ac1`.

Choose Mode to keep the current knobs, or load one of four factory presets to change all controls. Save as writes a .alphaecho preset and Open recalls it. DAW projects store parameters. Use 100% Mix on an effects send.

- Classic tape adds soft saturation, wow, flutter and a 9.5 kHz tone ceiling.
- Clean digital gives a single tap. Set Drive, Wow and Flutter to zero for clean repeats.
- Dub space adds three taps, saturation, modulation and a 5.8 kHz ceiling.
- Modern stereo spreads left and right delay times by up to ±25% using Width on stereo tracks.

Free time covers 5–2000 ms. Sync uses the host tempo (120 BPM fallback, 30 BPM lower limit). The four-beat division assumes 4/4. Ping-pong sums the input to mono for the first left echo and alternates sides. Use Normal for stereo input separation. Changes to time, division, tempo, stereo spread and tap pattern use 25 ms crossfades. Tape modulation still intentionally varies pitch. Feedback tops out at 95%. The two output meters show peak levels. All 14 parameters support automation.

## Build

Install CMake 3.22+, Git and a C++17 compiler (Visual Studio 2022 Desktop development with C++ on Windows, Xcode on macOS). Linux needs JUCE development dependencies including X11, Xrandr, Xinerama, Xcursor, Xcomposite, ALSA, FreeType and Fontconfig. From this directory run

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release --target AlphaEcho_VST3

CMake downloads JUCE 7.0.12. Look under build/AlphaEcho_artefacts/Release/VST3. Copy the entire plugin bundle to C:\Program Files\Common Files\VST3 on Windows or ~/Library/Audio/Plug-Ins/VST3 on macOS. These builds are unsigned. Review JUCE and bundled dependency licenses before distribution.

For automated host checks install Python packages numpy and pedalboard and run

    python test.py "/path/to/Alpha Echo Studio.vst3"

Compile timing.cpp as a standalone C++17 executable with assertions enabled to run the long-delay regression test. See [assessment](ASSESSMENT.md) for results and limitations and [licensing](NOTICE.md) for the distinction between the MIT project files and GPLv3 binaries.

## 1.0.1 safety controls

Output gain ranges from −36 to +12 dB and defaults to 0 dB. A stereo-linked sample peak limiter follows the mix and gain, including at 0% Mix. It has instant attack, an 80 ms release time constant and a −0.5 dBFS ceiling. It adds no lookahead latency. Inter-sample peaks and downstream processing can still exceed that ceiling. Reduce gain if heavy limiting sounds distorted.

The delay write path soft-limits above 0.8 amplitude and rejects non-finite input. Feedback stays at or below 95%. Time changes blend two stationary taps. Continuous automation picks up the latest target after each fade and can briefly blend differently phased repeats.

Save as always creates a new .alphaecho file. Use a unique name even if you type another extension. Older presets without Output gain load at unity.

Compile safety.cpp with C++17 and assertions enabled to test automation, feedback, limiting and exclusive preset creation. For the Windows smoke test, compile winhost.cpp with the bundled VST3_SDK include path and NOMINMAX defined. Run beside the inner Alpha Echo Studio.vst3 module. This is a minimal test host.

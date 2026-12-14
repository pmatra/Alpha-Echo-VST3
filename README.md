# Alpha Echo

See [Install.txt](Install.txt) for Windows 11 and Ableton Live. Close Live and move the previous build outside all plugin scan paths before installing this replacement. Back up saved sets and presets first.

For Linux x86-64 copy the complete Alpha Echo.vst3 directory to ~/.vst3/ and rescan in your DAW. Built on Debian 13. Older Linux distributions may need a local rebuild.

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

    python test.py "/path/to/Alpha Echo.vst3"

Compile timing.cpp as a standalone C++17 executable with assertions enabled to run the long-delay regression test. See [assessment](ASSESSMENT.md) for results and limitations and [licensing](NOTICE.md) for the distinction between the MIT project files and GPLv3 binaries.

## 1.0.1 safety controls

Output gain ranges from −36 to +12 dB and defaults to 0 dB. A stereo-linked sample peak limiter follows the mix and gain, including at 0% Mix. It has instant attack, an 80 ms release time constant and a −0.5 dBFS ceiling. It adds no lookahead latency. Inter-sample peaks and downstream processing can still exceed that ceiling. Reduce gain if heavy limiting sounds distorted.

The delay write path soft-limits above 0.8 amplitude and rejects non-finite input. Feedback stays at or below 95%. Time changes blend two stationary taps. Continuous automation picks up the latest target after each fade and can briefly blend differently phased repeats.

Save as always creates a new .alphaecho file. Use a unique name even if you type another extension. Older presets without Output gain load at unity.

Compile safety.cpp with C++17 and assertions enabled to test automation, feedback, limiting and exclusive preset creation. For the Windows smoke test, compile winhost.cpp with the bundled VST3_SDK include path and NOMINMAX defined. Run beside the inner Alpha Echo.vst3 module. This is a minimal test host.

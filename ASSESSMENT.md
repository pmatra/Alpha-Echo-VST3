# Alpha Echo VST3 assessment

## Fixed and verified

- **Timing, high impact.** With 30 BPM, a four-beat division and 100% Modern width, the original eight-second buffer clipped the ten-second right tap. The buffer now covers ten seconds plus modulation. The C++ regression test measured first arrivals at samples 288000 and 480000 in stereo, and 384000 in mono at 48 kHz.
- **Build consistency.** The earlier Linux and Windows builds used different JUCE generations. Both now use 7.0.12, and CMake verifies the dependency archive hash. The builds here used direct GCC and MinGW compilation. Native Visual Studio and the CMake build remain unverified.
- **Identity.** The Linux host and Windows factory reported Alpha Echo. New files use .alphaecho. The loader retains the previous file filter and XML identifier for migration. Manufacturer and plugin codes stayed fixed. Avoid installing both builds at once.

## Test coverage

Pedalboard on Linux processed all four modes at 44.1, 48 and 96 kHz. Tests checked finite output, digital ping-pong timing, stereo offset, default tempo sync, dry passthrough and Mix recall. Mono at 95% feedback passed at block sizes 1, 64, 511 and 2048. Run test.py and timing.cpp as described in README.md.

Under Wine the unsigned Windows x64 module initialized, returned its audio and controller classes and unloaded. This check does not cover audio, GUI or scanning in Windows Live.

## 1.0.1 verification

Linux host tests passed, including the new output gain, recall, stereo limiting and timing tests. Linux and Windows (Wine) safety tests preserved existing presets after direct and extension collisions, checked rapid automation on a 440 Hz tone, and measured peaks of 0.944061 or less across all modes under 95% feedback and +12 dB gain. Wine also ran a Windows VST3 host at 48 kHz for 100 stereo blocks of 512 samples and verified limited output and a delayed return. No Windows 11 or Live session was available.

## Remaining findings

- **Low, resource use.** Every instance allocates about 14.7 MiB for delay lines at 192 kHz. Crossfades temporarily process both tap configurations. No real-time performance benchmark was run.
- **Release checks outstanding.** On Windows 11 test Live scanning, editor controls, save/open including legacy presets, old project recall, tempo changes and offline bounce. No native macOS testing or full license audit was performed.

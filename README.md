# Alpha Echo Studio 1.1.0 and Alpha Echo Link 1.1.3

Alpha Echo Studio is a stereo delay with four modes, tempo sync, ping-pong routing, tape modulation and a stereo-linked output limiter.

## Downloads for Ableton Live 12

| Download | What to use it for |
| --- | --- |
| [Windows x64 package with Studio 1.1.0 and Link 1.1.3](dist/Alpha-Echo-Studio-1.1.0-Link-1.1.3-Windows.zip?raw=true) | First installation. Includes the VST3, optional docked controls, source, setup guide and audio demo. |
| [Alpha Echo Link 1.1.3 only](dist/Alpha-Echo-Link-1.1.3.zip?raw=true) | Upgrade the docked controls if Studio 1.1.0 is already installed. |

You only need one download. If you're upgrading Link, extract its folder, keep the two files together and replace the old Link device in a copy of your set. Leave Studio in place and follow steps 5 and 6.

### What changed in Link 1.1.3

The docked dials now cover the full Studio ranges. The Studio VST3 binary is unchanged.

| Control | Previous maximum | Corrected range |
| --- | ---: | ---: |
| Time (Free mode) | 260 ms | 5–2,000 ms |
| Low Cut | 275 Hz | 20–1,800 Hz |
| High Cut | 2,255 Hz | 2,000–20,000 Hz |

## 1. System requirements

- Windows 11, 64-bit
- Ableton Live 12 with VST3 support
- Max for Live for the optional docked interface, included with Live 12 Suite

Studio processes the audio and provides the floating editor. Link is a separate Max for Live device that controls Studio in Live's Device View. Studio also works on its own.

## 2. Install the VST3 plug-in

1. Download the Windows x64 package above and close Ableton Live.
2. Right-click the ZIP in Windows Explorer and choose **Extract All**.
3. Copy the entire **Alpha Echo Studio.vst3** folder into `C:\Program Files\Common Files\VST3\`. Approve the Windows administrator prompt if required.
4. Check that the folder structure matches this example.

```text
C:\Program Files\Common Files\VST3\
└── Alpha Echo Studio.vst3
    └── Contents
        └── x86_64-win
            └── Alpha Echo Studio.vst3
```

Keep the complete bundle intact. The inner file alone is insufficient. Studio has a separate plug-in ID, so you can keep the original Alpha Echo 1.0.1 installed for older sets.

## 3. Enable the plug-in in Live

1. Launch Live 12. Press **Ctrl + ,** to open Settings.
2. Select **Plug-Ins**. Under **Plug-In Sources**, enable **Use VST3 Plug-In System Folders**.
3. Click **Rescan** and allow the scan to finish.
4. Close Settings, select **Plug-Ins** in Live's Browser and search for **Alpha Echo Studio**.

If Studio is missing, hold **Alt** while clicking **Rescan** to start a full scan.

## 4. Add Studio to a track

1. Select an audio track or a MIDI track with an instrument.
2. Drag **Alpha Echo Studio** from the Browser into Device View. On a MIDI track, place Studio after the instrument.
3. Click the wrench icon in Studio's title bar to open the floating editor.

![Alpha Echo Studio editor](Studio.png)

The editor provides all 14 parameters, factory presets and custom preset files. For the VST3 alone, skip to step 8.

## 5. Install the optional Max for Live companion

Open the **Companion** folder in the Windows package or the **Alpha Echo Link 1.1.3** folder in the standalone ZIP. Keep these two files together.

```text
Alpha Echo Link 1.1.3.amxd
AlphaEchoLink113.js
```

1. In Live's Browser, find **User Library** under **Places**.
2. Right-click it and choose **Show in Explorer** if available. Copy the folder containing both files into your User Library.
3. Alternatively, click **Add Folder** under **Places** and select the extracted folder containing both files.
4. Search for **Alpha Echo Link 1.1.3** in the Browser.

The JavaScript file connects the docked controls to Studio. Keep it beside the AMXD file.

## 6. Dock the controls and connect Link

1. Leave the Studio device named **Alpha Echo Studio**.
2. Drag **Alpha Echo Link 1.1.3.amxd** immediately to the **right** of Studio in the same device chain.
3. Click **Link**. Check for **Studio left / 14 linked** in the status area.

```text
Audio track     → Alpha Echo Studio → Alpha Echo Link 1.1.3 → Output
MIDI instrument → Alpha Echo Studio → Alpha Echo Link 1.1.3 → Output
```

Close the floating editor and double-click Studio's title bar to collapse it. Keep both devices enabled. Link passes stereo audio through and meters its input.

Link 1.1.3 also checks the device on its right. **Studio right / 14 linked** means the controls are connected but the meters show the signal before Studio. If both neighbors are Studio, the left one takes priority.

**Avoid double processing.** The original Alpha Echo and Alpha Echo Studio are separate effects. If both are active in the chain, both process audio. Bypass the original if you want only Studio.

## 7. Expose missing parameters

1. Click Studio's triangle to expand its parameter panel.
2. Click **Configure** and open the floating editor using the wrench.
3. Click or adjust the missing controls and confirm they appear in Live's parameter panel.
4. Click **Configure** again to finish, then click **Link** on the companion.

To reuse the layout, right-click Studio's title bar and choose **Save as Default Configuration**.

## 8. Test the audio

Start at a low monitoring level and play a loop. Try these settings.

| Parameter | Value |
| --- | --- |
| Mode | Clean digital |
| Clock | Free |
| Time | 250 ms |
| Feedback | 35% |
| Mix | 30% |
| Routing | Normal |
| Drive, Wow and Flutter | 0% each |
| Output gain | 0 dB |

Listen for a clear repeat that gradually fades. Switch **Clock** to **BPM sync**, select **1/4** and change the project tempo. The repeats should follow the beat. If you use Link, adjust Mix there and verify that Studio follows.

## 9. Use Studio on a return track

Create a return track, add Studio and optionally place Link immediately after it. Set **Mix to 100%** and adjust the send level on each source track.

## 10. Troubleshooting

| Problem | What to check |
| --- | --- |
| Studio is missing from the Browser | Verify the folder structure in step 2 and perform a full rescan. |
| The VST3 panel looks empty or black | Click the wrench to open Studio's editor. Load Link separately for docked controls. |
| Expected Alpha Echo Studio or Place Studio beside Link | Use Link 1.1.3, check the Studio name and place Studio immediately to the left of Link. |
| Controls stay at zero | Click Link and check for 14 linked parameters. |
| Waiting for Live | Right-click the AMXD in Live’s Browser and choose **Show in Explorer**. Live may have imported only the device. Copy `AlphaEchoLink113.js` beside that exact AMXD, reload Link and click **Link**. |
| Missing parameters | Follow step 7 to expose all 14 controls. |
| Excessive or doubled echoes | Check for multiple active delay effects. |
| Time is unavailable | Set Clock to Free. |
| Width is unavailable | Select Modern stereo. |
| No audible echo | Check Mix, Feedback, track routing and device activation. |
| A preset won't open | Use Studio for `.alphaecho` files and Link for Link JSON files. |

## 11. Save a reusable Audio Effect Rack

1. Select Studio and Link together using their title bars.
2. Press **Ctrl + G** to create an Audio Effect Rack.
3. Rename it **Alpha Echo Studio** and click the rack's Save icon.
4. Save the rack in your User Library. Reload it in a test set and confirm the link status.

Keep the plug-in installed and the companion files together when reusing the rack.

## Official Ableton documentation

- [Installing VST plug-ins on Windows](https://help.ableton.com/hc/en-us/articles/209071729-Using-VST-plug-ins-on-Windows)
- [Working with Instruments and Effects](https://www.ableton.com/en/live-manual/12/working-with-instruments-and-effects/)
- [Audio Effect Racks](https://www.ableton.com/en/live-manual/12/instrument-drum-and-effect-racks/)

## Verification and checksums

The Windows VST3 passed native host, timing, preset, automation and audio stress tests. In Ableton Live 12 Suite on Windows, Link 1.1.3 displayed all 14 controls and reported **Studio left / 14 linked**. The three corrected dials reached their full maximums in Studio. The Amber reel preset restored the original values. This session did not test audio playback or saved-set recall.

From the repository root, run `node tests/companion.js` to check the mappings. With NumPy and Pedalboard installed, run `python tests/audio.py "path/to/inner/Alpha Echo Studio.vst3"` for the stress tests and demo render.

| ZIP | SHA-256 |
| --- | --- |
| Studio 1.1.0 with Link 1.1.3 | `ba529ccf4847a5ab97e8bc3500d694b9789c3597726e8be85cf95d4c6ddabeac` |
| Link 1.1.3 only | `732704e4a32f0b8a67abf2b25e53807b4f26cdac6be7af0c1e254ba2d6e64a13` |

## Studio editor and delay modes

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



# Alpha Echo licensing

The MIT license in LICENSE covers the original Alpha Echo source, tests and documentation. The combined plugin builds use the GPL version 3 option for JUCE 7.0.12 and its bundled Steinberg VST3 SDK. See licenses/GPL-3.0.txt. Preserve notices and supply complete corresponding source and build instructions with any redistribution under this option. Private storage does not change recipients’ rights. No proprietary license is claimed.

JUCE is copyright Raw Material Software Limited. See licenses/JUCE.md and JUCE-ISC.txt for the framework terms and permissive modules. Steinberg Media Technologies GmbH owns the VST marks and SDK rights. See licenses/VST3-SDK.txt. Embedded components retain their individual notices in the accompanying JUCE source archive. The Windows toolchain includes MinGW-w64 (licenses/MinGW.txt) and GCC runtime libraries subject to the GCC Runtime Library Exception. Pedalboard and NumPy are external test dependencies only.

The exact JUCE source archive comes from the URL and SHA-256 pinned in CMakeLists.txt. For offline builds extract that archive and pass -DFETCHCONTENT_SOURCE_DIR_JUCE=/absolute/path/to/JUCE-7.0.12 during configuration.

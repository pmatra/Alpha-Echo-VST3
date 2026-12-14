cmake_minimum_required(VERSION 3.22)
project(AlphaEcho VERSION 1.1.0 LANGUAGES C CXX)
include(FetchContent)
FetchContent_Declare(JUCE URL https://codeload.github.com/juce-framework/JUCE/tar.gz/refs/tags/7.0.12 URL_HASH SHA256=94e3b35e1990cd67f59736bb5e1eff1cfd9590b16fea82696f309a8f59452434)
FetchContent_MakeAvailable(JUCE)
juce_add_plugin(AlphaEcho
    COMPANY_NAME Aura
    BUNDLE_ID audio.aura.alphaechostudio
    PLUGIN_MANUFACTURER_CODE Aura
    PLUGIN_CODE EcS2
    FORMATS VST3
    VST3_CATEGORIES Fx Delay
    PRODUCT_NAME "Alpha Echo Studio")
target_sources(AlphaEcho PRIVATE Plugin.cpp Echo.h Preset.h)
target_compile_features(AlphaEcho PRIVATE cxx_std_17)
target_compile_definitions(AlphaEcho PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(AlphaEcho PRIVATE juce::juce_audio_processors)

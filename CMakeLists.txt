
cmake_minimum_required(VERSION 3.22)
project(DOOMIFY VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DOOMIFY
    COMPANY_NAME "DOOMIFY Audio"
    BUNDLE_ID "com.doomify.audio"
    PLUGIN_MANUFACTURER_CODE Dmfy
    PLUGIN_CODE Dm01
    FORMATS VST3 Standalone
    PRODUCT_NAME "DOOMIFY"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(DOOMIFY PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

juce_generate_juce_header(DOOMIFY)

target_compile_features(DOOMIFY PRIVATE cxx_std_17)

target_compile_definitions(DOOMIFY PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(DOOMIFY PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

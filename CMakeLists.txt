
cmake_minimum_required(VERSION 3.22)

project(DMCGKeyFinder VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DMCGKeyFinder
    COMPANY_NAME "DMCG"
    PLUGIN_MANUFACTURER_CODE DMCG
    PLUGIN_CODE DKFD
    FORMATS VST3
    PRODUCT_NAME "DMCG KeyFinder"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
)

target_sources(DMCGKeyFinder PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_features(DMCGKeyFinder PRIVATE cxx_std_17)

target_link_libraries(DMCGKeyFinder PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
)

juce_generate_juce_header(DMCGKeyFinder)

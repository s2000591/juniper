cmake_minimum_required(VERSION 3.22)
project(Juniper VERSION 0.12.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Static MSVC runtime: no Visual C++ redistributable needed on the user's machine
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(JP_BUILD_TESTS "Build engine test (no JUCE)" OFF)

if(JP_BUILD_TESTS)
    add_executable(engine_test tests/engine_test.cpp)
    target_include_directories(engine_test PRIVATE Source lib/kirjasto/include)
    return()
endif()

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.17-security
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Juniper
    COMPANY_NAME "Attic Workshop"
    PRODUCT_NAME "Juniper"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE S2k5
    PLUGIN_CODE Jnp1
    VST3_CATEGORIES Instrument Synth
    FORMATS VST3 Standalone)

target_sources(Juniper PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)
target_include_directories(Juniper PRIVATE lib/kirjasto/include)

target_compile_definitions(Juniper PUBLIC
    JP_VERSION="${PROJECT_VERSION}"
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Juniper
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

option(JP_BUILD_SHOT "Build UI screenshot tool" OFF)
if(JP_BUILD_SHOT)
    juce_add_console_app(UiShot PRODUCT_NAME "UiShot")
    target_sources(UiShot PRIVATE tests/UiShot.cpp Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_include_directories(UiShot PRIVATE Source lib/kirjasto/include)
    target_compile_definitions(UiShot PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JP_NO_PLUGIN_ENTRY=1 JP_VERSION="${PROJECT_VERSION}")
    target_link_libraries(UiShot PRIVATE juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
endif()

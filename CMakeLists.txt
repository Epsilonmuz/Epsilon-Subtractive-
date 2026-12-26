cmake_minimum_required(VERSION 3.22)
# Must come BEFORE project(): afterwards the cache entry already exists (empty) and this is ignored,
# so the plugin silently requires the build machine's own macOS version.
set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS")
project(EpsilonSubtractive VERSION 1.0.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_subdirectory(JUCE)

option(SUBTRACTIVE_COPY_AFTER_BUILD "Copy the plugin into the system plugin folders after building" OFF)

juce_add_plugin(EpsilonSubtractive
    COMPANY_NAME "Epsilon Sounds"
    COMPANY_WEBSITE "https://github.com/Epsilonmuz"
    BUNDLE_ID com.epsilonsounds.subtractive
    PLUGIN_MANUFACTURER_CODE Epsl
    PLUGIN_CODE EpSb
    PRODUCT_NAME "Epsilon Subtractive"
    FORMATS VST3 AU Standalone
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Fx EQ
    AU_MAIN_TYPE kAudioUnitType_Effect
    COPY_PLUGIN_AFTER_BUILD ${SUBTRACTIVE_COPY_AFTER_BUILD})

target_sources(EpsilonSubtractive PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_include_directories(EpsilonSubtractive PRIVATE Source)
juce_generate_juce_header(EpsilonSubtractive)

target_compile_definitions(EpsilonSubtractive PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(EpsilonSubtractive
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# Local Linux test bench (no ALSA/JACK headers needed)
option(SUBTRACTIVE_LINUX_TESTBENCH "Linux test bench without audio device backends" OFF)
if(SUBTRACTIVE_LINUX_TESTBENCH)
  target_compile_definitions(EpsilonSubtractive PUBLIC JUCE_ALSA=0 JUCE_JACK=0 JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XRENDER=0 JUCE_USE_XCURSOR=0 JUCE_USE_XINPUT=0)
endif()

# Always optimise, even Debug (an -O0 build lags on an Intel Mac)
target_compile_options(EpsilonSubtractive PRIVATE $<$<CONFIG:Debug>:-O3>)

# ---- tests ---------------------------------------------------------------
option(SUBTRACTIVE_TESTS "Build test tools" ON)
if(SUBTRACTIVE_TESTS)
  add_executable(engine_test tests/engine_test.cpp)
  target_include_directories(engine_test PRIVATE Source)
  target_compile_options(engine_test PRIVATE -O3)

  # Renders the real editor to a PNG and checks state save/load
  juce_add_console_app(ui_snapshot PRODUCT_NAME "ui_snapshot")
  target_sources(ui_snapshot PRIVATE tests/ui_snapshot.cpp Source/PluginProcessor.cpp Source/PluginEditor.cpp)
  target_include_directories(ui_snapshot PRIVATE Source)
  juce_generate_juce_header(ui_snapshot)
  target_compile_definitions(ui_snapshot PRIVATE
      JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_MODAL_LOOPS_PERMITTED=1
      JucePlugin_Name="Epsilon Subtractive"
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_ALSA=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_JACK=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_USE_XRANDR=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_USE_XINERAMA=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_USE_XRENDER=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_USE_XCURSOR=0>
      $<$<BOOL:${SUBTRACTIVE_LINUX_TESTBENCH}>:JUCE_USE_XINPUT=0>)
  target_link_libraries(ui_snapshot PRIVATE juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
endif()

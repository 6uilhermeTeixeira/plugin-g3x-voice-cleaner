cmake_minimum_required(VERSION 3.22)
project(G3XVoiceCleaner VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(G3X_BUILD_PLUGIN "Build JUCE plugin" ON)
option(G3X_BUILD_TESTS "Build DSP tests" ON)
add_library(G3XVoiceCleanerDSP STATIC src/Engine.cpp)
target_include_directories(G3XVoiceCleanerDSP PUBLIC src)
set_target_properties(G3XVoiceCleanerDSP PROPERTIES CXX_VISIBILITY_PRESET hidden)
if(MSVC)
  target_compile_options(G3XVoiceCleanerDSP PRIVATE /W4 /permissive-)
else()
  target_compile_options(G3XVoiceCleanerDSP PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(G3X_BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.1 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
  juce_add_plugin(G3XVoiceCleaner COMPANY_NAME "G3X Audio"
    BUNDLE_ID "com.g3xaudio.voicecleaner"
    PLUGIN_MANUFACTURER_CODE G3Xa PLUGIN_CODE VCle
    FORMATS VST3 Standalone PRODUCT_NAME "G3X Voice Cleaner"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE COPY_PLUGIN_AFTER_BUILD FALSE)
  target_sources(G3XVoiceCleaner PRIVATE src/PluginProcessor.cpp src/PluginProcessor.hpp src/PluginEditor.cpp src/PluginEditor.hpp)
  target_include_directories(G3XVoiceCleaner PRIVATE src)
  target_compile_definitions(G3XVoiceCleaner PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(G3XVoiceCleaner PRIVATE G3XVoiceCleanerDSP juce::juce_audio_utils)
endif()
if(G3X_BUILD_TESTS)
  enable_testing()
  add_executable(G3XVoiceCleanerTests tests/EngineTests.cpp)
  target_link_libraries(G3XVoiceCleanerTests PRIVATE G3XVoiceCleanerDSP)
  add_test(NAME G3XVoiceCleanerDSP COMMAND G3XVoiceCleanerTests)
endif()

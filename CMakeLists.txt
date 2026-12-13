cmake_minimum_required(VERSION 3.22)

# Read the version from a single source of truth
file(STRINGS VERSION SR_ACTIVE_VERSION LIMIT_COUNT 1)
project(SR_ACTIVE VERSION ${SR_ACTIVE_VERSION} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS version")
# Universal binary (Apple Silicon + Intel). Override with -DCMAKE_OSX_ARCHITECTURES=arm64 if Intel is dropped.
if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
endif()

option(SR_ACTIVE_DEV "Developer build: exposes internal voicing (prototype A/B, MID depth/Q, saturation)" OFF)
# Voicing baked into the build (release ID / name). C4 = the decided product sound (owner, 2026-12-13). Other values are for
# temporary listening builds only (same plugin ID, so they replace the installed SR-ACTIVE) - never distribute.
set(SR_ACTIVE_VOICING "C4" CACHE STRING "Voicing candidate: V1 C1 C2 C3 C4 (C4 = product)")
set(SR_VOICING_NAMES V1 C1 C2 C3 C4)
list(FIND SR_VOICING_NAMES "${SR_ACTIVE_VOICING}" SR_VOICING_INDEX)
if(SR_VOICING_INDEX LESS 0)
    message(FATAL_ERROR "SR_ACTIVE_VOICING must be one of: ${SR_VOICING_NAMES}")
endif()
if(NOT SR_ACTIVE_VOICING STREQUAL "C4" AND NOT SR_ACTIVE_DEV)
    message(WARNING "SR-ACTIVE listening build with voicing ${SR_ACTIVE_VOICING} (not the product sound). Do not distribute.")
endif()
set(SR_JUCE_PATH "" CACHE PATH "Existing JUCE 9.0.5 checkout (leave empty to download the pinned release)")

if(SR_JUCE_PATH)
    add_subdirectory(${SR_JUCE_PATH} JUCE)
else()
    include(FetchContent)
    # Pinned JUCE 9.0.5 (tag 9.0.5 = d60b7a7). Independent of other SR-AUDIO products (SR-ZONE uses JUCE 8.0.17).
    FetchContent_Declare(JUCE
        URL https://codeload.github.com/juce-framework/JUCE/tar.gz/d60b7a78030661574a615b586d9325ba7a7fa7dd
        URL_HASH SHA256=8237b2976871982eb9107fd67b576d95bf02355d99540a0127c4e7c001ecd9f5)
    FetchContent_MakeAvailable(JUCE)
endif()

# Formats: Windows VST3 / macOS VST3 + AU / Linux VST3 (internal testing only) + Standalone (dev)
set(SR_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND SR_FORMATS AU)
endif()

# The DEV build gets its own plugin ID / name so it can sit next to the release build in a DAW.
if(SR_ACTIVE_DEV)
    set(SR_PLUGIN_CODE SrAd)
    set(SR_PRODUCT_NAME "SR-ACTIVE DEV")
    set(SR_BUNDLE_ID "com.sr-audio.sr-active.dev")
else()
    set(SR_PLUGIN_CODE SrAc)
    set(SR_PRODUCT_NAME "SR-ACTIVE")
    set(SR_BUNDLE_ID "com.sr-audio.sr-active")
endif()

juce_add_plugin(SR_ACTIVE
    COMPANY_NAME "SR-AUDIO"
    COMPANY_WEBSITE "https://sr-audio.example"          # TODO: official URL
    BUNDLE_ID "${SR_BUNDLE_ID}"
    PLUGIN_MANUFACTURER_CODE Srau                        # SR-AUDIO shared manufacturer code (same as SR-ZONE)
    PLUGIN_CODE ${SR_PLUGIN_CODE}                        # unique to SR-ACTIVE
    PRODUCT_NAME "${SR_PRODUCT_NAME}"
    DESCRIPTION "Vintage Bass Preamp"
    FORMATS ${SR_FORMATS}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx EQ
    AU_MAIN_TYPE kAudioUnitType_Effect
    HARDENED_RUNTIME_ENABLED TRUE)

juce_add_binary_data(SR_ACTIVE_Assets SOURCES
    Resources/fonts/michroma_Michroma-Regular.ttf
    Resources/fonts/rajdhani_Rajdhani-SemiBold.ttf
    Resources/fonts/rajdhani_Rajdhani-Bold.ttf)

target_sources(SR_ACTIVE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/Parameters.cpp
    Source/PresetManager.cpp
    Source/ui/SRLookAndFeel.cpp)

target_include_directories(SR_ACTIVE PRIVATE Source)

target_compile_definitions(SR_ACTIVE PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    SR_ACTIVE_VERSION_STRING="${PROJECT_VERSION}"
    SR_ACTIVE_DEV=$<BOOL:${SR_ACTIVE_DEV}>
    SR_ACTIVE_VOICING_INDEX=${SR_VOICING_INDEX}
    SR_ACTIVE_VOICING_NAME="${SR_ACTIVE_VOICING}")

target_link_libraries(SR_ACTIVE
    PRIVATE SR_ACTIVE_Assets juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# Offline DSP measurement harness (no JUCE)
add_executable(dsp_harness tests/dsp_harness.cpp)
target_include_directories(dsp_harness PRIVATE Source)

# Host-state / preset tests (JUCE console app; run in CI)
juce_add_console_app(state_tests PRODUCT_NAME "state_tests")
target_sources(state_tests PRIVATE tests/state_tests.cpp)
target_include_directories(state_tests PRIVATE Source $<TARGET_PROPERTY:SR_ACTIVE,INCLUDE_DIRECTORIES>)
target_compile_definitions(state_tests PRIVATE $<TARGET_PROPERTY:SR_ACTIVE,COMPILE_DEFINITIONS>)
target_link_libraries(state_tests PRIVATE SR_ACTIVE juce::juce_recommended_config_flags)
set_target_properties(state_tests PROPERTIES EXCLUDE_FROM_ALL TRUE)

# Offscreen editor snapshot tool (design review)
juce_add_console_app(ui_snapshot PRODUCT_NAME "ui_snapshot")
target_sources(ui_snapshot PRIVATE tests/ui_snapshot.cpp)
target_include_directories(ui_snapshot PRIVATE $<TARGET_PROPERTY:SR_ACTIVE,INCLUDE_DIRECTORIES>)
target_compile_definitions(ui_snapshot PRIVATE $<TARGET_PROPERTY:SR_ACTIVE,COMPILE_DEFINITIONS>)
target_link_libraries(ui_snapshot PRIVATE SR_ACTIVE juce::juce_recommended_config_flags)
set_target_properties(ui_snapshot PROPERTIES EXCLUDE_FROM_ALL TRUE)

# MSVC: sources are UTF-8 (Japanese-locale Windows would otherwise read them as code page 932, warning C4819)
if(MSVC)
    foreach(t SR_ACTIVE dsp_harness state_tests ui_snapshot)
        target_compile_options(${t} PRIVATE /utf-8)
    endforeach()
endif()


# CTAGDRC as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations. The original has a Projucer file.
cmake_minimum_required(VERSION 3.25)
project(ctagdrc-wclap VERSION 1.0.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="CTAGDRC" JucePlugin_Desc="CTAGDRC" JucePlugin_Manufacturer="Phillip Lamp"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=0 JucePlugin_WantsMidiInput=0
    JucePlugin_ProducesMidiOutput=0 JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=0)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(BUNDLE "${CMAKE_BINARY_DIR}/ctagdrc.wclap")
file(GLOB SOURCES CONFIGURE_DEPENDS "${ROOT}/Source/PluginProcessor.cpp" "${ROOT}/Source/dsp/*.cpp")

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    # The original's power symbol has no known origin: one of our own with the same name stands in for it
    circuit_forge_binary_data(BINARY_DATA BinaryData "${CMAKE_CURRENT_LIST_DIR}/images/power_white.svg" "${ROOT}/Fonts/Roboto-Light.ttf"
        "${ROOT}/Fonts/Roboto-Regular.ttf" "${ROOT}/Fonts/Roboto-Medium.ttf" "${ROOT}/Fonts/Roboto-Bold.ttf")
    file(GLOB EDITOR CONFIGURE_DEPENDS "${ROOT}/Source/PluginEditor.cpp" "${ROOT}/Source/gui/*.cpp")
    add_executable(ctagdrc_editor editor.cpp ${SOURCES} ${EDITOR} ${BINARY_DATA})
    set(TARGET ctagdrc_editor)
    circuit_forge_editor(ctagdrc_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    add_executable(ctagdrc_module module.cpp ${SOURCES} "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_compile_definitions(ctagdrc_module PRIVATE CTAGDRC_HEADLESS=1)
    set(TARGET ctagdrc_module)
    circuit_forge_module(ctagdrc_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET ctagdrc_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/LICENSE" "${BUNDLE}/LICENSE" VERBATIM)
endif()

# "../JuceLibraryCode/JuceHeader.h" in the sources is the one in wclap/shim
target_include_directories(${TARGET} PRIVATE "${ROOT}/Source" "${CMAKE_CURRENT_LIST_DIR}/shim/JuceLibraryCode" "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_compile_options(${TARGET} PRIVATE -w)
target_link_libraries(${TARGET} PRIVATE circuit_forge_juce)

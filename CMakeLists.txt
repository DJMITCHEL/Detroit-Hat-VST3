cmake_minimum_required(VERSION 3.22)

project(DetroitHat
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "Detroit Hat - VST3 Hi-Hat Pattern Player for FL Studio"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# JUCE
if(NOT DEFINED JUCE_DIR)
    if(EXISTS "$ENV{GITHUB_WORKSPACE}/JUCE")
        set(JUCE_DIR "$ENV{GITHUB_WORKSPACE}/JUCE")
    else()
        message(FATAL_ERROR "JUCE_DIR not defined and JUCE not found in GITHUB_WORKSPACE. Download JUCE 9.x from https://juce.com/get-juce and extract it to $ENV{GITHUB_WORKSPACE}/JUCE")
    endif()
endif()

# Find JUCE
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/JUCE")
find_package(JUCE 9 REQUIRED)

# Find JUCE CMake
find_package(JUCE REQUIRED PATHS "${JUCE_DIR}")

# Platform-specific settings
if(WIN32)
    add_compile_options(/MP /bigobj /utf-8)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /Ob2")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi")
    add_definitions(-DWIN32_LEAN_AND_MEAN -DNOMINMAX)
endif()

# Plugin configuration
juce_add_plugin(DetroitHat
    FORMATS VST3
    PRODUCT_NAME "Detroit Hat"
    COMPANY_NAME "DJ MICHEL"
    VERSION ${PROJECT_VERSION}
    BUNDLE_IDENTIFIER "com.djmichel.detroithat"
    PLUGIN_CODE "DHT1"
    PLUGIN_MANUFACTURER_CODE "DMIC"
    IS_SYNTH NO
    IS_MIDI_EFFECT YES
    ENABLE_IAA NO
    ENABLE_VST3 YES
    ENABLE_AU NO
    ENABLE_AAX NO
    ENABLE_STANDALONE NO
    ENABLE_LV2 NO
)

# Source files
target_sources(DetroitHat PRIVATE
    Source/Core/PluginProcessor.cpp
    Source/Core/PluginProcessor.h
    Source/Core/PluginEditor.cpp
    Source/Core/PluginEditor.h
    Source/Core/AudioEngine.h
    Source/Core/AudioEngine.cpp
    Source/Core/PatternManager.h
    Source/Core/PatternManager.cpp
    Source/Core/SampleManager.h
    Source/Core/SampleManager.cpp
    Source/Core/Parameters.h
    Source/Core/Parameters.cpp
    Source/Core/StateManager.h
    Source/Core/StateManager.cpp
    Source/Core/MidiUtils.h
    Source/Core/MidiUtils.cpp
    Source/Effects/Saturation.h
    Source/Effects/Saturation.cpp
    Source/Effects/Compressor.h
    Source/Effects/Compressor.cpp
    Source/Effects/EQ.h
    Source/Effects/EQ.cpp
    Source/Editor/LookAndFeel.h
    Source/Editor/LookAndFeel.cpp
    Source/Editor/TabBar.h
    Source/Editor/TabBar.cpp
    Source/Editor/SamplesTab.h
    Source/Editor/SamplesTab.cpp
    Source/Editor/MidiTab.h
    Source/Editor/MidiTab.cpp
    Source/Editor/PitchTab.h
    Source/Editor/PitchTab.cpp
    Source/Editor/MixerTab.h
    Source/Editor/MixerTab.cpp
    Source/Editor/MasterTab.h
    Source/Editor/MasterTab.cpp
    Source/Editor/Visualizers.h
    Source/Editor/Visualizers.cpp
    Source/Editor/ComponentFactory.h
    Source/Editor/ComponentFactory.cpp
)

# Include directories
target_include_directories(DetroitHat PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Core
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Effects
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Editor
)

# JUCE modules needed
juce_target_link_libraries(DetroitHat PRIVATE
    juce_audio_basics
    juce_audio_devices
    juce_audio_formats
    juce_audio_plugin_client
    juce_audio_processors
    juce_audio_utils
    juce_core
    juce_data_structures
    juce_events
    juce_graphics
    juce_gui_basics
    juce_gui_extra
)

# Windows-specific VST3 settings
if(WIN32)
    target_link_libraries(DetroitHat PRIVATE
        version
        shlwapi
    )
    set_target_properties(DetroitHat PROPERTIES
        WINDOWS_EXECUTABLE FALSE
        LINK_FLAGS "/DLL"
    )
endif()

# Copy resources to build directory (only if directories exist)
add_custom_command(TARGET DetroitHat POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DetroitHat>/MIDI"
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DetroitHat>/Samples"
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DetroitHat>/Resources"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/MIDI"
        "$<TARGET_FILE_DIR:DetroitHat>/MIDI"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/Samples"
        "$<TARGET_FILE_DIR:DetroitHat>/Samples"
    COMMENT "Copying MIDI patterns and Samples to build directory"
)

# Install target for VST3
install(TARGETS DetroitHat
    RUNTIME DESTINATION "VST3"
    BUNDLE DESTINATION "VST3"
    LIBRARY DESTINATION "VST3"
)
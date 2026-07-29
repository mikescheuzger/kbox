cmake_minimum_required(VERSION 3.15)
project(PiSampler VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_subdirectory(JUCE)

juce_add_console_app(PiSampler
    PRODUCT_NAME "PiSampler"
    GENERATE_JUCE_HEADER ON
)

target_sources(PiSampler
    PRIVATE
        src/Main.cpp
)

target_link_libraries(PiSampler
    PRIVATE
        juce::juce_audio_devices
        juce::juce_audio_basics
        juce::juce_audio_formats
        juce::juce_core
	juce::juce_audio_processors
	juce::juce_audio_utils
	juce::juce_data_structures
	juce::juce_events
	juce::juce_graphics
	juce::juce_gui_basics
   PUBLIC
	juce::juce_recommended_config_flags
	juce::juce_recommended_lto_flags
	juce::juce_recommended_warning_flags
)

# 5. Linux ALSA als Audio-Schnittstelle festlegen
target_compile_definitions(PiSampler
    PRIVATE
        JUCE_ALSA=1
        JUCE_DIRECTSOUND=0
)


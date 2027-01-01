# Builds a small program that compiles every template together and checks the session logic,
# the Session row (picking the current one again) and the timed lock. Writes session_row.png for a visual check.
#   cmake -S templates/tests/template-check -B build-tpl -G Ninja -DJUCE_DIR=/path/to/JUCE-9.0.6
#   cmake --build build-tpl && xvfb-run -a build-tpl/TplTest_artefacts/Release/TplTest out
cmake_minimum_required(VERSION 3.22)
project(TplTest VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)
set(JUCE_DIR "" CACHE PATH "JUCE 9.0.6 checkout")
add_subdirectory(${JUCE_DIR} JUCE EXCLUDE_FROM_ALL)
juce_add_gui_app(TplTest PRODUCT_NAME TplTest)
juce_generate_juce_header(TplTest)
juce_add_binary_data(TplAssets SOURCES "presets/1 Calm.json")   # how an app embeds its presets
target_sources(TplTest PRIVATE main.cpp ../../standalone/FullScreen.cpp)
target_include_directories(TplTest PRIVATE ../..)   # templates/
target_compile_definitions(TplTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_MODAL_LOOPS_PERMITTED=1)
target_compile_options(TplTest PRIVATE -Wall -Wextra -Wshadow)
target_link_libraries(TplTest PRIVATE TplAssets juce::juce_gui_extra juce::juce_audio_processors juce::juce_audio_formats juce::juce_recommended_config_flags)

# MODULAR BBD pour la Maschine+ (Linux x86-64, systeme 2.4.0 et plus). Projet a part : BBD Lab pour Windows ne
# change pas.
#   cmake -S Maschine -B build-maschine -DCMAKE_BUILD_TYPE=Release
cmake_minimum_required(VERSION 3.22)
file(READ ${CMAKE_CURRENT_SOURCE_DIR}/../CMakeLists.txt main)
string(REGEX MATCH "project\\(BBDLab VERSION ([0-9.]+)" found "${main}")
project(ModularBbd VERSION ${CMAKE_MATCH_1} LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Processeur de la Maschine+ (Atom E3940) : pas d'AVX.
add_compile_options(-march=x86-64-v2 -mtune=goldmont)

set(JUCE_COMMIT 51a8a6d7aeae7326956d747737ccf1575e61e209)
if(DEFINED ANKS_JUCE_PATH)
  add_subdirectory(${ANKS_JUCE_PATH} juce)
else()
  include(FetchContent)
  FetchContent_Declare(juce URL https://github.com/juce-framework/JUCE/archive/${JUCE_COMMIT}.tar.gz)
  FetchContent_MakeAvailable(juce)
endif()

juce_add_plugin(ModularBbd COMPANY_NAME "ANKS Labs" BUNDLE_ID com.ANKSLabs.ModularBbd IS_SYNTH FALSE
  NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
  PLUGIN_MANUFACTURER_CODE Anks PLUGIN_CODE Abbd FORMATS VST3
  PLUGIN_NAME "MODULAR BBD" PRODUCT_NAME "MODULAR-BBD" COPY_PLUGIN_AFTER_BUILD FALSE)
function(bbd_setup target)
  target_sources(${target} PRIVATE KnobBoard.cpp BbdMaschine.cpp)
  target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../src)
  target_compile_definitions(${target} PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_MODAL_LOOPS_PERMITTED=1
    JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_ALSA=0 JUCE_JACK=0)
  target_link_libraries(${target} PRIVATE juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags)
endfunction()
bbd_setup(ModularBbd)
# Bibliotheque C++ incluse : la Maschine+ a la sienne, plus ancienne.
target_link_options(ModularBbd_VST3 PRIVATE -static-libstdc++ -static-libgcc)

enable_testing()
juce_add_console_app(test_bbd PRODUCT_NAME "test_bbd")
target_sources(test_bbd PRIVATE test_bbd.cpp)
bbd_setup(test_bbd)
target_compile_definitions(test_bbd PRIVATE BBD_TEST=1)
add_test(NAME bbd COMMAND test_bbd)

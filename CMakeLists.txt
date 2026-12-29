cmake_minimum_required(VERSION 3.24)

if(APPLE OR CMAKE_HOST_APPLE)
    if(NOT DEFINED CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "macOS target architecture")
    endif()
endif()

project(ToneCoil VERSION 0.9.5 LANGUAGES C CXX)

# On Russian Windows the MSVC probe can read the UTF-8 /showIncludes
# prefix as OEM 866. Ninja would then miss all header dependencies.
if(MSVC AND CMAKE_GENERATOR MATCHES "Ninja" AND CMAKE_CL_SHOWINCLUDES_PREFIX MATCHES "^╨Я╤А╨╕╨╝")
    set(CMAKE_CL_SHOWINCLUDES_PREFIX "Примечание: включение файла: ")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC AND NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES STREQUAL "arm64")
    message(FATAL_ERROR "ToneCoil targets Apple Silicon (arm64) on macOS")
endif()

include(FetchContent)
FetchContent_Declare(JUCE
    URL https://codeload.github.com/juce-framework/JUCE/tar.gz/ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a
    URL_HASH SHA256=3c9aff1431b167a504db8d1723a535eb6a8179058505eaa619f6043a715a3235
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(JUCE)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    include(src/infrastructure/desktop/editor/LinuxWebKit.cmake)
endif()

add_library(ToneCoilCore STATIC src/core/audio/TunerPitch.cpp)
add_library(ToneCoilSession STATIC
    src/usecases/session/Patch.cpp
    src/usecases/session/PatchEdit.cpp
    src/usecases/session/SignalFlow.cpp)
set_target_properties(ToneCoilCore ToneCoilSession PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(ToneCoilSession PRIVATE src "${JUCE_MODULES_DIR}")
target_compile_definitions(ToneCoilSession PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 JUCE_USE_CURL=0)
if(MSVC)
    target_compile_options(ToneCoilSession PRIVATE /utf-8)
endif()

add_library(ToneCoilEngine STATIC
    src/infrastructure/audio/AudioEngine.cpp
    src/infrastructure/audio/ModuleInstance.cpp
    src/infrastructure/audio/PortableProgram.cpp)
include(src/infrastructure/audio/PortableRuntime.cmake)
set_target_properties(ToneCoilEngine PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(ToneCoilEngine PUBLIC include src)

add_library(ToneCoilSignature STATIC
    src/infrastructure/packages/vendor/monocypher/monocypher.c
    src/infrastructure/packages/vendor/monocypher/monocypher-ed25519.c)
set_target_properties(ToneCoilSignature PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(ToneCoilSignature PUBLIC src/infrastructure/packages/vendor/monocypher)

set(tonecoil_formats Standalone VST3)
if(APPLE)
    list(APPEND tonecoil_formats AU)
endif()

# JUCE needs the WebView2 SDK at configure time.
if(WIN32 AND NOT JUCE_WEBVIEW2_PACKAGE_LOCATION)
    FetchContent_Declare(tonecoil_webview2
        URL https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.4191.47/microsoft.web.webview2.1.0.4191.47.nupkg
        DOWNLOAD_NAME Microsoft.Web.WebView2.zip
        URL_HASH SHA256=f492bbf547d0da329553b6727435b677579b1e9f91cc9e4a1ad029366d5f23d0
        SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/webview2-sdk/Microsoft.Web.WebView2"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(tonecoil_webview2)
    set(JUCE_WEBVIEW2_PACKAGE_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/webview2-sdk")
endif()
option(TONECOIL_STUDIO_PREVIEW "Use isolated Studio standalone settings and startup preset" OFF)
option(TONECOIL_2027_PREVIEW "Build the 2027 collections with their own app profile and plug-in ID" OFF)
if(TONECOIL_2027_PREVIEW)
    set(TONECOIL_STUDIO_PREVIEW ON)
    set(tonecoil_name "ToneCoil 2027")
    set(tonecoil_bundle com.tonecoil.audio.preview2027)
    set(tonecoil_code Tc27)
else()
    set(tonecoil_name "ToneCoil")
    set(tonecoil_bundle com.tonecoil.audio)
    set(tonecoil_code TcFx)
endif()
include(frontend/Web.cmake)

juce_add_plugin(ToneCoil
    NEEDS_WEBVIEW2 TRUE
    NEEDS_WEB_BROWSER TRUE
    COMPANY_NAME ToneCoil
    COMPANY_WEBSITE "https://danrey-bilo.github.io/ToneCoil/"
    BUNDLE_ID ${tonecoil_bundle}
    PLUGIN_MANUFACTURER_CODE TnCl
    PLUGIN_CODE ${tonecoil_code}
    PRODUCT_NAME "${tonecoil_name}"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Config/ToneCoilIcon.png"
    FORMATS ${tonecoil_formats}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "ToneCoil uses the audio input you select for live processing."
    COPY_PLUGIN_AFTER_BUILD FALSE)

if(WIN32)
    include(src/infrastructure/desktop/editor/WebViewLifetime.cmake)
endif()

target_sources(ToneCoil PRIVATE
    src/adapters/modules/ModuleLabels.cpp
    src/adapters/web/Command.cpp
    src/adapters/web/WebAudioDevice.cpp
    src/adapters/web/SlotParameters.cpp
    src/adapters/web/SignalMap.cpp
    src/infrastructure/desktop/editor/WebEditor.cpp
    src/infrastructure/desktop/editor/WebModel.cpp
    src/infrastructure/desktop/editor/WebCommands.cpp
    src/infrastructure/desktop/InterfaceLanguage.cpp
    src/infrastructure/desktop/PluginProcessor.cpp
    src/infrastructure/desktop/PanelState.cpp
    src/infrastructure/desktop/audio/GraphWorker.cpp
    src/infrastructure/desktop/audio/LibraryWorker.cpp
    src/infrastructure/desktop/audio/Automation.cpp
    src/infrastructure/desktop/audio/Processing.cpp
    src/infrastructure/desktop/audio/PatchRenderer.cpp
    src/infrastructure/desktop/session/PatchEditing.cpp
    src/infrastructure/desktop/audio/ProcessorMeters.cpp
    src/infrastructure/desktop/session/ChainEditing.cpp
    src/infrastructure/desktop/session/ChainEditingValues.cpp
    src/infrastructure/desktop/session/EditorHistory.cpp
    src/infrastructure/desktop/presets/PresetCatalog.cpp
    src/infrastructure/desktop/presets/ProcessorPresets.cpp
    src/infrastructure/desktop/presets/PresetXml.cpp
    src/infrastructure/desktop/presets/PresetState.cpp
    src/adapters/localization/Translation.cpp
    src/infrastructure/packages/PackageLibrary.cpp
    src/infrastructure/packages/ReleaseArchive.cpp)

include(src/infrastructure/packages/Factory.cmake)

# Command validation and dispatch must cover every command.
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(tonecoil_web_switch_errors /we4061 /we4062)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    set(tonecoil_web_switch_errors -Werror=switch -Werror=switch-enum)
endif()
set_source_files_properties(src/adapters/web/Command.cpp src/infrastructure/desktop/editor/WebCommands.cpp
    PROPERTIES COMPILE_OPTIONS "${tonecoil_web_switch_errors}")
target_compile_definitions(ToneCoil PUBLIC
    JUCE_WEB_BROWSER=1
    $<$<PLATFORM_ID:Windows>:JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1>
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(ToneCoil PRIVATE
    ToneCoilCore ToneCoilSession ToneCoilEngine ToneCoilSignature ToneCoilWeb ToneCoilTranslations
    juce::juce_gui_extra juce::juce_audio_utils juce::juce_cryptography
    PUBLIC juce::juce_recommended_config_flags)

target_sources(ToneCoil_Standalone PRIVATE src/infrastructure/desktop/StandaloneApp.cpp)
target_include_directories(ToneCoil_Standalone PRIVATE src include)
target_compile_definitions(ToneCoil_Standalone PRIVATE JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1)

if(TONECOIL_STUDIO_PREVIEW)
    target_compile_definitions(ToneCoil PUBLIC TONECOIL_STUDIO_PREVIEW=1)
    if(TONECOIL_2027_PREVIEW)
        target_compile_definitions(ToneCoil PUBLIC TONECOIL_2027_PREVIEW=1)
    elseif(TONECOIL_STUDIO_MIC_LIBRARY)
        set_target_properties(ToneCoil_Standalone PROPERTIES OUTPUT_NAME "ToneCoil-Studio-Optimized")
    else()
        set_target_properties(ToneCoil_Standalone PROPERTIES OUTPUT_NAME "ToneCoil-Studio-Test")
    endif()
endif()

if(WIN32)
    target_link_libraries(ToneCoil PRIVATE runtimeobject)
    # Build the driver into juce_audio_devices, which is compiled in the shared target.
    target_compile_definitions(ToneCoil PUBLIC JUCE_ASIO=1)
    set(TONECOIL_ASIO_SDK_DIR "" CACHE PATH "ASIO SDK override (defaults to the headers included with JUCE)")
    if(TONECOIL_ASIO_SDK_DIR)
        if(NOT EXISTS "${TONECOIL_ASIO_SDK_DIR}/common/iasiodrv.h")
            message(FATAL_ERROR "TONECOIL_ASIO_SDK_DIR must contain common/iasiodrv.h")
        endif()
        target_include_directories(ToneCoil PRIVATE "${TONECOIL_ASIO_SDK_DIR}/common")
        target_compile_definitions(ToneCoil PRIVATE JUCE_ASIO_USE_EXTERNAL_SDK=1)
    elseif(NOT EXISTS "${JUCE_MODULES_DIR}/juce_audio_devices/native/asio/iasiodrv.h")
        message(FATAL_ERROR "Windows builds require ASIO. Use the pinned JUCE checkout or set TONECOIL_ASIO_SDK_DIR.")
    endif()
    juce_add_binary_data(ToneCoilAsioArtwork HEADER_NAME ToneCoilAsioArtwork.h
        NAMESPACE ToneCoilAsioArtwork SOURCES Config/AsioCompatible.png)
    target_link_libraries(ToneCoil PRIVATE ToneCoilAsioArtwork)
endif()

if(MSVC)
    target_compile_options(ToneCoil PRIVATE /utf-8 /bigobj)
    target_compile_options(ToneCoil_Standalone PRIVATE /utf-8 /bigobj)
endif()

include(src/infrastructure/LocalAudio/LocalAudio.cmake)

option(TONECOIL_BUILD_TESTS "Build the offline tests" OFF)
if(TONECOIL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

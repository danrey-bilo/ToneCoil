add_executable(ToneCoilPortableTest portable_domain.cpp)
target_include_directories(ToneCoilPortableTest PRIVATE "${wasmtime_SOURCE_DIR}/include")
target_link_libraries(ToneCoilPortableTest PRIVATE ToneCoilEngine)
add_test(NAME tonecoil.portable_domain COMMAND ToneCoilPortableTest)

add_executable(ToneCoilRoutingTest routing_without_host.cpp)
target_include_directories(ToneCoilRoutingTest PRIVATE ../src)
target_compile_definitions(ToneCoilRoutingTest PRIVATE JUCE_USE_CURL=0)
target_link_libraries(ToneCoilRoutingTest PRIVATE ToneCoilCore ToneCoilSession juce::juce_core)
add_test(NAME tonecoil.routing_without_host COMMAND ToneCoilRoutingTest)

add_executable(ToneCoilHostTest
    offline_host.cpp
    module_defaults.cpp
    audio_reliability.cpp
    channel_workspace.cpp
    live_metering.cpp
    local_audio.cpp
    $<TARGET_OBJECTS:ToneCoilResources>)
target_include_directories(ToneCoilHostTest PRIVATE ../src "${JUCE_MODULES_DIR}")
target_link_libraries(ToneCoilHostTest PRIVATE ToneCoil ToneCoilEngine ToneCoilNam)
target_compile_definitions(ToneCoilHostTest PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
if(MSVC)
    target_compile_options(ToneCoilHostTest PRIVATE /utf-8 /bigobj)
endif()

add_test(NAME catalog COMMAND "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/check_catalog.py")
add_test(NAME factory COMMAND ToneCoilHostTest factory)
add_test(NAME module_defaults COMMAND ToneCoilHostTest module_defaults)
set_tests_properties(factory module_defaults PROPERTIES TIMEOUT 300)
add_test(NAME project_links COMMAND ToneCoilHostTest project_links)
if(WIN32)
    add_test(NAME windows_asio COMMAND ToneCoilHostTest asio)
endif()
add_test(NAME channel_workspace COMMAND ToneCoilHostTest routing)
add_test(NAME live_metering COMMAND ToneCoilHostTest meters)
add_test(NAME audio_reliability COMMAND ToneCoilHostTest audio)
add_test(NAME local_audio COMMAND ToneCoilHostTest local "${tonecoil_nam_SOURCE_DIR}/example_models/wavenet.nam")
foreach(model A2 slimmable_container)
    add_test(NAME "nam_${model}" COMMAND ToneCoilHostTest nam "${tonecoil_nam_SOURCE_DIR}/example_models/${model}.nam")
endforeach()
add_test(NAME factory_catalog_guards COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/factory_catalog.py")

if(NOT TONECOIL_WEB_DIST)
    find_program(TONECOIL_NODE node REQUIRED)
    file(GLOB web_tests CONFIGURE_DEPENDS "${web_source}/tests/*.test.mjs")
    foreach(path IN LISTS web_tests)
        get_filename_component(name "${path}" NAME)
        configure_file("${path}" "${web_build}/tests/${name}" COPYONLY)
        list(APPEND editor_tests "tests/${name}")
    endforeach()
    add_test(NAME editor COMMAND "${TONECOIL_NODE}" --test ${editor_tests}
        WORKING_DIRECTORY "${web_build}")
endif()

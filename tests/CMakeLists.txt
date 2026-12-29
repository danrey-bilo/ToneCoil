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
    tweed_audio.cpp
    tweed_controls.cpp
    metal_pedals.cpp
    module_defaults.cpp
    module_performance.cpp
    audio_reliability.cpp
    channel_workspace.cpp
    live_metering.cpp
    interface_languages.cpp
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
add_test(NAME interface_languages COMMAND ToneCoilHostTest interface_languages)
add_test(NAME tweed_audio COMMAND ToneCoilHostTest tweed_audio)
add_test(NAME tweed_controls COMMAND ToneCoilHostTest tweed_controls)
add_test(NAME metal_pedals COMMAND ToneCoilHostTest metal_pedals)
set_tests_properties(tweed_audio PROPERTIES TIMEOUT 360)
add_test(NAME studio_audio COMMAND ToneCoilHostTest studio_audio)
set_tests_properties(studio_audio PROPERTIES TIMEOUT 700)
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
add_test(NAME documentation COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/documentation.py")
add_test(NAME hardware_assets COMMAND "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/verify_hardware.py"
    --root "${PROJECT_SOURCE_DIR}" --layers)
add_test(NAME factory_catalog_guards COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/factory_catalog.py")

set(catalog_test "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/studio_catalog.py")
if(TONECOIL_STUDIO_MIC_LIBRARY)
    add_test(NAME studio_catalog COMMAND ${catalog_test} "${TONECOIL_STUDIO_MIC_LIBRARY}")
else()
    add_test(NAME studio_catalog COMMAND ${catalog_test})
endif()

if(NOT TONECOIL_WEB_DIST)
    find_program(TONECOIL_NODE node REQUIRED)
    # Keep the relative paths used by the artwork tests in the staged editor.
    configure_file("${web_source}/atelier/adjust.ts" "${web_build}/atelier/adjust.ts" COPYONLY)
    set(hardware_root "${PROJECT_SOURCE_DIR}/hardware")
    file(GLOB hardware_fixtures CONFIGURE_DEPENDS RELATIVE "${hardware_root}" "${hardware_root}/fixtures/*.json")
    foreach(asset IN ITEMS controls.json renderer/finishes.json
            art/parts/phillips.webp art/parts/pv-screw.webp art/parts/v3-socket.webp ${hardware_fixtures})
        configure_file("${hardware_root}/${asset}" "${web_build}/../hardware/${asset}" COPYONLY)
    endforeach()
    # Keep the editor independent of the collections at runtime. The tests
    # compare the panel catalog and reset values to the original packages.
    foreach(table index defaults)
        set(item "collections/tweed-custom/modules/${table}.json")
        configure_file("${PROJECT_SOURCE_DIR}/${item}" "${web_build}/../${item}" COPYONLY)
    endforeach()
    # Use the same factory presets in the checkout and in the staged editor.
    foreach(preset "Mirror Clean" "Razor Chug" "Aurora Shimmer")
        set(item "collections/iron-horizon/presets/${preset}.tonecoilpreset")
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../${item}" "${web_build}/../${item}" COPYONLY)
    endforeach()
    set(item "collections/velvet-room/presets/Stereo Jazz Clean 1.tonecoilpreset")
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../${item}" "${web_build}/../${item}" COPYONLY)
    set(item "collections/metal-pedals/presets/Pedal Check.tonecoilpreset")
    configure_file("${PROJECT_SOURCE_DIR}/${item}" "${web_build}/../${item}" COPYONLY)
    set(item "collections/california-drive/presets/Mark 2 Crunch.tonecoilpreset")
    configure_file("${PROJECT_SOURCE_DIR}/${item}" "${web_build}/../${item}" COPYONLY)
    file(GLOB web_tests CONFIGURE_DEPENDS "${web_source}/tests/*.test.mjs")
    foreach(path IN LISTS web_tests)
        get_filename_component(name "${path}" NAME)
        configure_file("${path}" "${web_build}/tests/${name}" COPYONLY)
        list(APPEND editor_tests "tests/${name}")
    endforeach()
    add_test(NAME editor COMMAND "${TONECOIL_NODE}" --test ${editor_tests}
        WORKING_DIRECTORY "${web_build}")
endif()

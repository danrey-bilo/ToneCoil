find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter)
file(GLOB_RECURSE factory_inputs CONFIGURE_DEPENDS
    "hardware/art/*"
    "collections/*/art/*"
    "collections/*/modules/*.tcm" "collections/*/modules/*.pub"
    "collections/*/modules/defaults.json"
    "collections/*/presets/*.tonecoilpreset" "collections/*/modules/index.json" "collections/*/presets/index.json")

set(TONECOIL_STUDIO_MIC_LIBRARY "" CACHE PATH "Local Studio factory catalog with independent mic levels")
if(TONECOIL_STUDIO_MIC_LIBRARY)
    # CTest runs in the binary tree, while embedding runs in the source tree.
    cmake_path(ABSOLUTE_PATH TONECOIL_STUDIO_MIC_LIBRARY NORMALIZE)
    if(NOT TONECOIL_STUDIO_PREVIEW)
        message(FATAL_ERROR "The test microphone catalog requires the isolated Studio profile")
    endif()
    file(GLOB_RECURSE studio_inputs CONFIGURE_DEPENDS
        "${TONECOIL_STUDIO_MIC_LIBRARY}/*.tcm" "${TONECOIL_STUDIO_MIC_LIBRARY}/*.pub"
        "${TONECOIL_STUDIO_MIC_LIBRARY}/*.json" "${TONECOIL_STUDIO_MIC_LIBRARY}/*.tonecoilpreset")
    list(APPEND factory_inputs ${studio_inputs})
    set(studio_options --studio-library "${TONECOIL_STUDIO_MIC_LIBRARY}")
    set_property(SOURCE src/infrastructure/desktop/StandaloneApp.cpp
        src/infrastructure/desktop/editor/WebEditor.cpp src/infrastructure/packages/PackageLibrary.cpp
        APPEND PROPERTY COMPILE_DEFINITIONS TONECOIL_STUDIO_MIC_LEVELS=1)
endif()

set(factory_dir "${CMAKE_CURRENT_BINARY_DIR}/factory")
set(factory_blob "${factory_dir}/factory.bin")
set(factory_table "${factory_dir}/FactoryData.inc")
set(factory_defaults "${factory_dir}/FactoryDefaults.inc")
add_custom_command(OUTPUT "${factory_table}" "${factory_blob}" "${factory_defaults}"
    COMMAND "${Python3_EXECUTABLE}" -B tools/embed_factory.py "${factory_dir}" ${studio_options}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS tools/embed_factory.py tools/check_catalog.py tools/factory_defaults.py tools/factory_png.py
            collections/compatibility.json ${factory_inputs}
    COMMENT "Checking and embedding factory modules and presets"
    VERBATIM)
add_custom_target(ToneCoilFactory DEPENDS "${factory_table}" "${factory_blob}" "${factory_defaults}")
add_dependencies(ToneCoil ToneCoilFactory)
target_include_directories(ToneCoil PRIVATE "${factory_dir}")
# Keep offsets and the compiled resource together on localized MSVC/Ninja builds.
set_property(SOURCE src/infrastructure/packages/PackageLibrary.cpp APPEND PROPERTY
    OBJECT_DEPENDS "${factory_table};${factory_defaults}")

# Keep the library in the executable or plug-in instead of copying it at installation.
if(WIN32)
    set(factory_source "${factory_dir}/Factory.rc")
    file(CONFIGURE OUTPUT "${factory_source}" CONTENT "TONECOIL_FACTORY RCDATA \"@factory_blob@\"\n" @ONLY)
else()
    enable_language(ASM)
    set(factory_source "${factory_dir}/Factory.S")
    file(CONFIGURE OUTPUT "${factory_source}" CONTENT [=[
#ifdef __APPLE__
.section __TEXT,__const
.globl _tonecoilFactory
_tonecoilFactory:
#else
.section .rodata
.global tonecoilFactory
.hidden tonecoilFactory
tonecoilFactory:
#endif
.incbin "@factory_blob@"
#ifndef __APPLE__
.section .note.GNU-stack,"",@progbits
#endif
]=] @ONLY)
endif()

set_source_files_properties("${factory_source}" PROPERTIES OBJECT_DEPENDS "${factory_blob}")
add_library(ToneCoilResources OBJECT "${factory_source}")
set_target_properties(ToneCoilResources PROPERTIES LINKER_LANGUAGE CXX)
add_dependencies(ToneCoilResources ToneCoilFactory)
foreach(format IN LISTS tonecoil_formats)
    target_sources(ToneCoil_${format} PRIVATE $<TARGET_OBJECTS:ToneCoilResources>)
endforeach()

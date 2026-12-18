find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter)
file(GLOB_RECURSE factory_inputs CONFIGURE_DEPENDS
    "collections/*/modules/*.tcm" "collections/*/modules/publisher.pub"
    "collections/*/modules/defaults.json"
    "collections/*/presets/*.tonecoilpreset" "collections/*/modules/index.json" "collections/*/presets/index.json")

set(factory_dir "${CMAKE_CURRENT_BINARY_DIR}/factory")
set(factory_blob "${factory_dir}/factory.bin")
set(factory_table "${factory_dir}/FactoryData.inc")
set(factory_defaults "${factory_dir}/FactoryDefaults.inc")
add_custom_command(OUTPUT "${factory_table}" "${factory_blob}" "${factory_defaults}"
    COMMAND "${Python3_EXECUTABLE}" -B tools/embed_factory.py "${factory_dir}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS tools/embed_factory.py tools/check_catalog.py tools/factory_defaults.py ${factory_inputs}
    COMMENT "Checking and embedding factory modules and presets"
    VERBATIM)
add_custom_target(ToneCoilFactory DEPENDS "${factory_table}" "${factory_blob}" "${factory_defaults}")
add_dependencies(ToneCoil ToneCoilFactory)
target_include_directories(ToneCoil PRIVATE "${factory_dir}")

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

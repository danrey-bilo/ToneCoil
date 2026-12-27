cmake_minimum_required(VERSION 3.24)
project(VelvetRoom LANGUAGES C CXX ASM)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "WASI")
    message(FATAL_ERROR "Configure Velvet Room with the WASI SDK reactor toolchain")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(combo_id "0e5b27bd-927f-42ba-976a-7ac7a368c20b")

set(staged "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(embedded "${staged}/spring.s" "${staged}/cabinet.s" "${staged}/speaker-load.s")
add_custom_command(OUTPUT ${embedded}
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/embed.py" "${staged}"
    DEPENDS tools/embed.py assets/coefficients/manifest.json assets/coefficients/spring.bin
            assets/coefficients/cabinet.bin assets/coefficients/speaker-load.bin
    VERBATIM)
add_custom_target(check_fft_data
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/fft_integrity.py"
    VERBATIM)

set(zlib "${PROJECT_SOURCE_DIR}/third_party/zlib")
add_library(velvet_inflate STATIC
    "${zlib}/adler32.c" "${zlib}/crc32.c" "${zlib}/inffast.c" "${zlib}/inflate.c"
    "${zlib}/inftrees.c" "${zlib}/uncompr.c" "${zlib}/zutil.c")
target_include_directories(velvet_inflate PUBLIC "${zlib}")
target_compile_definitions(velvet_inflate PUBLIC Z_PREFIX)

add_library(velvet_wasi INTERFACE)
target_include_directories(velvet_wasi INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
target_include_directories(velvet_wasi INTERFACE src src/amp src/dsp)
target_compile_options(velvet_wasi INTERFACE
    "$<$<COMPILE_LANGUAGE:CXX>:-fwasm-exceptions;-mllvm;-wasm-use-legacy-eh=false;-ffp-contract=off;-fno-fast-math;-msimd128>")
target_link_options(velvet_wasi INTERFACE -mexec-model=reactor -fwasm-exceptions
    -Wl,--export-memory,--strip-all,--max-memory=268435456,-z,stack-size=1048576)

add_library(velvet_dsp STATIC
    src/amp/Amplifier.cpp src/amp/AmplifierLoad.cpp src/cabinet/Bank.cpp src/cabinet/Cabinet.cpp
    ${embedded} src/dsp/CabinetExact.cpp src/dsp/MklFftExact.cpp)
add_dependencies(velvet_dsp check_fft_data)
target_link_libraries(velvet_dsp PUBLIC velvet_wasi PRIVATE velvet_inflate unwind)

add_executable(jazz-combo src/Combo.cpp)
target_compile_definitions(jazz-combo PRIVATE VELVET_ID="${combo_id}")
target_link_libraries(jazz-combo PRIVATE velvet_dsp)
set_target_properties(jazz-combo PROPERTIES SUFFIX ".wasm")

cmake_minimum_required(VERSION 3.24)
project(CrimsonFlightCabinets LANGUAGES C CXX ASM)
if(NOT CMAKE_SYSTEM_NAME STREQUAL "WASI")
  message(FATAL_ERROR "Use the WASI SDK preview 1 CMake toolchain")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(portable INTERFACE)
target_include_directories(portable INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../../../include")
target_include_directories(portable INTERFACE . amp dsp)
target_compile_options(portable INTERFACE
  "$<$<COMPILE_LANGUAGE:ASM>:-Qunused-arguments>"
  "$<$<COMPILE_LANGUAGE:CXX>:-fwasm-exceptions;-mllvm;-wasm-use-legacy-eh=false;-ffp-contract=off;-fno-fast-math;-msimd128>")
target_link_options(portable INTERFACE -mexec-model=reactor -fwasm-exceptions
  -Wl,--export-memory,--strip-all,--max-memory=268435456,-z,stack-size=1048576)

set(zlib zlib)
add_library(inflate STATIC ${zlib}/adler32.c ${zlib}/crc32.c ${zlib}/inffast.c
  ${zlib}/inflate.c ${zlib}/inftrees.c ${zlib}/uncompr.c ${zlib}/zutil.c)
target_compile_definitions(inflate PUBLIC Z_PREFIX)
target_include_directories(inflate PUBLIC ${zlib})

add_library(fft STATIC dsp/MklFftExact.cpp)
target_link_libraries(fft PRIVATE portable)
add_library(cabinet STATIC amp/AmplifierLoad.cpp dsp/CabinetExact.cpp)
target_link_libraries(cabinet PRIVATE portable fft inflate)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(bank_dir "${CMAKE_CURRENT_SOURCE_DIR}/../banks/cabs")
function(embed asm data symbol)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${data}")
  file(SIZE "${data}" size)
  file(APPEND "${asm}"
    ".section .rodata.${symbol},\"\",@\n.globl ${symbol}\n.p2align 4\n${symbol}:\n"
    ".incbin \"${data}\"\n.size ${symbol}, ${size}\n"
    ".globl ${symbol}_size\n.p2align 2\n${symbol}_size:\n.int32 ${size}\n.size ${symbol}_size, 4\n")
endfunction()

function(cabinet_module slug id)
  set(asm "${CMAKE_CURRENT_BINARY_DIR}/${slug}.s")
  file(WRITE "${asm}" "")
  embed("${asm}" "${bank_dir}/${slug}.cab" sunset_asset)
  embed("${asm}" "${bank_dir}/${slug}.loads" sunset_load)
  add_executable(${slug} Module.cpp Combo.cpp cabinet/Bank.cpp cabinet/Cabinet.cpp "${asm}")
  set_target_properties(${slug} PROPERTIES SUFFIX ".wasm")
  target_compile_definitions(${slug} PRIVATE SUNSET_BANK_ID="${id}" SUNSET_PROFILE=0)
  target_link_libraries(${slug} PRIVATE portable unwind cabinet inflate)
endfunction()

cabinet_module(satch-60 d3c3b223-59f0-5f4c-84e6-bf6f00b0e2a3)
cabinet_module(satch-green 731c81dc-7cb5-5ce6-b218-34595969adc7)
cabinet_module(v3m-212 fcc87812-7411-5df6-a20f-6dca83ca767e)
target_compile_definitions(v3m-212 PRIVATE CRIMSON_HORIZONTAL)

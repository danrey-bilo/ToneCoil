cmake_minimum_required(VERSION 3.24)
project(IronHorizonCabinets LANGUAGES C CXX ASM)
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
add_library(cabinet STATIC amp/AmplifierLoad.cpp dsp/CabinetExact.cpp cabinet/Cabinet.cpp)
target_link_libraries(cabinet PRIVATE portable fft inflate)

set(bank_dir "${CMAKE_CURRENT_SOURCE_DIR}/banks")
function(embed asm data symbol)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${data}")
  file(SIZE "${data}" size)
  file(APPEND "${asm}"
    ".section .rodata.${symbol},\"\",@\n.globl ${symbol}\n.p2align 4\n${symbol}:\n"
    ".incbin \"${data}\"\n.size ${symbol}, ${size}\n"
    ".globl ${symbol}_size\n.p2align 2\n${symbol}_size:\n.int32 ${size}\n.size ${symbol}_size, 4\n")
endfunction()

function(cabinet_module slug id profile)
  set(asm "${CMAKE_CURRENT_BINARY_DIR}/${slug}.s")
  file(WRITE "${asm}" "")
  embed("${asm}" "${bank_dir}/${slug}.cab" sunset_asset)
  embed("${asm}" "${bank_dir}/${slug}.loads" sunset_load)
  add_executable(${slug} Module.cpp Combo.cpp cabinet/Bank.cpp "${asm}")
  set_target_properties(${slug} PROPERTIES SUFFIX ".wasm")
  target_compile_definitions(${slug} PRIVATE SUNSET_BANK_ID="${id}" SUNSET_PROFILE=${profile})
  target_link_libraries(${slug} PRIVATE portable unwind cabinet inflate)
endfunction()

cabinet_module(hiwatt-cab b323d6f4-b013-5075-a95f-c2e501348ced 3)
cabinet_module(mesa-cab b679a441-726c-5dcb-b839-a02b2ccf9b21 5)

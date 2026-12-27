cmake_minimum_required(VERSION 3.24)
project(TweedCustom LANGUAGES C CXX ASM)
if(NOT CMAKE_SYSTEM_NAME STREQUAL "WASI")
  message(FATAL_ERROR "Use the WASI SDK preview 1 CMake toolchain")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Use the same portable ABI, model helpers and measured cabinet pipeline as Crimson Flight.
set(shared "${CMAKE_CURRENT_SOURCE_DIR}/../../crimson-flight/dsp")
set(cabs "${shared}/cabs")
add_library(portable INTERFACE)
target_include_directories(portable INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}/../../../include"
  "${shared}/amps" "${shared}/shared" "${cabs}" "${cabs}/amp" "${cabs}/dsp")
target_compile_options(portable INTERFACE
  "$<$<COMPILE_LANGUAGE:ASM>:-Qunused-arguments>"
  "$<$<COMPILE_LANGUAGE:CXX>:-fwasm-exceptions;-mllvm;-wasm-use-legacy-eh=false;-ffp-contract=off;-fno-fast-math;-msimd128>")
target_link_options(portable INTERFACE -mexec-model=reactor -fwasm-exceptions
  -Wl,--export-memory,--strip-all,--max-memory=268435456,--stack-first,--export=__stack_low,--export=__stack_high,-z,stack-size=262144)

set(zlib "${cabs}/zlib")
add_library(inflate STATIC ${zlib}/adler32.c ${zlib}/crc32.c ${zlib}/inffast.c
  ${zlib}/inflate.c ${zlib}/inftrees.c ${zlib}/uncompr.c ${zlib}/zutil.c)
target_compile_definitions(inflate PUBLIC Z_PREFIX)
target_include_directories(inflate PUBLIC "${zlib}")
add_library(fft STATIC ${cabs}/dsp/MklFftExact.cpp)
target_link_libraries(fft PRIVATE portable)
add_library(cabinet STATIC ${cabs}/amp/AmplifierLoad.cpp ${cabs}/dsp/CabinetExact.cpp)
target_link_libraries(cabinet PRIVATE portable fft inflate)

function(embed asm data symbol)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${data}")
  file(SIZE "${data}" size)
  file(APPEND "${asm}"
    ".section .rodata.${symbol},\"\",@\n.globl ${symbol}\n.p2align 4\n${symbol}:\n"
    ".incbin \"${data}\"\n.size ${symbol}, ${size}\n"
    ".globl ${symbol}_size\n.p2align 2\n${symbol}_size:\n.int32 ${size}\n.size ${symbol}_size, 4\n")
endfunction()

function(effect target slug)
  set_target_properties(${target} PROPERTIES SUFFIX ".wasm" OUTPUT_NAME "${slug}")
  target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-Wno-parentheses-equality;-fno-strict-aliasing>")
  target_link_libraries(${target} PRIVATE portable unwind)
endfunction()

function(combo slug id)
  set(target cab-${slug})
  set(asm "${CMAKE_CURRENT_BINARY_DIR}/${target}.s")
  file(WRITE "${asm}" "")
  embed("${asm}" "${CMAKE_CURRENT_SOURCE_DIR}/banks/${target}.cab" sunset_asset)
  embed("${asm}" "${CMAKE_CURRENT_SOURCE_DIR}/banks/${target}.loads" sunset_load)
  add_executable(${target} Amp.cpp ${cabs}/Combo.cpp ${cabs}/cabinet/Bank.cpp ${cabs}/cabinet/Cabinet.cpp "${asm}")
  effect(${target} ${slug})
  target_include_directories(${target} PRIVATE amps/${slug} amps)
  target_compile_definitions(${target} PRIVATE SUNSET_BANK_ID="${id}" SUNSET_PROFILE=0)
  target_link_libraries(${target} PRIVATE cabinet inflate)
endfunction()

combo(champ ae684311-b5b2-5526-b558-4216cc9fd33a)
combo(deluxe 9270e06c-5afe-5081-b06e-a9db511ed82c)
combo(pro 46b7b26a-aea0-528b-81d3-cf6adccd2273)
combo(twin f8ccaf78-dcef-5940-b5be-295ed5112390)

foreach(slug champ deluxe pro)
  target_compile_definitions(cab-${slug} PRIVATE TONECOIL_COMBO_FOOTPRINT)
endforeach()
target_compile_definitions(cab-twin PRIVATE CRIMSON_HORIZONTAL)

foreach(slug eq chorus delay digital flanger tremolo)
  add_executable(${slug} Pedal.cpp)
  effect(${slug} ${slug})
  target_include_directories(${slug} PRIVATE pedals/${slug})
endforeach()

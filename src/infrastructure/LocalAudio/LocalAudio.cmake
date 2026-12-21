# Pin both archives, including the Eigen revision used by this NAM release.
FetchContent_Declare(tonecoil_nam
    URL https://codeload.github.com/sdatkinson/NeuralAmpModelerCore/tar.gz/1f42f88535884450104b8711d7595019afa0495b
    URL_HASH SHA256=ac10cdabb0a7408e660d5cc403d1260c966bc839b5b5bb71511b663ca6e4a0cf
    SOURCE_SUBDIR unused DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_Declare(tonecoil_eigen
    URL https://gitlab.com/libeigen/eigen/-/archive/bc3b39870ecb690a623a3f49149a358b95c5781d/eigen-bc3b39870ecb690a623a3f49149a358b95c5781d.tar.gz
    URL_HASH SHA256=5f6557d1aca6e959a4b955c55f2935261fd30de59c0c79e35bc6d5cbe1de22d1
    SOURCE_SUBDIR unused DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(tonecoil_nam tonecoil_eigen)
FetchContent_Declare(tonecoil_speexdsp
    URL https://downloads.xiph.org/releases/speex/speexdsp-1.2.1.tar.gz
    URL_HASH SHA256=8c777343e4a6399569c72abc38a95b24db56882c83dbdb6c6424a5f4aeb54d3d
    SOURCE_SUBDIR unused DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(tonecoil_speexdsp)
add_library(ToneCoilResampling STATIC src/infrastructure/LocalAudio/FileRateRender.cpp
    "${tonecoil_speexdsp_SOURCE_DIR}/libspeexdsp/resample.c")
set_target_properties(ToneCoilResampling PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(ToneCoilResampling PRIVATE src "${tonecoil_speexdsp_SOURCE_DIR}/include/speex")
target_compile_definitions(ToneCoilResampling PRIVATE OUTSIDE_SPEEX RANDOM_PREFIX=tonecoil FLOATING_POINT)
if(wasmtime_cpu STREQUAL "x86_64")
    target_compile_definitions(ToneCoilResampling PRIVATE USE_SSE USE_SSE2)
endif()
file(GLOB nam_sources CONFIGURE_DEPENDS "${tonecoil_nam_SOURCE_DIR}/NAM/*.cpp" "${tonecoil_nam_SOURCE_DIR}/NAM/wavenet/*.cpp")
add_library(ToneCoilNam STATIC ${nam_sources} src/infrastructure/LocalAudio/NamRuntime.cpp src/infrastructure/LocalAudio/NamModel.cpp)
target_link_libraries(ToneCoilNam PUBLIC ToneCoilResampling)
# Keep the NAM activation registry local to each plug-in or executable.
set_target_properties(ToneCoilNam PROPERTIES POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)
target_include_directories(ToneCoilNam PRIVATE src ${tonecoil_nam_SOURCE_DIR}
    ${tonecoil_nam_SOURCE_DIR}/Dependencies/nlohmann ${tonecoil_eigen_SOURCE_DIR})
# Avoid packing a new matrix for every 8x8 tap of the full A2 model.
target_compile_definitions(ToneCoilNam PRIVATE NAM_SAMPLE_FLOAT NAM_ENABLE_A2_FAST EIGEN_DONT_PARALLELIZE
    EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD=9 NOMINMAX)
# Use the fused WaveNet taps only. The separate 1x1 projections are faster in Eigen.
set_source_files_properties("${tonecoil_nam_SOURCE_DIR}/NAM/conv1d.cpp" PROPERTIES COMPILE_DEFINITIONS NAM_USE_INLINE_GEMM)
if(MSVC)
    target_compile_options(ToneCoilNam PRIVATE /bigobj /utf-8)
endif()
target_sources(ToneCoil PRIVATE src/infrastructure/LocalAudio/LocalAudioStore.cpp)
target_link_libraries(ToneCoil PRIVATE ToneCoilNam juce::juce_dsp)

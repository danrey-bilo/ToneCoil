set(web_source "${CMAKE_CURRENT_SOURCE_DIR}/frontend")
set(TONECOIL_WEB_DIST "" CACHE PATH "Prebuilt trusted editor with index.html, app.js and app.css")
if(TONECOIL_WEB_DIST)
    foreach(asset index.html app.js app.css)
        if(NOT EXISTS "${TONECOIL_WEB_DIST}/${asset}")
            message(FATAL_ERROR "Missing editor asset: ${TONECOIL_WEB_DIST}/${asset}")
        endif()
        list(APPEND web_assets "${TONECOIL_WEB_DIST}/${asset}")
    endforeach()
else()
    find_program(TONECOIL_NPM NAMES npm.cmd npm REQUIRED)
    # Keep npm artifacts in the build tree.
    set(web_build "${CMAKE_CURRENT_BINARY_DIR}/tonecoil-web-assets")
    file(MAKE_DIRECTORY "${web_build}")
    set(web_deps_stamp "${web_build}/dependencies.stamp")
    add_custom_command(OUTPUT "${web_deps_stamp}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${web_source}/package.json" "${web_source}/package-lock.json" "${web_build}"
        COMMAND "${TONECOIL_NPM}" ci --include=dev --no-audit --no-fund
        COMMAND "${CMAKE_COMMAND}" -E touch "${web_deps_stamp}"
        DEPENDS "${web_source}/package.json" "${web_source}/package-lock.json"
        WORKING_DIRECTORY "${web_build}" VERBATIM)
    file(GLOB_RECURSE web_sources CONFIGURE_DEPENDS "${web_source}/src/*")
    set(web_assets "${web_build}/dist/index.html" "${web_build}/dist/app.js" "${web_build}/dist/app.css")
    add_custom_command(OUTPUT ${web_assets}
        COMMAND "${CMAKE_COMMAND}" -E rm -rf "${web_build}/src"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory "${web_source}/src" "${web_build}/src"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${web_source}/index.html" "${web_source}/build.mjs" "${web_source}/validate-catalog.mjs" "${web_source}/tsconfig.json" "${web_build}"
        COMMAND "${CMAKE_COMMAND}" -E env "TONECOIL_STUDIO_PREVIEW=$<IF:$<BOOL:${TONECOIL_STUDIO_PREVIEW}>,ON,OFF>" "${TONECOIL_NPM}" run build
        DEPENDS "${web_deps_stamp}" ${web_sources} "${web_source}/index.html" "${web_source}/build.mjs" "${web_source}/validate-catalog.mjs" "${web_source}/tsconfig.json"
        WORKING_DIRECTORY "${web_build}" VERBATIM)
endif()
set(iron_art "${PROJECT_SOURCE_DIR}/collections/iron-horizon/artwork")
juce_add_binary_data(ToneCoilWeb HEADER_NAME ToneCoilWeb.h NAMESPACE ToneCoilWeb
    SOURCES ${web_assets} "${iron_art}/vh4Dial.webp" "${iron_art}/powerballDial.webp"
            "${web_source}/src/modules/stompbox.webp" "${web_source}/src/modules/toggle.webp")
set_target_properties(ToneCoilWeb PROPERTIES POSITION_INDEPENDENT_CODE ON)

juce_add_binary_data(ToneCoilTranslations HEADER_NAME ToneCoilTranslations.h NAMESPACE ToneCoilTranslations
    SOURCES "${web_source}/src/i18n/catalog.json" "${web_source}/src/i18n/devices.json"
            "${web_source}/src/i18n/legacy_diagnostics.json")
set_target_properties(ToneCoilTranslations PROPERTIES POSITION_INDEPENDENT_CODE ON)

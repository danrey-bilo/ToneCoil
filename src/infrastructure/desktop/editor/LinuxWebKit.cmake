# Backport JUCE 17012c1 and the WebKit callback fix from e230beb until we
# update 9.0.7. Keep shared or read-only JUCE checkouts untouched.
function(tonecoil_linux_webkit)
    set(module "${JUCE_MODULES_DIR}/juce_gui_extra")
    set(browser "native/juce_WebBrowserComponent_linux.cpp")
    set(output "${CMAKE_CURRENT_BINARY_DIR}/tonecoil-webkit")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${module}/${browser}")
    file(READ "${module}/${browser}" source)

    # JUCE sends a byte count. String(pointer, size_t) counts characters.
    string(REPLACE "lengthsBuffer.getJsonLength() });"
        "CharPointer_UTF8 { buffer.getData() + lengthsBuffer.getJsonLength() } });" source "${source}")
    string(REPLACE [["invokeCallback", var (s)]] [["invokeCallback", String { CharPointer_UTF8 { s } }]]
        source "${source}")

    # The module includes the platform implementation by relative path.
    configure_file("${module}/juce_gui_extra.cpp" "${output}/juce_gui_extra.cpp" COPYONLY)
    file(CONFIGURE OUTPUT "${output}/${browser}" CONTENT "@source@" @ONLY)
    set_source_files_properties("${output}/juce_gui_extra.cpp" PROPERTIES INCLUDE_DIRECTORIES "${module}")
    get_target_property(sources juce_gui_extra INTERFACE_SOURCES)
    list(TRANSFORM sources REPLACE "^.*/juce_gui_extra/juce_gui_extra[.]cpp$" "${output}/juce_gui_extra.cpp")
    set_property(TARGET juce_gui_extra PROPERTY INTERFACE_SOURCES "${sources}")
endfunction()

tonecoil_linux_webkit()

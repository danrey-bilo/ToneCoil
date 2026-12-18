# WebView2 retains a process handle when a visible controller loses its parent HWND.
# The VST3 wrapper detaches before deleting the editor, so hiding in ~WebEditor is too late.
# Adapt only the build-tree wrapper. Re-evaluate the workaround when upgrading JUCE.
function(tonecoil_hide_before_detach)
    set(wrapper juce_audio_plugin_client_VST3)
    get_target_property(sources ${wrapper} INTERFACE_SOURCES)
    set(original "${JUCE_MODULES_DIR}/juce_audio_plugin_client/juce_audio_plugin_client_VST3.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${original}")
    file(READ "${original}" contents)
    set(detach "component->removeFromDesktop();")
    string(FIND "${contents}" "${detach}" first)
    string(FIND "${contents}" "${detach}" last REVERSE)
    if(NOT original IN_LIST sources OR first EQUAL -1 OR NOT first EQUAL last)
        message(FATAL_ERROR "Review JUCE VST3 window detachment before building ToneCoil")
    endif()
    string(REPLACE "${detach}" "component->setVisible (false);\n                ${detach}" adapted "${contents}")
    set(generated "${CMAKE_CURRENT_BINARY_DIR}/tonecoil-vst3/juce_audio_plugin_client_VST3.cpp")
    file(CONFIGURE OUTPUT "${generated}" CONTENT "@adapted@" @ONLY)
    list(REMOVE_ITEM sources "${original}")
    list(APPEND sources "${generated}")
    set_property(TARGET ${wrapper} PROPERTY INTERFACE_SOURCES "${sources}")
endfunction()

tonecoil_hide_before_detach()

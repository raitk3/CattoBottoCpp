# Copy runtime DLLs next to the bot executable (MSVC shared D++ builds).
if(NOT WIN32 OR MINGW OR NOT BUILD_SHARED_LIBS)
    return()
endif()

# dpp.dll — required; lives in the build tree, not in libs/DPP/win32.
if(TARGET dpp)
    add_custom_command(TARGET CattoBottoCpp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:dpp>"
            "$<TARGET_FILE_DIR:CattoBottoCpp>"
        COMMENT "Copying dpp.dll next to CattoBottoCpp"
    )
endif()

set(_dpp_win32 "${CMAKE_SOURCE_DIR}/libs/DPP/win32/bin")
if(NOT EXISTS "${_dpp_win32}")
    return()
endif()

set(_dlls zlib1.dll libcrypto-1_1-x64.dll libssl-1_1-x64.dll)
if(BUILD_VOICE_SUPPORT)
    list(APPEND _dlls opus.dll)
endif()

foreach(_dll IN LISTS _dlls)
    add_custom_command(TARGET CattoBottoCpp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${_dpp_win32}/${_dll}"
            "$<TARGET_FILE_DIR:CattoBottoCpp>"
        COMMENT "Copying ${_dll} next to CattoBottoCpp"
    )
endforeach()

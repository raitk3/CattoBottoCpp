# D++ and spdlog (git submodules under libs/)

# --- D++ (minimal build: no voice, no tests, no coroutines) ---
set(BUILD_VOICE_SUPPORT OFF CACHE BOOL "Disable voice/MLS (much faster builds)" FORCE)
set(DPP_BUILD_TEST OFF CACHE BOOL "Do not build D++ test binaries" FORCE)
set(DPP_INSTALL OFF CACHE BOOL "Do not install D++ when embedded" FORCE)
set(DPP_NO_CORO ON CACHE BOOL "Disable C++20 coroutines in D++" FORCE)
set(DPP_USE_PCH ON CACHE BOOL "Use D++ precompiled headers" FORCE)

# Static D++ on Linux simplifies deployment (single binary + system openssl/zlib).
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Link D++ statically on Linux" FORCE)
endif()

add_subdirectory("${CMAKE_SOURCE_DIR}/libs/DPP" EXCLUDE_FROM_ALL)

# --- spdlog (header-only: skip compiling spdlog.lib) ---
set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "" FORCE)
add_subdirectory("${CMAKE_SOURCE_DIR}/libs/spdlog" EXCLUDE_FROM_ALL)

if(TARGET spdlog)
    set_target_properties(spdlog PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

function(cattobotto_link_dpp target)
    if(TARGET dppstatic)
        target_link_libraries(${target} PRIVATE dppstatic)
    elseif(TARGET dpp)
        target_link_libraries(${target} PRIVATE dpp)
    else()
        message(FATAL_ERROR "D++ target (dpp / dppstatic) not found after add_subdirectory")
    endif()
endfunction()

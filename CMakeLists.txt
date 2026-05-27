cmake_minimum_required(VERSION 3.16)

project(CattoBottoCpp
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "Discord bot using D++ (DPP)"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Built binaries and runtime DLLs live next to artifacts/token.txt.
set(CATTO_ARTIFACTS_DIR "${CMAKE_SOURCE_DIR}/artifacts" CACHE PATH
    "Directory for CattoBottoCpp executable, DLLs, and token.txt")
file(MAKE_DIRECTORY "${CATTO_ARTIFACTS_DIR}")

# Do not set CMAKE_RUNTIME_OUTPUT_DIRECTORY globally — D++ copies bundled DLLs
# into that path at configure time and expects the default layout.

include("${CMAKE_SOURCE_DIR}/cmake/Dependencies.cmake")

add_executable(CattoBottoCpp
    src/src/main.cpp
    src/src/artifact_loader.cpp
    src/src/token_loader.cpp
    src/src/guild_loader.cpp
    src/src/bot_config.cpp
    src/src/interaction_utils.cpp
    src/src/cogs/cog_manager.cpp
    src/src/cogs/chat_cog.cpp
    src/src/cogs/miscellaneous_cog.cpp
    src/src/cogs/experimental_cog.cpp
    src/src/util/morse.cpp
)

target_include_directories(CattoBottoCpp PRIVATE
    "${CMAKE_SOURCE_DIR}/src/inc"
)

# Flat artifacts/ for all configurations (exe sits beside token.txt).
set_target_properties(CattoBottoCpp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CATTO_ARTIFACTS_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CATTO_ARTIFACTS_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CATTO_ARTIFACTS_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CATTO_ARTIFACTS_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CATTO_ARTIFACTS_DIR}"
)

cattobotto_link_dpp(CattoBottoCpp)
target_link_libraries(CattoBottoCpp PRIVATE spdlog::spdlog_header_only)

if(MSVC)
    target_compile_options(CattoBottoCpp PRIVATE /utf-8)
endif()

include("${CMAKE_SOURCE_DIR}/cmake/CopyWindowsDlls.cmake")

install(TARGETS CattoBottoCpp RUNTIME DESTINATION bin)

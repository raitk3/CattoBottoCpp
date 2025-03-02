cmake_minimum_required(VERSION 3.10.0)
project(CattoBottoCpp VERSION 0.1.0 LANGUAGES C CXX DESCRIPTION "CattoBotto but written in C++ using D++")

add_subdirectory(lib/DPP)

message("Source dir:" ${PROJECT_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin) 

add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME}
    dpp
    spdlog
)
target_include_directories(${PROJECT_NAME} PRIVATE
    libs/DPP/include
    libs/spdlog/include
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)


include(CTest)
enable_testing()


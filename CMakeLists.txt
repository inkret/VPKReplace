cmake_minimum_required(VERSION 3.25)

project(VPKReplace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(SOURCEPP_LIBS_START_ENABLED OFF CACHE BOOL "" FORCE)
set(SOURCEPP_USE_VPKPP ON CACHE BOOL "" FORCE)

set(SOURCEPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SOURCEPP_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
set(SOURCEPP_BUILD_C_WRAPPERS OFF CACHE BOOL "" FORCE)
set(SOURCEPP_BUILD_CSHARP_WRAPPERS OFF CACHE BOOL "" FORCE)
set(SOURCEPP_BUILD_PYTHON_WRAPPERS OFF CACHE BOOL "" FORCE)
set(SOURCEPP_BUILD_WASM_WRAPPERS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    sourcepp
    GIT_REPOSITORY https://github.com/craftablescience/sourcepp.git
    GIT_TAG main
)

FetchContent_MakeAvailable(sourcepp)

add_library(VPKReplace STATIC
    VPKReplace.cpp
)

target_include_directories(VPKReplace PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(VPKReplace PUBLIC cxx_std_20)

target_link_libraries(VPKReplace PUBLIC
    sourcepp::vpkpp
)
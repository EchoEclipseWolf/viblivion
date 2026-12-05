cmake_minimum_required(VERSION 3.20)
project(ViblivionLuau LANGUAGES C CXX)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
include(FetchContent)
set(LUAU_BUILD_CLI OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_SHARED OFF CACHE BOOL "" FORCE)
# Runtime bindings use C++ unwinding when a module raises an error.
set(LUAU_EXTERN_C OFF CACHE BOOL "" FORCE)
# Only the source compiler and interpreter are dependencies of the runtime.
FetchContent_Declare(luau URL https://codeload.github.com/luau-lang/luau/tar.gz/5d0e79e61d11ac01888802afabf2476d4e18a0f4
    URL_HASH SHA256=0a2c4e40177a4c46fd471169c1b6585aa76dc0de139ad2d2c3ddf7c020f946b5)
FetchContent_MakeAvailable(luau)
set_property(DIRECTORY "${luau_SOURCE_DIR}" PROPERTY EXCLUDE_FROM_ALL TRUE)
add_library(VibLuau STATIC Runtime.cpp)
target_compile_features(VibLuau PRIVATE cxx_std_17)
target_link_libraries(VibLuau PRIVATE Luau.VM Luau.Compiler)

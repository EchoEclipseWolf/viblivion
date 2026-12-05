cmake_minimum_required(VERSION 3.20)
project(OblivionSettingsUI LANGUAGES C CXX)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
include(FetchContent)

# Match the RmlUi fork and FreeType revision pinned by Dusklight's Aurora renderer.
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
FetchContent_Declare(freetype URL https://files.twilitrealm.dev/freetype-2.14.3.tar.gz
    URL_HASH SHA256=e61b31ab26358b946e767ed7eb7f4bb2e507da1cfefeb7a8861ace7fd5c899a1)
FetchContent_MakeAvailable(freetype)
if(NOT TARGET Freetype::Freetype)
    add_library(Freetype::Freetype ALIAS freetype)
endif()
FetchContent_Declare(rmlui URL https://codeload.github.com/encounter/RmlUi/tar.gz/f00a0fee38391b2f927114e11bea18dc0a7dba1e
    URL_HASH SHA256=6d9fd1164b7873c9dfba72d724753bda9e3db8280c9af802eed8e2a12035f152)
FetchContent_MakeAvailable(rmlui)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(assets menu.rml menu.rcss mods.rcss online.rcss theme.rcss MaterialSymbolsRounded-Regular.ttf FiraSans-Regular.ttf FiraSansCondensed-Bold.ttf)
add_custom_command(OUTPUT settings_assets.h
    COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/embed.py ${CMAKE_CURRENT_BINARY_DIR}/settings_assets.h ${assets}
    DEPENDS embed.py ${assets} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} VERBATIM)
set(png_dir "${rmlui_SOURCE_DIR}/Tests/Dependencies/lodepng")
add_library(SettingsView STATIC SettingsView.cpp ModBrowser.cpp OnlineBrowser.cpp "${png_dir}/lodepng.cpp" ${CMAKE_CURRENT_BINARY_DIR}/settings_assets.h)
target_compile_definitions(SettingsView PRIVATE LODEPNG_NO_COMPILE_ENCODER LODEPNG_NO_COMPILE_DISK)
target_include_directories(SettingsView PRIVATE "${png_dir}" ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(SettingsView PRIVATE RmlUi::Core)

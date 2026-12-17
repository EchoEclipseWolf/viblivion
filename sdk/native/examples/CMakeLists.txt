cmake_minimum_required(VERSION 3.16)
project(ViblivionNativeExamples LANGUAGES CXX)

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" cpu)
if(WIN32 AND cpu MATCHES "^(amd64|x86_64)$" AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(binary windows-x64)
elseif(APPLE AND cpu MATCHES "^(arm64|aarch64)$")
    set(binary macos-arm64)
elseif(APPLE AND cpu MATCHES "^(amd64|x86_64)$")
    set(binary macos-x64)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND cpu MATCHES "^(amd64|x86_64)$")
    set(binary linux-x64)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND cpu MATCHES "^(arm64|aarch64)$")
    set(binary linux-arm64)
else()
    message(FATAL_ERROR "Unsupported native mod target: ${CMAKE_SYSTEM_NAME} ${cpu}")
endif()

option(VIB_NPC_ATLAS "Build the LAN NPC Atlas (requires npm)" OFF)
set(mods framework journal)
if(VIB_NPC_ATLAS)
    list(APPEND mods npc-atlas)
endif()
foreach(mod IN LISTS mods)
    add_library(${mod} SHARED ${mod}/${mod}.cpp)
    target_compile_features(${mod} PRIVATE cxx_std_11)
    target_compile_definitions(${mod} PRIVATE VIB_MOD_BUILD)
    target_include_directories(${mod} PRIVATE ../include framework)
    set_target_properties(${mod} PROPERTIES PREFIX "" OUTPUT_NAME "${binary}"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${mod}"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${mod}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${mod}")
    install(TARGETS ${mod} RUNTIME DESTINATION native-mods/${mod} LIBRARY DESTINATION native-mods/${mod}
        ARCHIVE DESTINATION lib/${mod} EXCLUDE_FROM_ALL)
    install(FILES ${mod}/mod.ini DESTINATION native-mods/${mod})
endforeach()
if(VIB_NPC_ATLAS)
    enable_testing()
    add_subdirectory(npc-atlas)
endif()
install(FILES journal/config.ini DESTINATION native-mods/journal)
install(DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/spell-discount"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/script-activity"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/actor-inspector"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/world-notebook"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/strength-capacity"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/path-edge-probe"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/path-grid-viewer"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/world-snow"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/world-snow-blizzard"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/world-rain"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../luau/examples/fire-meteors"
    DESTINATION native-mods)

cmake_minimum_required(VERSION 3.20)
project(NativeModTests LANGUAGES CXX)
enable_testing()
find_package(Threads REQUIRED)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
add_subdirectory("${root}/sdk/native/examples" examples)
add_subdirectory("${root}/src/NativeMods/Luau" luau-runtime)
add_executable(mod_probe probe.cpp live_controls.cpp asset_overrides.cpp "${root}/src/NativeMods/NativeMods.cpp")
target_compile_features(mod_probe PRIVATE cxx_std_17)
target_compile_definitions(mod_probe PRIVATE TES4_PTR64)
target_include_directories(mod_probe PRIVATE "${root}/src")
target_link_libraries(mod_probe PRIVATE VibLuau ${CMAKE_DL_LIBS})
add_library(failing_mod SHARED failing.cpp)
add_library(contract_mod SHARED contract.cpp)
add_library(optional_mod SHARED optional.cpp)
add_library(test_runtime SHARED test_runtime.cpp)
add_library(actor_probe SHARED actor_probe.cpp)
target_link_libraries(actor_probe PRIVATE Threads::Threads)
add_library(form_probe SHARED form_probe.cpp)
add_library(replacement SHARED replacement.cpp)
target_include_directories(replacement PRIVATE "${root}/sdk/native/examples/framework")
target_include_directories(optional_mod PRIVATE "${root}/sdk/native/examples/framework")
foreach(mod IN ITEMS failing_mod contract_mod optional_mod form_probe replacement actor_probe test_runtime)
    target_compile_features(${mod} PRIVATE cxx_std_11)
    target_compile_definitions(${mod} PRIVATE VIB_MOD_BUILD)
    target_include_directories(${mod} PRIVATE "${root}/sdk/native/include")
endforeach()
add_test(NAME native_mod_packages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/packages.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>" "$<TARGET_FILE:journal>" "$<TARGET_FILE:failing_mod>" "$<TARGET_FILE:contract_mod>" "$<TARGET_FILE:optional_mod>" "$<TARGET_FILE:replacement>" "$<TARGET_FILE:actor_probe>")

add_test(NAME luau_packages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/luau_packages.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:test_runtime>" "$<TARGET_FILE_NAME:framework>")

add_test(NAME live_mod_controls COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/live_controls.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:spell-discount>" "$<TARGET_FILE:framework>" "$<TARGET_FILE:journal>")

add_test(NAME asset_overrides COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/asset_overrides.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>")

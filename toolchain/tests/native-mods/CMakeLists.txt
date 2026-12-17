cmake_minimum_required(VERSION 3.20)
project(NativeModTests LANGUAGES CXX)
enable_testing()
find_package(Threads REQUIRED)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
add_subdirectory("${root}/sdk/native/examples" examples)
add_subdirectory("${root}/src/NativeMods/Luau" luau-runtime)
add_executable(luau_actor_values luau_actor_values.cpp)
target_compile_features(luau_actor_values PRIVATE cxx_std_17)
target_include_directories(luau_actor_values PRIVATE "${root}/src")
target_link_libraries(luau_actor_values PRIVATE VibLuau)
add_test(NAME luau_actor_values COMMAND luau_actor_values "${root}/sdk/luau/examples/add-actor-values/res")
add_executable(luau_menuque luau_menuque.cpp)
target_compile_features(luau_menuque PRIVATE cxx_std_17)
target_include_directories(luau_menuque PRIVATE "${root}/src")
target_link_libraries(luau_menuque PRIVATE VibLuau)
add_test(NAME luau_menuque COMMAND luau_menuque "${root}/sdk/luau/examples/menuque/res")
add_subdirectory("${root}/src/NativeMods/Catalog" mod-catalog)
add_executable(mod_probe probe.cpp editable.cpp mod_page.cpp diagnostics.cpp framework_reload.cpp actor_query_perf.cpp live_controls.cpp catalog_live.cpp asset_overrides.cpp "${root}/src/NativeMods/NativeMods.cpp")
target_compile_features(mod_probe PRIVATE cxx_std_17)
target_sources(mod_probe PRIVATE weather_effects.cpp)
target_sources(mod_probe PRIVATE area_harvest.cpp)
target_sources(mod_probe PRIVATE heros_path.cpp)
add_test(NAME heros_path COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/heros_path.py" "$<TARGET_FILE:mod_probe>")
add_test(NAME area_harvest COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/area_harvest.py" "$<TARGET_FILE:mod_probe>")
add_test(NAME weather_effects COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/weather_effects.py" "$<TARGET_FILE:mod_probe>")
target_compile_definitions(mod_probe PRIVATE VIBLIVION)
target_include_directories(mod_probe PRIVATE "${root}/src")
target_link_libraries(mod_probe PRIVATE VibLuau VibCatalog ${CMAKE_DL_LIBS})
add_executable(catalog_probe catalog_probe.cpp)
target_compile_features(catalog_probe PRIVATE cxx_std_17)
target_include_directories(catalog_probe PRIVATE "${root}/src")
target_link_libraries(catalog_probe PRIVATE VibCatalog)
add_test(NAME online_mod_catalog COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/catalog_test.py"
    "$<TARGET_FILE:catalog_probe>" "$<TARGET_FILE:mod_probe>")
add_library(editable_native SHARED editable_native.cpp)
add_library(binding_probe SHARED binding_probe.cpp)
add_library(failing_mod SHARED failing.cpp)
add_library(contract_mod SHARED contract.cpp)
add_library(optional_mod SHARED optional.cpp)
add_library(test_runtime SHARED test_runtime.cpp)
add_library(actor_query_probe SHARED actor_query_probe.cpp)
add_library(actor_probe SHARED actor_probe.cpp)
target_link_libraries(actor_probe PRIVATE Threads::Threads)
add_library(form_probe SHARED form_probe.cpp)
add_library(replacement SHARED replacement.cpp)
target_include_directories(replacement PRIVATE "${root}/sdk/native/examples/framework")
target_include_directories(optional_mod PRIVATE "${root}/sdk/native/examples/framework")
foreach(mod IN ITEMS editable_native binding_probe failing_mod contract_mod optional_mod form_probe replacement actor_probe actor_query_probe test_runtime)
    target_compile_features(${mod} PRIVATE cxx_std_11)
    target_compile_definitions(${mod} PRIVATE VIB_MOD_BUILD)
    target_include_directories(${mod} PRIVATE "${root}/sdk/native/include")
endforeach()
add_test(NAME native_mod_packages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/packages.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>" "$<TARGET_FILE:journal>" "$<TARGET_FILE:failing_mod>" "$<TARGET_FILE:contract_mod>" "$<TARGET_FILE:optional_mod>" "$<TARGET_FILE:replacement>" "$<TARGET_FILE:actor_probe>")

add_test(NAME luau_packages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/luau_packages.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:test_runtime>" "$<TARGET_FILE_NAME:framework>")

add_test(NAME framework_luau_bindings COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/framework_luau.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>" "$<TARGET_FILE:replacement>" "$<TARGET_FILE:binding_probe>")

add_test(NAME rich_mod_pages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/mod_page.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>")

add_test(NAME live_mod_controls COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/live_controls.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>" "$<TARGET_FILE:journal>")

add_test(NAME asset_overrides COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/asset_overrides.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:framework>")

add_test(NAME actor_query_packages COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/actor_queries.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:actor_query_probe>")
add_test(NAME actor_query_performance COMMAND mod_probe query-perf)
add_test(NAME query_reference_results COMMAND mod_probe query-reference)
add_test(NAME nearby_query_performance COMMAND mod_probe query-spatial)

foreach(module IN ITEMS managed_one managed_two managed_consumer)
    add_library(${module} SHARED managed.cpp)
    target_compile_definitions(${module} PRIVATE VIB_MOD_BUILD)
    target_include_directories(${module} PRIVATE "${root}/sdk/native/include")
endforeach()
target_compile_definitions(managed_two PRIVATE REVISION=2)
target_compile_definitions(managed_consumer PRIVATE CONSUMER)
add_test(NAME framework_reload COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/framework_reload.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:managed_one>" "$<TARGET_FILE:managed_two>" "$<TARGET_FILE:managed_consumer>")

add_test(NAME diagnostic_tools COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/diagnostics.py"
    "$<TARGET_FILE:mod_probe>")

add_test(NAME editable_systems COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/editable.py"
    "$<TARGET_FILE:mod_probe>" "$<TARGET_FILE:editable_native>" "$<TARGET_FILE_NAME:framework>")

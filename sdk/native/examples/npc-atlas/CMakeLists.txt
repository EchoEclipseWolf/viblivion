find_package(Threads REQUIRED)
target_sources(npc-atlas PRIVATE server.cpp)
target_compile_features(npc-atlas PRIVATE cxx_std_17)
target_link_libraries(npc-atlas PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
if(WIN32)
    target_link_libraries(npc-atlas PRIVATE ws2_32 iphlpapi winmm)
endif()

find_program(NPM_EXECUTABLE NAMES npm.cmd npm)
if(NOT NPM_EXECUTABLE)
    message(FATAL_ERROR "NPC Atlas needs npm to stage its local Three.js and font files")
endif()
set(web "${CMAKE_CURRENT_BINARY_DIR}/web")
file(MAKE_DIRECTORY "${web}")
foreach(file package.json package-lock.json)
    configure_file("web/${file}" "${web}/${file}" COPYONLY)
endforeach()
add_custom_command(OUTPUT "${web}/installed"
    COMMAND "${NPM_EXECUTABLE}" ci --ignore-scripts --no-audit --no-fund
    COMMAND "${CMAKE_COMMAND}" -E touch "${web}/installed"
    DEPENDS "${web}/package.json" "${web}/package-lock.json"
    WORKING_DIRECTORY "${web}" VERBATIM)
add_custom_target(atlas-deps DEPENDS "${web}/installed")
add_dependencies(npc-atlas atlas-deps)
set(dest native-mods/npc-atlas)
set(three "${web}/node_modules/three")
set(font "${web}/node_modules/@fontsource/cinzel")
install(FILES config.ini README.md DESTINATION "${dest}")
install(FILES web/index.html web/style.css web/app.js web/map.js web/layout.js web/compass.svg
    "${three}/build/three.module.min.js" "${three}/build/three.core.min.js"
    "${font}/files/cinzel-latin-600-normal.woff2" DESTINATION "${dest}/web")
install(FILES "${three}/LICENSE" DESTINATION "${dest}" RENAME three-LICENSE.txt)
install(FILES "${font}/LICENSE" DESTINATION "${dest}" RENAME cinzel-LICENSE.txt)

add_executable(atlas-geography-test tests/geography.cpp)
target_include_directories(atlas-geography-test PRIVATE . ../../include)
target_compile_features(atlas-geography-test PRIVATE cxx_std_17)
add_test(NAME atlas-geography COMMAND atlas-geography-test)
find_program(NODE_EXECUTABLE node)
if(NODE_EXECUTABLE)
    add_test(NAME atlas-browser-logic COMMAND "${NODE_EXECUTABLE}" --test
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/layout.mjs")
endif()

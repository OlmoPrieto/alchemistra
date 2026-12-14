cmake_minimum_required(VERSION 3.22.1)
project(alchemistra_android LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

get_filename_component(PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../../../.." ABSOLUTE)
set(RAYLIB_DIR "${PROJECT_ROOT}/Android/third_party/raylib")

if(NOT EXISTS "${RAYLIB_DIR}/src/CMakeLists.txt")
  message(FATAL_ERROR
    "raylib source is missing at ${RAYLIB_DIR}. See Android/README.md to populate Android/third_party/raylib.")
endif()

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(PLATFORM Android CACHE STRING "" FORCE)
add_subdirectory("${RAYLIB_DIR}/src" raylib)

set(ENET_SOURCES
  "${PROJECT_ROOT}/src/enet/callbacks.c"
  "${PROJECT_ROOT}/src/enet/compress.c"
  "${PROJECT_ROOT}/src/enet/host.c"
  "${PROJECT_ROOT}/src/enet/list.c"
  "${PROJECT_ROOT}/src/enet/packet.c"
  "${PROJECT_ROOT}/src/enet/peer.c"
  "${PROJECT_ROOT}/src/enet/protocol.c"
  "${PROJECT_ROOT}/src/enet/unix.c"
)

set(GAME_SOURCES
  "${PROJECT_ROOT}/src/main.cpp"
  "${PROJECT_ROOT}/src/game/game.cpp"
  "${PROJECT_ROOT}/src/game/game_manager.cpp"
  "${PROJECT_ROOT}/src/game/game_scene.cpp"
  "${PROJECT_ROOT}/src/game/inventory_scene.cpp"
  "${PROJECT_ROOT}/src/game/potions_scene.cpp"
  "${PROJECT_ROOT}/src/game/scene.cpp"
  "${PROJECT_ROOT}/src/ui/UI.cpp"
)

add_library(alchemistra SHARED ${GAME_SOURCES} ${ENET_SOURCES})
target_include_directories(alchemistra PRIVATE "${PROJECT_ROOT}/include")
target_compile_definitions(alchemistra PRIVATE __ANDROID__ PLATFORM_ANDROID)
target_link_libraries(alchemistra PRIVATE raylib log android EGL GLESv2 OpenSLES)

file(COPY "${PROJECT_ROOT}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/assets")

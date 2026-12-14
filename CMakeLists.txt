cmake_minimum_required(VERSION 3.24)
project(alchemistra LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ALCHEMISTRA_HEADLESS "Build the renderer validation backend" ON)

set(GAME_SOURCES
  src/main.cpp
  src/game/game.cpp
  src/game/game_manager.cpp
  src/game/game_scene.cpp
  src/game/inventory_scene.cpp
  src/game/potions_scene.cpp
  src/game/scene.cpp
  src/ui/UI.cpp
  src/enet/callbacks.c
  src/enet/compress.c
  src/enet/host.c
  src/enet/list.c
  src/enet/packet.c
  src/enet/peer.c
  src/enet/protocol.c
)

if(WIN32)
  list(APPEND GAME_SOURCES src/enet/win32.c)
else()
  list(APPEND GAME_SOURCES src/enet/unix.c)
endif()

add_executable(alchemistra ${GAME_SOURCES}
  src/render/core/RenderAPI.cpp
  src/render/core/RenderDevice.cpp
  src/render/backends/headless/HeadlessDevice.cpp
  src/render/backends/vulkan/VulkanDevice.cpp
  src/render/backends/metal/MetalDevice.cpp
)
target_include_directories(alchemistra PRIVATE include)

if(ALCHEMISTRA_HEADLESS)
  target_compile_definitions(alchemistra PRIVATE ALCHEMISTRA_HEADLESS=1)
else()
  find_package(Vulkan REQUIRED)
  find_package(glfw3 CONFIG REQUIRED)
  target_link_libraries(alchemistra PRIVATE Vulkan::Vulkan glfw)
  target_compile_definitions(alchemistra PRIVATE ALCHEMISTRA_VULKAN=1)
endif()

if(WIN32)
  target_link_libraries(alchemistra PRIVATE winmm ws2_32)
endif()

if(MSVC)
  set_source_files_properties(
    src/enet/callbacks.c src/enet/compress.c src/enet/host.c src/enet/list.c
    src/enet/packet.c src/enet/peer.c src/enet/protocol.c src/enet/win32.c
    PROPERTIES COMPILE_OPTIONS "/wd5287")
endif()

add_custom_command(TARGET alchemistra POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:alchemistra>/assets")

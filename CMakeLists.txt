cmake_minimum_required(VERSION 3.21)

project("CrazyTankGameProject" C CXX)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # compile_commands.json for clangd

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
message(STATUS "Build type is ${CMAKE_BUILD_TYPE}")

if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

find_package(OpenMP REQUIRED)

### MFA engine (git submodule) ###########################
# The engine fetches its own SDL2 and Vulkan submodules. Its shaders are compiled at build time.

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/engine/CMakeLists.txt")
    find_package(Git QUIET)
    if(GIT_FOUND)
        execute_process(COMMAND "${GIT_EXECUTABLE}" submodule update --init -- engine
                        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    endif()
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/engine/CMakeLists.txt")
        message(FATAL_ERROR "The engine submodule is missing. Run: git submodule update --init engine")
    endif()
endif()

# The game uses only the core modules. Turn on MFA_ENGINE_WITH_SOUND here when sound comes back (mfa::sound).
add_subdirectory(engine)

### Game ##################################################

add_subdirectory(executables/common)        # 2024 render utilities shared by the game and the mesh viewer
add_subdirectory(executables/mesh-viewer)
add_subdirectory(executables/crazy-tank-game)

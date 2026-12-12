cmake_minimum_required(VERSION 3.21)
project(CUBO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static SDL: no DLLs to copy
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(SDL3     GIT_REPOSITORY https://github.com/libsdl-org/SDL.git     GIT_TAG release-3.4.20 GIT_SHALLOW TRUE)
FetchContent_Declare(SDL3_ttf GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git GIT_TAG release-3.2.2  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(SDL3 SDL3_ttf)

file(GLOB ENGINE_SRC CONFIGURE_DEPENDS classes/*.cpp)
add_executable(CUBO 3D.cpp ${ENGINE_SRC})
target_include_directories(CUBO PRIVATE classes)
target_link_libraries(CUBO PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)

if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    add_custom_command(TARGET CUBO POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:CUBO>/assets"
        VERBATIM)
endif()
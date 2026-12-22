cmake_minimum_required(VERSION 3.20)
project(player_extension)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Отключаем полную статическую линковку, вызывающую конфликт с MinGW GCC 15
set(GODOTCPP_USE_STATIC_CPP OFF CACHE BOOL "" FORCE)
set(GODOTCPP_API_VERSION "4.8")
add_subdirectory(godot-cpp)

add_library(${PROJECT_NAME} SHARED
        src/register_types.cpp
        src/register_types.h
        src/player.cpp
        src/player.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE godot::cpp)
target_include_directories(${PROJECT_NAME} PRIVATE src)

if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,--allow-multiple-definition)
    target_link_libraries(${PROJECT_NAME} PRIVATE mingw32 gcc_s gcc msvcrt)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)
if(MINGW)
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll"
            "${MINGW_BIN_DIR}/libstdc++-6.dll"
            "${MINGW_BIN_DIR}/libwinpthread-1.dll"
            "${CMAKE_SOURCE_DIR}/bin"
    )
endif()
cmake_minimum_required(VERSION 3.25)
project(OldCity LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GODOTCPP_API_VERSION "4.3" CACHE STRING "" FORCE)
set(GODOTCPP_USE_STATIC_CPP OFF CACHE BOOL "" FORCE)
set(GODOTCPP_BUILD_PROFILE "${PROJECT_SOURCE_DIR}/profile.json" CACHE PATH "" FORCE)
add_subdirectory(godot-cpp SYSTEM)

add_library(city SHARED)
add_subdirectory(src)
target_link_libraries(city PRIVATE godot::cpp)
set_target_properties(city PROPERTIES PREFIX "" OUTPUT_NAME "city")
set(game_bin "${PROJECT_SOURCE_DIR}/project/bin")
add_custom_command(TARGET city POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${game_bin}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:city>" "${game_bin}/"
    VERBATIM)

if(MINGW AND CMAKE_CROSSCOMPILING)
    target_link_options(city PRIVATE -static -s)
elseif(MINGW)
    get_filename_component(compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
    foreach(dll libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll)
        add_custom_command(TARGET city POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${compiler_dir}/${dll}" "${game_bin}/"
            VERBATIM)
    endforeach()
endif()

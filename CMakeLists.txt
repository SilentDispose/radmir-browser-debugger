cmake_minimum_required(VERSION 3.15)

project(radmir-browser-debugger)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)

FetchContent_Declare(
    kthook
    GIT_REPOSITORY https://github.com/kin4stat/kthook.git
    GIT_TAG 4331456543f408c42122ced22144cfb698031266
)

FetchContent_MakeAvailable(kthook)

add_library(${PROJECT_NAME} SHARED source/main.cpp)

target_link_libraries(${PROJECT_NAME} PUBLIC kthook)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".asi")
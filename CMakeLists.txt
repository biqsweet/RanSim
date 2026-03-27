cmake_minimum_required(VERSION 4.3)
project(RanSim C)

set(CMAKE_C_STANDARD 11)

add_subdirectory("/mnt/storage/archFiles/coding/RanGL" RanGL_build)

add_executable(RanSim main.c)

target_link_libraries(RanSim PRIVATE RanGL m)
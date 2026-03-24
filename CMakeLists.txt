cmake_minimum_required(VERSION 4.1)
project(Azalea C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Azalea
        interpreter.c)

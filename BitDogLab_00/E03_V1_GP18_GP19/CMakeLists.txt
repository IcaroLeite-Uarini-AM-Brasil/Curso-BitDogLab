cmake_minimum_required(VERSION 3.20)
set(PICO_BOARD pico_w CACHE STRING "Pico W da BitDogLab")
include(ambiente.cmake)
include(pico_sdk_import.cmake)

project(E03_V1_GP18_GP19 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
pico_sdk_init()

include(firmware.cmake)

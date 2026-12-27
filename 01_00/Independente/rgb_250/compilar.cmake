cmake_minimum_required(VERSION 3.20)
set(F "C:/BitDogLab/Ferramentas_01_00")
set(src "${CMAKE_CURRENT_LIST_DIR}")
set(dest "${src}/build")

file(GLOB_RECURSE lista "${F}/picotool/picotoolConfig.cmake")
list(LENGTH lista total)
if(NOT total EQUAL 1)
    message(FATAL_ERROR "Confira a pasta picotool. Esperado um picotoolConfig.cmake.")
endif()
list(GET lista 0 arquivo)
get_filename_component(pt "${arquivo}" DIRECTORY)

execute_process(
    COMMAND "${CMAKE_COMMAND}" -S "${src}" -B "${dest}" -G Ninja
        "-DCMAKE_BUILD_TYPE=Release"
        "-DCMAKE_MAKE_PROGRAM:FILEPATH=${F}/ninja/ninja.exe"
        "-DPICO_SDK_PATH:PATH=${F}/pico-sdk"
        "-DPICO_TOOLCHAIN_PATH:PATH=${F}/arm"
        "-Dpicotool_DIR:PATH=${pt}"
    COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
    COMMAND "${CMAKE_COMMAND}" --build "${dest}" --target rgb_250
    COMMAND_ERROR_IS_FATAL ANY
)
if(NOT EXISTS "${dest}/rgb_250.uf2")
    message(FATAL_ERROR "UF2 ausente. Confira o picotool.")
endif()
message(STATUS "UF2 pronto em ${dest}/rgb_250.uf2")

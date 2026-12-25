# Uma unica lista de fontes para o terminal e a extensao Pico.
set(dir "${CMAKE_CURRENT_LIST_DIR}")
set(fontes
    "${dir}/src/inicio.c"
    "${dir}/src/v1.c"
    "${dir}/src/botao.c"
    "${dir}/src/exemplo.c"
    "${dir}/src/saidas.c"
    "${dir}/src/tempo.c"
    "${dir}/src/intervalo.c"
)
set_source_files_properties(${fontes} PROPERTIES
    COMPILE_OPTIONS "-std=c11;-Wall;-Wextra;-Werror;-Wmissing-prototypes")
add_executable(E03_V1_GP18_GP19 ${fontes})
target_include_directories(E03_V1_GP18_GP19 PRIVATE "${dir}/inc")
target_link_libraries(E03_V1_GP18_GP19 PRIVATE pico_stdlib)
pico_enable_stdio_usb(E03_V1_GP18_GP19 0)
pico_enable_stdio_uart(E03_V1_GP18_GP19 0)
pico_add_extra_outputs(E03_V1_GP18_GP19)

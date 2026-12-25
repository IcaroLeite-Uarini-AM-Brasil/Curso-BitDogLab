# Uma unica lista de fontes para o terminal e a extensao Pico.
set(dir "${CMAKE_CURRENT_LIST_DIR}")
set(fontes
    "${dir}/src/inicio.c"
    "${dir}/src/exemplo.c"
    "${dir}/src/saidas.c"
    "${dir}/src/botao.c"
    "${dir}/src/tempo.c"
)
set_source_files_properties(${fontes} PROPERTIES
    COMPILE_OPTIONS "-std=c11;-Wall;-Wextra;-Werror;-Wmissing-prototypes")
add_executable(P07_GP18 ${fontes})
target_include_directories(P07_GP18 PRIVATE "${dir}/inc")
target_link_libraries(P07_GP18 PRIVATE pico_stdlib)
pico_enable_stdio_usb(P07_GP18 0)
pico_enable_stdio_uart(P07_GP18 0)
pico_add_extra_outputs(P07_GP18)

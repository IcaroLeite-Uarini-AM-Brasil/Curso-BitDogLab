# Uma unica lista de fontes para o terminal e a extensao Pico.
set(dir "${CMAKE_CURRENT_LIST_DIR}")
# A copia exportada leva os modulos de que precisa junto com o exemplo.
if(EXISTS "${dir}/Bibliotecas/inc/placa.h")
    set(bib "${dir}/Bibliotecas")
else()
    set(bib "${dir}/../Bibliotecas")
endif()
set(fontes
    "${dir}/exemplo.c"
    "${bib}/src/placa.c"
    "${bib}/src/main.c"
    "${bib}/src/tempo.c"
    "${bib}/src/intervalo.c"
    "${bib}/execucao/v1.c"
)
set_source_files_properties(${fontes} PROPERTIES
    COMPILE_OPTIONS "-std=c11;-Wall;-Wextra;-Werror;-Wmissing-prototypes")
add_executable(E03_V1 ${fontes})
target_include_directories(E03_V1 PRIVATE "${bib}/inc" "${dir}")
target_link_libraries(E03_V1 PRIVATE pico_stdlib)
pico_enable_stdio_usb(E03_V1 0)
pico_enable_stdio_uart(E03_V1 0)
pico_add_extra_outputs(E03_V1)

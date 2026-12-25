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
    "${bib}/src/inicio.c"
    "${bib}/src/tempo.c"
    "${bib}/src/intervalo.c"
)
set_source_files_properties(${fontes} PROPERTIES
    COMPILE_OPTIONS "-std=c11;-Wall;-Wextra;-Werror;-Wmissing-prototypes")
add_executable(P10 ${fontes})
target_include_directories(P10 PRIVATE "${bib}/inc" "${dir}")
target_link_libraries(P10 PRIVATE pico_stdlib)
pico_enable_stdio_usb(P10 0)
pico_enable_stdio_uart(P10 0)
pico_add_extra_outputs(P10)

cmake_minimum_required(VERSION 3.20)
set(raiz "${CMAKE_CURRENT_LIST_DIR}")
set(alvo E03_V1_GP18_GP19)
if(DEFINED ALVO AND NOT "${ALVO}" STREQUAL "${alvo}")
    message(FATAL_ERROR "Nesta pasta o alvo e ${alvo}. Para selecionar outro, use Ferramentas/compilar.cmake na raiz.")
endif()

# Na instalação da extensão o Ninja pode estar apenas no perfil do usuário.
if(CMAKE_HOST_WIN32)
    file(TO_CMAKE_PATH "$ENV{USERPROFILE}" perfil)
else()
    set(perfil "$ENV{HOME}")
endif()
file(GLOB locais LIST_DIRECTORIES true "${perfil}/.pico-sdk/ninja/*")
list(SORT locais COMPARE NATURAL ORDER DESCENDING)
find_program(ninja NAMES ninja HINTS ${locais} REQUIRED)
set(saida "${raiz}/build")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${raiz}" -B "${saida}" -G Ninja
    "-DCMAKE_MAKE_PROGRAM:FILEPATH=${ninja}" -DPICO_BOARD=pico_w -DCMAKE_BUILD_TYPE=Release
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${saida}" --parallel 4 --target "${alvo}"
    COMMAND_ERROR_IS_FATAL ANY)
foreach(ext IN ITEMS elf uf2)
    if(NOT EXISTS "${saida}/${alvo}.${ext}")
        message(FATAL_ERROR "Falta ${alvo}.${ext}. Confira a instalacao do picotool no SDK.")
    endif()
endforeach()
message(STATUS "ELF pronto em ${saida}/${alvo}.elf")
message(STATUS "UF2 pronto em ${saida}/${alvo}.uf2")

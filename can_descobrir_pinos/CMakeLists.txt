cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# ESP-IDF 6.x marca o driver TWAI legado como deprecated (#warning) e o projeto compila com -Werror.
idf_build_set_property(COMPILE_OPTIONS "-Wno-error=cpp" APPEND)

project(teste_can_pinos)

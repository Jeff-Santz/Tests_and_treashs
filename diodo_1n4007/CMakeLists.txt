cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(teste_1n4007)

# espressif/led_strip 2.5.x usa heap_caps_*/MALLOC_CAP_* sem incluir esp_heap_caps.h;
# no ESP-IDF 6.x isso quebra o build. Forca o include so nesse componente (workaround).
idf_component_get_property(_led_strip_lib espressif__led_strip COMPONENT_LIB)
target_compile_options(${_led_strip_lib} PRIVATE -include esp_heap_caps.h)

add_compile_definitions()
add_library(GC9A01Lib INTERFACE)
target_sources(GC9A01Lib INTERFACE
${CMAKE_CURRENT_LIST_DIR}/GC9A01.cpp
${CMAKE_CURRENT_LIST_DIR}/CEye.cpp
)

target_include_directories(GC9A01Lib INTERFACE
${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(GC9A01Lib INTERFACE
pico_stdlib
hardware_spi
pico_ch1115
)

add_executable(GC9A01Test
    GC9A01Test.cpp
    )
target_link_libraries(GC9A01Test
    pico_stdlib
    GC9A01Lib
)   
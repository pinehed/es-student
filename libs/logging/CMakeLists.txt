cmake_minimum_required(VERSION 3.15)


add_library(logging STATIC
    src/log.c
)


target_link_libraries(logging PRIVATE
    pico_unique_id
)


target_compile_definitions()
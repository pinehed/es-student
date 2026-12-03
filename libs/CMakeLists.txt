cmake_minimum_required(VERSION 3.15)


add_subdirectory(
    device
    logging
    profiling
    stdio-text-protocol
)

target_link_libraries(stdio-text-protocol PRIVATE
    pico_stdlib
    pico_unique_id
)


target_compile_definitions()
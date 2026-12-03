cmake_minimum_required(VERSION 3.15)


add_subdirectory(stdio-text-protocol)
add_subdirectory(systime)
add_subdirectory(profiling)
add_subdirectory(device)
add_subdirectory(logging)

target_link_libraries(stdio-text-protocol PRIVATE
    pico_stdlib
    pico_unique_id
)


target_compile_definitions()
cmake_minimum_required(VERSION 3.15)


set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)


add_library(device STATIC
    src/device.c
)

target_include_directories(device PUBLIC
    include
)

target_link_libraries(device PRIVATE
    pico_stdlib
    pico_unique_id

    logging
)


target_compile_definitions(device PRIVATE
    FIRMWARE_BOARD="${PICO_BOARD}"
)

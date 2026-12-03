cmake_minimum_required(VERSION 3.15)


add_library(device STATIC
    src/device.c
)

target_include_directories(device PUBLIC
    include
)

target_link_libraries(device PRIVATE
    pico_stdlib
    pico_unique_id
)


# Добавить к сборке проекта описание из device/CMakeLists.txt
add_subdirectory(device)

target_link_libraries(${PROJECT_NAME} pico_stdlib device)

target_compile_definitions()
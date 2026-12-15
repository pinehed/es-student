cmake_minimum_required(VERSION 3.15)

set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

include(pico_sdk_import.cmake)

project(311_adc)

pico_sdk_init()

add_compile_options(-Wall)  


add_subdirectory(../libs ${CMAKE_BINARY_DIR}/libs)




# железо прибора: единственное место проекта с SDK
add_library(platform STATIC
    platform/platform.c
)
# путь к заголовкам — папка проекта, platform подключает pico_stdlib как PRIVATE;
# через этот путь logic находит и firmware.h
target_include_directories(platform  PUBLIC
    platform
) 
target_link_libraries(platform PRIVATE
    pico_stdlib
    hardware_adc
)



# логика прибора: задачи и команды, без SDK
add_library(logic STATIC
    # исходники api, led-task, button-task и pi-task
    logic/api/api.c
    logic/api/api-callbacks.c
    logic/led-task/led-task.c
    logic/button-task/button-task.c
    logic/pi-task/pi-task.c
)
# путь к заголовкам — папка logic
# stdio_text_protocol — PUBLIC, остальные библиотеки — PRIVATE
target_include_directories(logic  PUBLIC
    logic)

target_link_libraries(logic 
    PUBLIC
         stdio-text-protocol
    PRIVATE
        platform
        
        logging
        systime
        device
        profiling
)



add_executable(${PROJECT_NAME}
    main.c
)

target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    pico_unique_id 

    logging
    systime
    device
    profiling
    stdio-text-protocol 

    logic
    platform
  
)

# выключатель профилирования: 0 — вызовов секундомеров в образе нет
target_compile_definitions(profiling PUBLIC
    PROFILING_ENABLED=1
)


target_compile_definitions(${PROJECT_NAME} PRIVATE
    DEVICE_BOARD="${PICO_BOARD}"
)


pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0) 

pico_add_extra_outputs(${PROJECT_NAME}) 


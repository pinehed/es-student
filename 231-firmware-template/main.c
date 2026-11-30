
// добавляем заголовочный файл функций ввода-вывода
#include "pico/stdlib.h"

#include <stdio.h>
#include <string.h>

//свои модули
#include "log.h"
#include "device.h"
#include "profiling.h"
#include "stdio-text-protocol.h"
#include "pi-task.h"


int main()
{     
     // запоминаем начальное показание часов для профилирования
     profiling_init();

    stdio_text_protocol_init();
    led_task_init();
    button_task_init();
    

    LOG_INF("%s %s\n", DEVICE_NAME, FIRMWARE_VERSION); //При запуске имя и версию прошивки выводит 
   
    while (1)
    {   // учитываем прошлую итерацию
        profiling_iteration();

        led_task_handle();
        button_task_handle();
        pi_task_handle();

        // принятая строка становится командой, команда — действием прибора
        const command_t *command = stdio_text_protocol_handle();
        if (command != NULL)
        {
            api_handle(command);
        }
    }
}

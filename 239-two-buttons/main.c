#include <stdio.h>
#include <string.h>

//свои модули
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include "logging/log.h"
#include "device/device.h"
#include "profiling/profiling.h"
#include "stdio-text-protocol/stdio-text-protocol.h"
#include "platform/platform.h"
#include "api/api.h"
#include "firmware.h"



typedef enum {
    STOPWATCH_LOOP,
    STOPWATCH_COMMAND,
    STOPWATCH_LED,
    STOPWATCH_BUTTON,
    STOPWATCH_PI
} profiling_n_t; //перечисляемый тип. Даёт имена набору целых значений


int main()
{
    platform_init();

    // 1 журнал: имя и версия прошивки; секундомеры
     // запоминаем начальное показание часов для профилирования
    profiling_stopwatch_init(STOPWATCH_LOOP,"loop");
    profiling_stopwatch_init(STOPWATCH_COMMAND,"command");
    profiling_stopwatch_init(STOPWATCH_LED,"led");
    profiling_stopwatch_init(STOPWATCH_BUTTON,"button");
    profiling_stopwatch_init(STOPWATCH_PI,"pi");

    LOG_INF("%s %s\n", FIRMWARE_NAME, FIRMWARE_VERSION); //При запуске имя и версию прошивки выводит 
    // 2 запуск протокола и задач
    stdio_text_protocol_init();

    // 3 нажатие переводит светодиод в следующее состояние
    button_task_init(0, led_task_next_state,led_task_blink);
    button_task_init(1, led_task_next_period, NULL);

    led_task_init();

    while (1)
    {    
        //4  команда из протокола — в api; обработчики задач под секундомерами
            profiling_start(STOPWATCH_LOOP); //часы общие:завод

            
    // приём символа и выполнение команды — между стартом и остановкой STOPWATCH_COMMAND
    // обработчик светодиода — STOPWATCH_LED, кнопки — STOPWATCH_BUTTON, π — STOPWATCH_PI
      
        profiling_start(STOPWATCH_LED);
        led_task_handle();
        profiling_stop(STOPWATCH_LED);

        profiling_start(STOPWATCH_BUTTON);
        button_task_handle();
        profiling_stop(STOPWATCH_BUTTON);
       

        profiling_start(STOPWATCH_PI);
        pi_task_handle();
        profiling_stop(STOPWATCH_PI);
       
        
        profiling_start(STOPWATCH_COMMAND);
        // принятая строка становится командой, команда — действием прибора
        const command_t *command = stdio_text_protocol_handle();
        if (command != NULL)
        {
            api_handle(command);
        }
        profiling_stop(STOPWATCH_COMMAND);



        profiling_stop(STOPWATCH_LOOP); //часы общие:сброс
    }
}
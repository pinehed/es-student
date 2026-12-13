#include "button-task/button-task.h"

#include "../platform/platform.h"
#include "systime/systime.h"

typedef enum {
    BUTTON_STATE_OFF,
    BUTTON_STATE_ON,
    BUTTON_STATE_ON_TO_OFF,
    BUTTON_STATE_OFF_TO_ON,
} button_state_t; //перечисляемый тип. Даёт имена набору целых значений

static button_state_t button_state;
static uint64_t last_us;

const uint32_t DEBOUNCE_MS = 20*1000; //константа задержки

uint32_t get_press_count = 0;
//______________________________________________________________________________
button_task_callback_t press = 0;

void button_task_init(button_task_callback_t on_press)
{
    press = on_press;
}


profiling_result_t stopwatch[PROFILING_N];


void profiling_stopwatch_init(uint32_t id, const char *name)
{   strncpy(stopwatch[id].name, name, sizeof(stopwatch[id].name) - 1);
    stopwatch[id].nn = 0;
    stopwatch[id].previous_us =0;
    stopwatch[id].sr= 0;

    stopwatch[id].max= 0;
    stopwatch[id].avg_sum= 0;
    stopwatch[id].on_or_off = true;
    stopwatch[id].started = false;
}


//____________________________________________________________________--





void button_task_handle(void)
{
    // читаем уровень: нажатая кнопка замыкает вывод на землю и даёт ноль
    bool state = platform_button_read();

    // читаем часы
    uint64_t start_us = systime_us();

    switch (button_state)
    {
    // переходы по таблице; при переходе в «нажата»
    case BUTTON_STATE_OFF:
        if (state) //это (state == true)
        {
            last_us = start_us;
            button_state = BUTTON_STATE_OFF_TO_ON;
        }
        break;
    case BUTTON_STATE_ON:
        if (!state) //это (state == false)
           {
            last_us = start_us;
            button_state = BUTTON_STATE_ON_TO_OFF;
           }
        break;
    case BUTTON_STATE_ON_TO_OFF:
        if (!state && (start_us- last_us >= DEBOUNCE_MS))
             { button_state = BUTTON_STATE_OFF;}
        if (state)
            {button_state = BUTTON_STATE_ON;}
        break;
    case BUTTON_STATE_OFF_TO_ON:
        if (state && (start_us - last_us >= DEBOUNCE_MS))
        {   button_state = BUTTON_STATE_ON;
                 // увеличиваем счётчик и вызываем led_task_next_state()
            get_press_count++;
             if (press!=0)
                {press();}
        }
        if (!state)
            {button_state = BUTTON_STATE_OFF;}
        break;
    }  
}

bool button_task_is_pressed(void)
{
    return (button_state == BUTTON_STATE_ON);
}
uint32_t button_task_get_press_count(void)
{
    return get_press_count;
}
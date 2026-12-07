
// добавляем заголовочный файл функций работы с GPIO
#include "hardware/gpio.h"

#include "button-task/button-task.h"
#include "platform/platform.h"
#include "systime/systime.h"

typedef enum {
    BUTTON_STATE_OFF,
    BUTTON_STATE_ON,
    BUTTON_STATE_ON_TO_OFF,
    BUTTON_STATE_OFF_TO_ON,
} button_state_t; //перечисляемый тип. Даёт имена набору целых значений

static button_state_t button_state;
static uint64_t last_us;


//const uint BUTTON_PIN = 15;  // объявляем константу вывода светодиода
const uint DEBOUNCE_MS = 20*1000; //константа задержки

uint32_t get_press_count = 0;

/*
void button_task_init(void)
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);//`GPIO_IN`:микроконтроллер будет напряжение считывать, а не выдавать.
    gpio_pull_up(BUTTON_PIN); // `gpio_pull_up()` включает подтягивающий резистор, из-за которого отпущенная кнопка читается как `true`.
}
    */

void button_task_handle(void)
{
    // читаем уровень: нажатая кнопка замыкает вывод на землю и даёт ноль
    bool state = gpio_get(BUTTON_PIN);

    // читаем часы
    uint64_t start_us = systime_us();
    uint64_t spent_us = systime_us() - start_us;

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
            {button_state = BUTTON_STATE_ON;
                 // увеличиваем счётчик и вызываем led_task_next_state()
            get_press_count++;
            led_task_next_state();}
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
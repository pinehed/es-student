#include "button-task.h"

// добавляем заголовочный файл функций работы с GPIO
#include "hardware/gpio.h"

static led_state_t button_state;
static uint64_t last_us;

const uint BUTTON_PIN = 15;  // объявляем константу вывода светодиода
const uint DEBOUNCE_MS = 20; //константа задержки

gpio_init(BUTTON_PIN);
gpio_set_dir(BUTTON_PIN, GPIO_IN);//`GPIO_IN`:микроконтроллер будет напряжение считывать, а не выдавать.
gpio_pull_up(BUTTON_PIN); // `gpio_pull_up()` включает подтягивающий резистор, из-за которого отпущенная кнопка читается как `true`.


void button_task_handle(void)
{
    // читаем уровень: нажатая кнопка замыкает вывод на землю и даёт ноль
    bool state = gpio_get(BUTTON_PIN);
    // читаем часы
    uint64_t start_us = time_us_64();
    uint64_t spent_us = time_us_64() - start_us;

    switch (button_state)
    {
    // переходы по таблице; при переходе в «нажата»
    case BOTTON_STATE_OFF:
        if (state) //это (state == true)
        {
            last_us = start_us;
            button_state = BOTTON__STATE_ON_TO_OFF;
        }
        break;
    case BOTTON__STATE_ON:
        if (!state) //это (state == false)
           {
            last_us = start_us;
            button_state = BOTTON__STATE_ON;
           }
        break;
    case BOTTON__STATE_ON_TO_OFF:
        if (state && (now_us - last_us >= DEBOUNCE_MS))
             { button_state = BOTTON_STATE_OFF;}
        if (state)
            {button_state = BOTTON__STATE_ON;}
        break;
    case BOTTON__STATE_OFF_TO_ON:
        if (state && (now_us - last_us >= DEBOUNCE_MS))
             { button_state = BOTTON_STATE_ON;}
        if (state)
            {button_state = BOTTON__STATE_OFF;}
        break;
        }
}


if (now_us >= last_us + DEBOUNCE_MS) {
    last_us = now_us;
}
if (now_us - last_us >= DEBOUNCE_MS) {
    last_us = now_us;
}

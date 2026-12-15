#include "button-task/button-task.h"

#include "../platform/platform.h"
#include "systime/systime.h"
#include <stddef.h>

typedef enum {
    BUTTON_STATE_OFF,
    BUTTON_STATE_ON,
    BUTTON_STATE_ON_TO_OFF,
    BUTTON_STATE_OFF_TO_ON,
} button_state_t; //перечисляемый тип. Даёт имена набору целых значений

const uint32_t DEBOUNCE_MS = 20*1000; //константа задержки
const uint32_t LONG_MS = 1000*1000;

typedef struct {   
    button_state_t button_state;
    uint64_t last_us;
    uint64_t long_last_us; //долгое нажатие
    uint32_t get_press_count;
    button_task_callback_t press;
    button_task_callback_t long_press;//долгое нажатие
    platform_button_t button_platf;
} buttons_t; 

buttons_t buttons[BUTTON_N];


void button_task_init(uint32_t id,
                     button_task_callback_t on_press, 
                     button_task_callback_t on_long_press)
{   buttons[id].button_state= BUTTON_STATE_OFF;
    buttons[id].last_us= 0;
    buttons[id].long_last_us= 0;
    buttons[id].get_press_count= 0;
    buttons[id].press= on_press;
    buttons[id].long_press= on_long_press;
    switch(id)
    {
    case 0:
        buttons[id].button_platf = button1;
        break;
     case 1:
        buttons[id].button_platf = button2;
        break;
    }
}



void button_task_handle_IN(uint32_t id)
{
    // читаем уровень: нажатая кнопка замыкает вывод на землю и даёт ноль
    bool state = platform_button_read(buttons[id].button_platf);

    // читаем часы
    uint64_t start_us = systime_us();

    switch (buttons[id].button_state)
    {
    // переходы по таблице; при переходе в «нажата»
    case BUTTON_STATE_OFF:
        if (state) //это (state == true)
        {
            buttons[id].last_us = start_us;
            buttons[id].button_state = BUTTON_STATE_OFF_TO_ON;
        }
        break;
    case BUTTON_STATE_ON:
        if (!state) //это (state == false)
           {
            buttons[id].last_us = start_us;
            buttons[id].button_state = BUTTON_STATE_ON_TO_OFF;
           }
        else 
        {
            if (buttons[id].long_press != NULL)
            {
                if ((start_us-buttons[id].long_last_us >= LONG_MS)&& 
                    (buttons[id].long_last_us != 0))
                {
                    // увеличиваем счётчик и вызываем led_task_next_state()
                    buttons[id].get_press_count++;
                    buttons[id].long_press();
                    buttons[id].long_last_us = 0;
                }
            }
          
        }
        break;
    case BUTTON_STATE_ON_TO_OFF:
        if (!state && (start_us- buttons[id].last_us >= DEBOUNCE_MS))
        {   
            if (buttons[id].long_press != NULL)
            {
                 if ((buttons[id].long_last_us != 0))
                {
                    // увеличиваем счётчик и вызываем led_task_next_state()
                    buttons[id].get_press_count++;
                    buttons[id].long_last_us = 0;
                    if (buttons[id].press!=NULL )
                    {   buttons[id].press();}
                }

            }
            
            buttons[id].button_state = BUTTON_STATE_OFF;
        }
        if (state)
        {
            buttons[id].button_state = BUTTON_STATE_ON;
        }
        break;
    case BUTTON_STATE_OFF_TO_ON:
        if (state && (start_us - buttons[id].last_us >= DEBOUNCE_MS))
        {   buttons[id].button_state = BUTTON_STATE_ON;

            if (buttons[id].long_press != NULL)
            {
                buttons[id].long_last_us = buttons[id].last_us;
            }
            
            else   //кнопка без долгого нажатия
            {
                    // увеличиваем счётчик и вызываем led_task_next_state()
                buttons[id].get_press_count++;
                if (buttons[id].press!=NULL )
                    {buttons[id].press();}
            }

        }
        if (!state)
            {buttons[id].button_state = BUTTON_STATE_OFF;}
        break;
    }  
}

void button_task_handle(void)
{
    for (int i = 0; i < BUTTON_N; i++)
    {
        button_task_handle_IN(i);
    }
}

bool button_task_is_pressed(uint32_t id)
{
    return (buttons[id].button_state == BUTTON_STATE_ON);
}
uint32_t button_task_get_press_count(uint32_t id)
{
    return buttons[id].get_press_count;
}
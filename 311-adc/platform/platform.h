#pragma once

#include <stdbool.h>

// запускает стандартный ввод-вывод и настраивает выводы
void platform_init(void);

void platform_led_set(bool on);

bool platform_led_get(void);

#define BUTTON_N 2 //ввести ручками

typedef enum {
    button1 = 0,
    button2 = 1,
    
}  platform_button_t; 


// нажата ли кнопка сейчас, без подавления дребезга
bool platform_button_read(platform_button_t buttonN);

float platform_voltage_read(void);
float platform_temp_read(void);
//volatile double T; //?
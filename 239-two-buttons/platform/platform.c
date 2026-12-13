#include "platform.h"
// добавляем заголовочный файл функций работы с GPIO
#include "hardware/gpio.h"

// 1.запускает стандартный ввод-вывод и настраивает выводы

const uint BUTTON_PIN = 15;  // объявляем константу вывода светодиода
const uint BUTTON2_PIN = 14;
const uint LED_PIN = PICO_DEFAULT_LED_PIN; //15

void platform_init(void)
{
    // инициализируем пин светодиода и настраиваем его на выход
    gpio_init(LED_PIN); //Инициализируем. Но не обязательно всё иниц. из того,что есть на плате
    gpio_set_dir(LED_PIN, GPIO_OUT);//25 пин работает на выход  (аут): подает ток - светодиол мигает
    platform_led_set(false);


    //КНОПКА
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);//`GPIO_IN`:микроконтроллер будет напряжение считывать, а не выдавать.
    gpio_pull_up(BUTTON_PIN); // `gpio_pull_up()` включает подтягивающий резистор, из-за которого отпущенная кнопка читается как `true`.
    
    gpio_init(BUTTON2_PIN);
    gpio_set_dir(BUTTON2_PIN, GPIO_IN);
    gpio_pull_up(BUTTON2_PIN);
}

void platform_led_set(bool on)
{
    gpio_put(LED_PIN, on);
}

bool platform_led_get(void)
{
    return gpio_get(LED_PIN);
}



// 2.нажата ли кнопка сейчас, без подавления дребезга
bool platform_button_read(platform_button_t buttonN)
{  
    switch (led_state) 
    {
    case button1:
        return gpio_get(BUTTON1_PIN);
    case button2:
       return gpio_get(BUTTON2_PIN);
    }
    return false; //если кнопку не нашли
}
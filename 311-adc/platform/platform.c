#include "platform.h"
// добавляем заголовочный файл функций работы с GPIO
#include "hardware/gpio.h"
#include "hardware/adc.h" //АЦП

// 1.запускает стандартный ввод-вывод и настраивает выводы

const uint BUTTON_PIN = 15;  // объявляем константу вывода светодиода
const uint BUTTON2_PIN = 19;
const uint LED_PIN = PICO_DEFAULT_LED_PIN; //15

// вход АЦП: вывод GP26, канал 0
#define ADC_PIN 26
#define ADC_CHANNEL 0

// опорное напряжение АЦП на плате Pico и число уровней 12-разрядного кода
#define ADC_VREF_V 3.3f
#define ADC_LEVELS 4096

// встроенный датчик температуры — канал 4
#define ADC_TEMP_CHANNEL 4
//volatile double U; //?
//volatile double T; //?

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

    //запуск АЦП
    adc_init(); //  АЦП: сбрасывает модуль и включает его.
    adc_gpio_init(ADC_PIN); //АЦП: отдаёт вывод аналоговому входу. Она отключает у вывода цифровую часть и подтяжки, которые иначе исказили бы напряжение
    
    // в platform_init(): включить питание датчика температуры
    adc_set_temp_sensor_enabled(true);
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
    switch (buttonN) 
    {
    case button1:
        return gpio_get(BUTTON_PIN);
    case button2:
       return gpio_get(BUTTON2_PIN);
    }
    return false; //если кнопку не нашли
}

float platform_voltage_read(void)
{
    adc_select_input(ADC_CHANNEL); //выбирает канал
    return adc_read() * ADC_VREF_V / ADC_LEVELS; // запускает преобразование, ждёт его конца и возвращает 12-разрядный код от 0 до 4095
}


// температура кристалла по встроенному датчику, градусы Цельсия
float platform_temp_read(void)
 {
    // выбрать канал датчика
    adc_select_input(ADC_TEMP_CHANNEL);
    // снять отсчёт и перевести код в вольты, как в platform_voltage_read()
    float U = adc_read() * ADC_VREF_V / ADC_LEVELS;
    // перевести вольты в градусы по формуле шага 1
    //27-(adc_read()-0.706)/0.001721;
    return (27-(U-0.706)/0.001721);
 }
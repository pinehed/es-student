#include "led-task.h"

#include "pico/stdlib.h"

// Состояние задачи: внутреннее связывание, только для этого файла
static led_state_t led_state;
static uint64_t half_period_us;
static uint64_t last_toggle_us;

// Вспомогательная функция: из других файлов её не вызвать
static void led_set(bool on)
{
    gpio_put(PICO_DEFAULT_LED_PIN, on);
}

bool led_task_set_period_ms(uint32_t period_ms)
{
    // С нулевым полупериодом светодиод переключался бы
    // на каждой итерации: такой период не принимается
    if (period_ms == 0) {
        return false;
    }

    half_period_us = (uint64_t)period_ms * 1000 / 2;
    return true;
}

uint32_t led_task_get_period_ms(void)
{
    return (half_period_us* 2 / 1000) ;
}


//Проверка периода  - НАДО? СЮДА ЛИ?
bool period_elapsed(uint64_t *last_us, uint64_t period_us)
{
    uint64_t now_us = time_us_64();

    if (now_us - *last_us < period_us) {
        return false;
    }

    // Следующее срабатывание отсчитывается от прошлого, а не от «сейчас»
    *last_us += period_us;

    // Отстали больше чем на период: не догонять, а начать отсчёт заново
    if (now_us - *last_us >= period_us) {
        *last_us = now_us;
    }

    return true;
}


void led_task_init(void)
{
    // 1 настраиваем вывод светодиода, период 1000 мс, состояние «мигает»
    gpio_init(PICO_DEFAULT_LED_PIN); //Инициализируем. Но не обязательно всё иниц. из того,что есть на плате
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);//25 пин работает на выход  (аут): подает ток - светодиол мигает
    led_task_set_period_ms(1000);
    led_state = LED_STATE_BLINK;
}
    



void led_task_set_state(led_state_t state) 
{
    //2-1 запоминаем состояние и выполняем действие при входе:
    // 2 -2 «выключен» — гасим, «горит» — зажигаем, «мигает» — первое переключение сразу
  led_state = state;

    // Действие при входе: выполняется один раз, в момент перехода
    switch (led_state) {
    case LED_STATE_OFF:
        gpio_put(PICO_DEFAULT_LED_PIN, false);
        break;
    case LED_STATE_ON:
        gpio_put(PICO_DEFAULT_LED_PIN, true);
        break;
    case LED_STATE_BLINK:
        // Первое переключение — на ближайшей итерации
        last_toggle_us = 0;
        break;
    }
}

void led_task_handle(void)
{
    switch (led_state)
    {
    // 3 -1  «выключен» и «горит» — ничего не делаем, светодиод установлен при входе
    // «3 - 2 мигает» — каждые полпериода переключаем светодиод
    case LED_STATE_OFF:
    case LED_STATE_ON:
        // Светодиод установлен при входе в состояние, делать нечего
        break;
    case LED_STATE_BLINK:
        if (period_elapsed(&last_toggle_us, half_period_us)) {
            gpio_put(PICO_DEFAULT_LED_PIN, !gpio_get(PICO_DEFAULT_LED_PIN));
        }
        break;

    }
}

void print_led_state(void)
{    
    const char *state_on = "on";    
    const char *state_off = "off";    
    const char *state_blink = "blink";
    const char *state_curr;    

    switch (led_state)
    {
    case LED_STATE_OFF:
        state_curr = state_off;
        break;
    case LED_STATE_ON:
      state_curr = state_on;
        break;
    case LED_STATE_BLINK:
      state_curr = state_blink;
        break;
    }
    printf("led: %s, period %lu ms\n", state_curr, led_task_get_period_ms());
}

void led_task_next_state(void)
{
    switch (led_state) 
    {
    case LED_STATE_OFF:
        led_task_set_state(LED_STATE_ON);
        break;
    case LED_STATE_ON:
        led_task_set_state(LED_STATE_BLINK);
        break;
    case LED_STATE_BLINK:
        // Первое переключение — на ближайшей итерации
        led_task_set_state(LED_STATE_OFF);
        break;
    }
}
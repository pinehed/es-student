// device.c

#include "systime/systime.h"

//Проверка периода  - НАДО? СЮДА ЛИ?
bool systime_period_elapsed(uint64_t *last_us, uint64_t period_us)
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


//Функция, печатает показание счёта в миллисекундах. 
void uptime(void)
{
    printf("uptime: %llu ms\n", time_us_64() / 1000);
}
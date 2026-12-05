
#pragma once

#include <stdbool.h>
#include <stdint.h>

uint64_t systime_us(void);
uint64_t systime_ms(void);
bool systime_period_elapsed(uint64_t *last_us, uint64_t period_us);


extern uint64_t time_us_64(); ////time_us_64() - Монотонное время прибора ведёт таймер. Он прибавляет единицу раз в микросекунду, начиная с момента сброса. 
static void uptime(void);
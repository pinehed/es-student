#pragma once

#include "pico/types.h"

/*
void profiling_init(void); // запоминает начальное показание часов
void profiling_iteration(void);//вызывается в начале каждой итерации и учитывает прошлую. 
//три функции отдают результат и сбрасывают максимум:
float profiling_avg_us(void);
uint32_t profiling_max_us(void);
void profiling_reset_max(void);
*/


typedef struct {   //Результат profiling_result_t хранит имя, число замеров, среднее и максимум в микросекундах.
    char name[10];
    uint32_t nn;
    uint32_t sr;
    uint32_t max;

    uint32_t previous_us; 
    uint32_t max_us;
    uint32_t avg_sum; //сумма замеров одного секундомера переполнится  через 71 минуту.

} profiling_result_t; 

#define PROFILING_N = 5;

void profiling_stopwatch_init(uint32_t id, const char *name);

void profiling_start(uint32_t id);
void profiling_stop(uint32_t id);

// false — секундомер с таким номером не заведён
bool profiling_get(uint32_t id, profiling_result_t *result);
void profiling_reset(void);




typedef enum {
    STOPWATCH_LOOP = 0,
    STOPWATCH_COMMAND,
    STOPWATCH_LED,
    STOPWATCH_BUTTON,
    STOPWATCH_PI
} profiling_n_t; //перечисляемый тип. Даёт имена набору целых значений

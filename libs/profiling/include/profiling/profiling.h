#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {   //Результат profiling_result_t хранит имя, число замеров, среднее и максимум в микросекундах.
    char name[10];
    uint32_t nn;
    float sr;
    uint32_t max;

    uint32_t previous_us; 
    uint64_t avg_sum; //сумма замеров одного секундомера переполнится  через 71 минуту.
    bool on_or_off;
    bool started;
} profiling_result_t; 

#define PROFILING_N 5

void profiling_stopwatch_init(uint32_t id, const char *name);

void profiling_start(uint32_t id);
void profiling_stop(uint32_t id);

// false — секундомер с таким номером не заведён
bool profiling_get(uint32_t id, profiling_result_t *result);
void profiling_reset(void);



// по умолчанию профилирование включено
#ifndef PROFILING_ENABLED
#define PROFILING_ENABLED 1
#endif

#if PROFILING_ENABLED
void profiling_start(uint32_t id);
void profiling_stop(uint32_t id);
#else
// профилирование выключено: вызовы ничего не делают
#define profiling_start(id) ((void)0)
#define profiling_stop(id) ((void)0)
#endif


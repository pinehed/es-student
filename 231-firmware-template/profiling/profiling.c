#include "profiling.h" 
#include "pico/stdlib.h"



// ближайшая степень двойки 2^19 = 524 288, среднее помнит около секунды
#define AVG_SHIFT 19




void profiling_init(void) 
{
    previous_us = time_us_32();
}


void profiling_iteration(void)
{
    uint32_t now_us = time_us_32();
    uint32_t iteration_us = now_us - previous_us;
    previous_us = now_us;

    if (iteration_us > max_us)
    {
        max_us = iteration_us;
    }

    // обновление среднего — шаг 3
        avg_sum = avg_sum - (avg_sum >> AVG_SHIFT) + ((uint64_t)iteration_us << FRACTION_SHIFT);  //экспоненциальное среднее
}

  // итерация около 2 мкс, за секунду их около 500 000;

//Среднее в микросекундах:
float profiling_avg_us(void)
{ 
    return (float)(avg_sum >> AVG_SHIFT) / (1 << FRACTION_SHIFT);
}

//profiling_max_us() возвращает max_us, а profiling_reset_max() обнуляет его.
uint32_t profiling_max_us(void)
{
    return (max_us);
}

void  profiling_reset_max(void)
{
    max_us = 0;
}



_________________________________________________
// замер в 1/256 долях микросекунды, чтобы среднее не теряло дробную часть
#define FRACTION_SHIFT 8

profiling_result_t stopwatch[PROFILING_N];


void profiling_stopwatch_init(uint32_t id, const char *name)
{   strncpy(stopwatch[id].name, name, sizeof(stopwatch[id].name) - 1);
    stopwatch[id].nn = 0;
    stopwatch[id].previous_us =0;
    stopwatch[id].sr= 0;
    stopwatch[id].max= 0;

    stopwatch[id].max_us= 0;
    stopwatch[id].avg_sum= 0;

}

void profiling_start(uint32_t id)
{
    stopwatch[id].previous_us = time_us_32();
}

void profiling_stop(uint32_t id)
{   stopwatch[id].nn ++;
    uint32_t now_us = time_us_32();
    uint32_t iteration_us = now_us - stopwatch[id].previous_us;

    if (iteration_us >stopwatch[id].max_us)
    {
        stopwatch[id].max_us = iteration_us;
    }
    // обновление среднего — шаг 3
    stopwatch[id].avg_sum = stopwatch[id].avg_sum + ((uint64_t)iteration_us << FRACTION_SHIFT);
    stopwatch[id].sr = ((float)stopwatch[id].avg_sum)/stopwatch[id].nn;

}

// false — секундомер с таким номером не заведён
bool profiling_get(uint32_t id, profiling_result_t *result)
{
    memcpy(result, &stopwatch[id],sizeof(*result))
}

void profiling_reset(void)
{   for(uint32_t id = 0; id < PROFILING_N; id++)
    {
        stopwatch[id].nn = 0;
        stopwatch[id].previous_us =0;
        stopwatch[id].sr= 0;
        stopwatch[id].max= 0;

        stopwatch[id].max_us= 0;
        stopwatch[id].avg_sum= 0;
    }
}


typedef enum {
    STOPWATCH_LOOP,
    STOPWATCH_COMMAND,
    STOPWATCH_LED,
    STOPWATCH_BUTTON,
    STOPWATCH_PI
} profiling_n_t; //перечисляемый тип. Даёт имена набору целых значений

#pragma once

#include <stdbool.h>
#include <stdint.h>

void pi_task_start(int n, uint32_t *pi_terms);
void pi_task_handle(void);


typedef enum {
    PI_STATE_NOT_STARTED,
    PI_STATE_RUNNING,
    PI_STATE_READY,
} pi_state_t; //перечисляемый тип. Даёт имена набору целых значений

pi_state_t pi_task_get_result(double *result, uint32_t *pi_time);

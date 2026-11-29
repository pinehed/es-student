#pragma once

void pi_task_start(int n);
bool pi_task_get_result(double *result);
void pi_task_handle(void);


typedef enum {
    PI_STATE_NOT_STARTED,
    PI_STATE_RUNNING,
    Pi_STATE_READY,
} pi_state_t; //перечисляемый тип. Даёт имена набору целых значений

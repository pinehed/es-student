#pragma once

typedef enum {
    BUTTON_STATE_OFF,
    BUTTON_STATE_ON,
    BUTTON_STATE_ON_TO_OFF,
    BUTTON_STATE_OFF_TO_ON,
} button_state_t; //перечисляемый тип. Даёт имена набору целых значений


void button_task_handle(void)


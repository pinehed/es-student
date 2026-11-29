#include "pi-task.h"

#define PI_TERMS_PER_CALL 100

// Состояние расчёта: должно пережить возврат из обработчика
bool pi_running = false;
bool pi_ready = false;
static uint32_t pi_k;
static uint32_t pi_n;
static double pi_sum;
static double pi_sign;
static double pi_result;

void pi_task_start(int n)
{
    pi_n = n;
    pi_k = 0;
    pi_sum = 0.0;
    pi_sign = 1.0;
    pi_ready = false;
    pi_running = true;
}

void pi_task_handle(void)
{
    if (!pi_running) {
        return;
    }

    // Очередная порция членов ряда, но не дальше последнего
    int end = pi_k + PI_TERMS_PER_CALL;
    if (end > pi_n) {
        end = pi_n;
    }
    for (; pi_k < end; pi_k++) {
        pi_sum += pi_sign / (2.0 * pi_k + 1.0);
        pi_sign = -pi_sign;
    }

    if (pi_k == pi_n) {
        pi_result = 4.0 * pi_sum;
        pi_running = false;
        pi_ready = true;
    }
}

// Готов ли результат: если да, записать его по указателю
bool pi_task_get_result(double *result)
{
    if (!pi_ready) {
        return false;
    }
    *result = pi_result;
    return true;
}





double pi;

// Ответить значением или сообщить, что расчёт ещё идёт
if (pi_task_get_result(&pi)) {
    printf("pi = %f\n", pi);
} else {
    printf("busy\n");
}
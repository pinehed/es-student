#include "pi-task/pi-task.h"
#include "systime/systime.h"



#define PI_TERMS_PER_CALL 100

// Состояние расчёта: должно пережить возврат из обработчика
//bool pi_running = false;
//bool pi_ready = false;
pi_state_t pi_state = PI_STATE_NOT_STARTED;

static uint32_t pi_k;
static uint32_t pi_n;
static double pi_sum;
static double pi_sign;
static double pi_result;
static uint32_t pi_time_start;
static uint32_t pi_time_end;


void pi_task_start(int n, uint32_t *pi_terms)
{
    pi_n = n*1000;
    pi_k = 0;
    pi_sum = 0.0;
    pi_sign = 1.0;
    //pi_ready = false;
    //pi_running = true;
    pi_state = PI_STATE_RUNNING;
    pi_time_start = systime_us();
    if(pi_terms != 0) 
    {
        *pi_terms = pi_n;
    }
}

void pi_task_handle(void)
{
    switch (pi_state)
    {
    case PI_STATE_NOT_STARTED:
        break;
    case PI_STATE_RUNNING:
        {  
            int end = pi_k + PI_TERMS_PER_CALL;
            if (end > pi_n) {
                end = pi_n;}
            for (; pi_k < end; pi_k++) {
                pi_sum += pi_sign / (2.0 * pi_k + 1.0);
                pi_sign = -pi_sign;}

            if (pi_k == pi_n) {
                pi_result = 4.0 * pi_sum;
                pi_state = PI_STATE_READY;
                pi_time_end = systime_us();
            }
        }
        break;
    case PI_STATE_READY:
        break;
    }
}


// Готов ли результат: если да, записать его по указателю
pi_state_t pi_task_get_result(double *result, uint32_t *pi_time)
{ 
    if (pi_state != PI_STATE_READY) {
        return pi_state;
    }
    if(result != 0)   //указатель, которому можно присвоить значение для cmd_pi_start
    {
        *result = pi_result;
    }
    if(pi_time != 0) 
    {
        *pi_time = (pi_time_end - pi_time_start)/1000;
    }
    return pi_state;
}




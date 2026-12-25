#include "api/api.h" //?
#include "api/api-commands.h"

#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include "device/device.h"
#include "profiling/profiling.h" 
#include "stdio-text-protocol/stdio-text-protocol.h"
#include "systime/systime.h"
#include <stdio.h>
#include "../../firmware.h"
#include "../platform/platform.h"



static void cmd_info(const command_t *command)
{       
    device_info_t info;
    device_get_info(&info);

    // печатаем пять строк паспорта
    printf("name: %s\n", FIRMWARE_NAME);
    printf("version: %s\n",FIRMWARE_VERSION);
    printf("project: %s\n", FIRMWARE_PROJECT);
    printf("repo: %s\n", FIRMWARE_REPO );
    printf("board: %s\n", info.board);
    printf("serial: %s\n", info.serial);
    printf("chip: manufacturer 0x%03lx, part 0x%04lx, revision %lu\n", info.manufacturer, info.part, info.revision);
    printf("pico-sdk: %s\n", info.pico_sdk);

}


void print_led_state(void)
{    
    const char *state_on = "on";    
    const char *state_off = "off";    
    const char *state_blink = "blink";
    const char *state_curr = state_off;    

    switch (led_task_get_state())
    {
    case LED_STATE_OFF:
        state_curr = state_off;
        break;
    case LED_STATE_ON:
      state_curr = state_on;
        break;
    case LED_STATE_BLINK:
      state_curr = state_blink;
        break;
    }
    printf("led: %s, period %lu ms\n", state_curr, led_task_get_period_ms());
}

static void cmd_led_period(const command_t *command)
{
    uint32_t period_ms;

    if (command->argc != 1 || !aaa_parse_u32(command->argv[0], &period_ms))
    {
        printf("error: usage led_period <period_ms>\n");
        return;
    }

    // годится ли такой период, решает задача светодиода
    if (!led_task_set_period_ms(period_ms))
    {
        printf("error: period_ms must be greater than 0\n");
        return;
    }

    // ответ: состояние и период светодиода
    print_led_state();
}


//	переводят светодиод в состояние «горит», «выключен», «мигает» соответственно
static void cmd_led_enable(const command_t *command)
{
    led_task_set_state(LED_STATE_ON);
    // ответ: состояние и период светодиода
    print_led_state();
}
static void cmd_led_disable(const command_t *command)
{
    led_task_set_state(LED_STATE_OFF);
    // ответ: состояние и период светодиода
    print_led_state();
}
static void cmd_led_blink(const command_t *command)
{
    led_task_set_state(LED_STATE_BLINK);
    // ответ: состояние и период светодиода
    print_led_state();
}

static void cmd_button (const command_t *command)
{   
    printf("button 1: %s, presses %lu\n",
        (button_task_is_pressed(0) ?  "pressed" : "released"),
        button_task_get_press_count(0));
     printf("button 2: %s, presses %lu\n",
        (button_task_is_pressed(1) ?  "pressed" : "released"),
        button_task_get_press_count(1));
}


//число пи методом Лейбница
// прикидка: за член ряда 4 операции с double, 175 + 110 + 190 + 110 = 585 тактов;
// 1 000 000 членов по 585 тактов при 125 МГц — около 4,7 с
const uint32_t CALC_PI_TERMS = 1000000;

static void cmd_pi_start(const command_t *command)
{
    uint32_t terms;

    if (pi_task_get_result(0,0) == PI_STATE_RUNNING)
    {
        printf("error: pi is busy\n");
        return;
    }

    if (command->argc ==0)
    {
        terms = CALC_PI_TERMS;
    }
    else if (command->argc > 1 || !aaa_parse_u32(command->argv[0], &terms))
    {
        printf("error: usage pi_start [<terms>] \n");
        return;
    }

            // годится ли такой период, решает задача светодиода
    if (terms == 0)
    {
        printf("error: terms must be greater than 0\n");
        return;
    }


    pi_task_start(terms);

    printf("pi: started, %lu terms\n", terms);

}


static void cmd_pi(const command_t *command)
{   double pi;
    uint32_t pi_time;
    switch (pi_task_get_result(&pi, &pi_time))
    {
    case PI_STATE_NOT_STARTED:
        printf("pi: not started\n");
        break;
    case PI_STATE_RUNNING:
        printf("pi: running\n");
        break;
    case PI_STATE_READY:
        printf("pi: %.15f in %ld ms\n", //для большей точности не  %f 
        pi, pi_time);
        break;
    };
}


// выводит все заведённые секундомеры,
static void cmd_profiling(const command_t *command)
{
    #if PROFILING_ENABLED
    for(uint32_t id = 0; id < PROFILING_N; id++)
    { 
        profiling_result_t result;
        if  (profiling_get(id, &result))
        {
            printf("%-10s count %-10ld mean %.2f us  max %ld us\n",
                result.name,
                result.nn,
                result.sr,
                result.max);
        }
    }
    #else
        printf ("profiling is disabled in this build\n");
    #endif
}

//сброс секундомеров
static void cmd_profiling_reset(const command_t *command)
{  
    printf ("profiling reset\n");
    profiling_reset();
}


//Функция, печатает показание счёта в миллисекундах. 
static void uptime(void)
{
    printf("uptime: %llu ms\n", systime_ms());
}

static void cmd_uptime(const command_t *command)
{
    // 2_1_5 чтение по адресу
    uptime(); 
}

// напряжение на GP26 у platform, ответ voltage: <напряжение> V
static void cmd_get_voltage(const command_t *command)
{
    printf("voltage: %.3f V\n",platform_voltage_read());
}

// температура у platform, ответ temp: <температура> C
static void cmd_get_temp(const command_t *command)
{
    printf("temp:: %.1f C\n",platform_temp_read());
}


const api_command_t api_commands[] = {
    { "info", "device passport", cmd_info },
    { "led_enable", "led_enable",cmd_led_enable},
    { "led_disable", "led_disable",cmd_led_disable},
    { "led_blink", "led_blink",cmd_led_blink},
    { "led_period", "led_period",cmd_led_period},
    { "button", "button",cmd_button},
    { "pi_start",  "pi_start",cmd_pi_start},
    { "pi",  "pi",cmd_pi},
    { "profiling",  "profiling",cmd_profiling},
    { "profiling_reset",  "profiling_reset",cmd_profiling_reset},
    { "uptime",  "uptime",cmd_uptime},
    { "get_voltage", "voltage on GP26, ADC input 0", cmd_get_voltage },
    { "get_temp", "chip temperature, degrees Celsius", cmd_get_temp },
    
};


//command_count  - cчитаем длину 
const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);
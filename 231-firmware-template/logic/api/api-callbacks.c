#include "api/api.h" //?
#include "api/api-commands.h"



// обработчик команды: получает имя и аргументы
typedef void (*api_callback_t)(const command_t *command);

// команда прибора: имя, справка для help и обработчик
typedef struct
{
    const char *name;
    const char *help;
    api_callback_t callback;
} api_command_t;


static void cmd_info(const command_t *command)
{       
    device_info_t info;
    device_get_info(&info);

    // печатаем пять строк паспорта
    printf("name: %s\n", info.name);
    printf("version: %s\n",info.version);
    printf("project: %s\n", info.project);
    printf("repo: %s\n", info.repo);
    printf("board: %s\n", info.board);
    printf("serial: %s\n", info.serial);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n", info.manufacturer, info.part, info.revision);
    printf("pico-sdk: %s\n", info.pico_sdk);

}


//Массив - таблица команд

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
    printf("button: %s, presses %d\n",
        (button_task_is_pressed() ?  "pressed" : "released"),
        button_task_get_press_count());
}


//число пи методом Лейбница
// прикидка: за член ряда 4 операции с double, 175 + 110 + 190 + 110 = 585 тактов;
// 1 000 000 членов по 585 тактов при 125 МГц — около 4,7 с
const uint CALC_PI_TERMS = 1000000;
volatile double pi_result;//обращения через volatile компилятор не выбрасывает и не переставляет друг относительно друга. Без этого слова компилятор вправе перенести расчёт за второе чтение часов. Результат от этого не изменится, но замер измерит пустое место.

static void cmd_pi_start(const command_t *command)
{
    uint32_t terms;

    if (command->argc != 1 || !aaa_parse_u32(command->argv[0], &terms))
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

    if (pi_task_get_result(NULL) == PI_STATE_RUNNING)
    {
        printf("pi is busy\n");
        return;
    }

    pi_task_start(terms);
    printf("pi: started,  %d terms \n",
        terms);
}


static void cmd_pi(const command_t *command)
{   double pi;
    switch (pi_task_get_result(&pi))
    {
    case PI_STATE_NOT_STARTED:
        printf("pi: not started\n");
        break;
    case PI_STATE_RUNNING:
        printf("pi: running\n");
        break;
    case PI_STATE_READY:
        printf("pi: %.21f in ms\n", //для большей точности не  %f 
        pi);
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
            printf("%10s count %10d mean %.2f us  max %d us\n",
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
    profiling_reset();
}


//Функция, печатает показание счёта в миллисекундах. 
static void uptime(void)
{
    printf("uptime: %llu ms\n", systime_ms());
}

static void cmd_uptime(void)
{
    // 2_1_5 чтение по адресу
    uptime(); 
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
    
};


//command_count  - cчитаем длину 
const uint api_command_count = sizeof(commands) / sizeof(commands[0]);
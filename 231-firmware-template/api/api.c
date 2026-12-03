
#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "api.h"
#include "stdio-text-protocol.h"
#include "led-task.h"
#include "pi-task.h"
#include "device.h"

//Разбор числового аргумента = т2.3.8
// Число без знака из десятичной записи. false — в записи не только цифры
// или число не помещается в uint32_t.

static bool aaa_parse_u32(const char *text, uint32_t *value)
{
    // strtoul приняла бы и знак: из "-1" получилось бы 4294967295
    if (!isdigit((unsigned char)text[0]))
    {
        return false;
    }
    char *end;
    errno = 0;
    unsigned long number = strtoul(text, &end, 10);
    // после числа остались символы или число не поместилось
    if (*end != '\0' || errno == ERANGE || number > UINT32_MAX)
    {
        return false;
    }
    *value = (uint32_t)number;
    return true;
}



// обработчик команды: получает имя и аргументы
typedef void (*api_callback_t)(const command_t *command);

// команда прибора: имя, справка для help и обработчик
typedef struct
{
    const char *name;
    const char *help;
    api_callback_t callback;
} api_command_t;


void cmd_info(const command_t *command)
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

extern uint64_t time_us_64();
//Функция, печатает показание счёта в миллисекундах. 
//time_us_64() - Монотонное время прибора ведёт таймер. Он прибавляет единицу раз в микросекунду, начиная с момента сброса. 
static void uptime(void)
{
    printf("uptime: %llu ms\n", time_us_64() / 1000);
}
void cmd_uptime(const command_t *command)
{
    // 2_1_5 чтение по адресу
   uptime(); 
}


void cmd_main_time_exec(const command_t *command)
{ //печатает среднее и максимум 
   printf("iteration avg %.2f us, max %u us\n", profiling_avg_us(), (unsigned)profiling_max_us());
}

void cmd_main_time_reset(const command_t *command)
{ 
   profiling_reset_max();
   printf("max reset\n");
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
{  for(uint32_t id = 0; id < PROFILING_N; id++)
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
}

//сброс секундомеров
static void cmd_profiling_reset(const command_t *command)
{  
    profiling_reset();
}




const api_command_t commands[] = {
    { "info", "device passport", cmd_info },
    { "uptime", "uptime", cmd_uptime},
    { "main_time_reset", "main_time_reset", cmd_main_time_reset},
    { "main_time_exec", "main_time_exec",cmd_main_time_exec },
    { "led_enable", "led_enable",cmd_led_enable},
    { "led_disable", "led_disable",cmd_led_disable},
    { "led_blink", "led_blink",cmd_led_blink},
    { "led_period", "led_period",cmd_led_period},
    { "button", "button",cmd_button},
    { "pi_start",  "pi_start",cmd_pi_start},
    { "pi",  "pi",cmd_pi},
    { "profiling",  "profiling",cmd_profiling},
    { "profiling_reset",  "profiling_reset",cmd_profiling_reset},
    
};



//command_count  - cчитаем длину 
const uint command_count = sizeof(commands) / sizeof(commands[0]);

//функция для help в api_handle
void api_handle_help (void)
{
    printf("%-15s %s\n","help", "list of commands");
    for (uint i = 0; i < command_count; i++)
    {
         printf("%-15s %s\n",commands[i].name, commands[i].help);
    }
}

void api_handle(const command_t *command)
{// 1 Команду с пометкой truncated она не выполняет и отвечает error: command longer than 63 characters or 4 arguments.
    if (command->truncated)
    {
        printf ("error: command longer than 63 characters or 4 arguments");
        return; //// return - выполнить и выкинуть из всего цикла api_handle.
    }

     // 2 Команду help она выполняет сама. Печатает строку о себе, а за ней имена и справку всех команд таблицы.
    if (strcmp(command->name, "help") == 0)
    {
         api_handle_help();
         return;
    }
 
// 3  -1 Если имя есть в таблице, вызывает его обработчик.
    for (uint i = 0; i < command_count; i++)
    {
        if (strcmp(command->name, commands[i].name) == 0)
        {
            if (commands[i].callback != NULL) //важно! Что бы не было: ядро передаст управление в начало Boot ROM (адрес )
            {
                commands[i].callback(command);//- вызов по указателю: скобки после указателя означают «передать управление по этому адресу». 
            }

            return;
        }
    }
//3 -2  Если имени в таблице нет, отвечает error: unknown command '<имя>', try help.
// return - выкидывали из всего цикла api_handle.  Если не выкинуло, то дошли сюда
   printf ("error: unknown command '%s', try help\n", command->name);
    
}









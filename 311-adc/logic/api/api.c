
#include "api.h" 
#include "api-commands.h"

#include "led-task/led-task.h"
#include "pi-task/pi-task.h"
#include "device/device.h"
#include "profiling/profiling.h" 
#include "stdio-text-protocol/stdio-text-protocol.h"
#include "systime/systime.h"
//#include "../firmware.h"

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>

//Разбор числового аргумента = т2.3.8
// Число без знака из десятичной записи. false — в записи не только цифры
// или число не помещается в uint32_t.

bool aaa_parse_u32(const char *text, uint32_t *value)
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


//функция для help в api_handle
void api_handle_help (void)
{
    printf("%-15s %s\n","help", "list of commands");
    for (uint32_t i = 0; i <api_command_count; i++)
    {
         printf("%-15s %s\n",api_commands[i].name, api_commands[i].help);
    }
}

void api_handle(const command_t *command)
{// 1 Команду с пометкой truncated она не выполняет и отвечает error: command longer than 63 characters or 4 arguments.
    if (command->truncated)
    {
        printf ("error: command longer than 63 characters or 4 arguments\n");
        return; //// return - выполнить и выкинуть из всего цикла api_handle.
    }

     // 2 Команду help она выполняет сама. Печатает строку о себе, а за ней имена и справку всех команд таблицы.
    if (strcmp(command->name, "help") == 0)
    {
         api_handle_help();
         return;
    }
 
// 3  -1 Если имя есть в таблице, вызывает его обработчик.
    for (uint32_t i = 0; i < api_command_count; i++)
    {
        if (strcmp(command->name, api_commands[i].name) == 0)
        {
            if (api_commands[i].callback != NULL) //важно! Что бы не было: ядро передаст управление в начало Boot ROM (адрес )
            {
                api_commands[i].callback(command);//- вызов по указателю: скобки после указателя означают «передать управление по этому адресу». 
            }

            return;
        }
    }
//3 -2  Если имени в таблице нет, отвечает error: unknown command '<имя>', try help.
// return - выкидывали из всего цикла api_handle.  Если не выкинуло, то дошли сюда
   printf ("error: unknown command '%s', try help\n", command->name);
    
}









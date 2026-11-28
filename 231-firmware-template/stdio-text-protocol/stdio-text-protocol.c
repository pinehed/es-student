#include "stdio-text-protocol.h"
#include "pico/stdlib.h"

#include <stdio.h>
#include <string.h>


//буфер строки
#define LINE_SIZE 32
char line[LINE_SIZE];
uint line_length = 0;
bool over = false; //флаг переполнено строка

command_t current_stdio_text_protocol_handle; //команда, на которую ссылается указатель

char name[LINE_SIZE];

char argv[STDIO_TEXT_PROTOCOL_MAX_ARGS][LINE_SIZE];


void stdio_text_protocol_init(void)  //можно сделать пустую функцию. Прсто {}
{   /* 
    line_length = 0;
    memset(&name[0], 0, LINE_SIZE*sizeof(char)); //заполняет символами  или числами
   current_stdio_text_protocol_handle.name = &name[0];
   current_stdio_text_protocol_handle.argc = 0;
    int i;
    for (i =0; i<STDIO_TEXT_PROTOCOL_MAX_ARGS;i++)
    {
        memset(&argv[i][0], 0, LINE_SIZE*sizeof(char));
        current_stdio_text_protocol_handle.argv[i]=&argv[i][0];
    }
    current_stdio_text_protocol_handle.truncated = false;*/
}


const command_t *stdio_text_protocol_handle(void)
{


    // 1 читаем символ без ожидания; нет символа — возвращаем NULL
    // ~ getchar_timeout_us(0)
    int symbol = getchar_timeout_us(0);
    if (symbol== PICO_ERROR_TIMEOUT) 
    {
        return NULL;
    }

    // 2  конец строки: пустую строку пропускаем, иначе переводим строку в терминале,

    if (symbol == '\r' || symbol == '\n') //	пара CR LF допустима: второй символ даёт пустой кадр, который не обрабатывается
    {
        if (line_length == 0)
        {
           return NULL; 
        }
       // уже line_length > 0
        putchar('\r'); // добавляет СR  - переводим строку в терминале
        putchar('\n'); // добавляет LF -переводим строку в терминале-  завершает приём кадра	CR LF по ТЗ.
        line[line_length] = '\0'; // добавили 0 в конце строки
    
        // 3 делим строку на слова и возвращаем команду
        // команда, принятая из одной строки
        current_stdio_text_protocol_handle.name = &line[0];
        current_stdio_text_protocol_handle.argc = 0;
        int j;
        for (j = 0; j < line_length; j++)
        {
            if (line[j]==' ')
            { 
                line[j]= '\0';
                if ((j+1) < line_length )
                {   
                    if (current_stdio_text_protocol_handle.argc >= STDIO_TEXT_PROTOCOL_MAX_ARGS) //вышли за максимум
                    {
                        current_stdio_text_protocol_handle.truncated = true; 
                        return &current_stdio_text_protocol_handle; //возвращаем команду неправильную
                    }
                    current_stdio_text_protocol_handle.argv[current_stdio_text_protocol_handle.argc]=&line[j+1];
                    current_stdio_text_protocol_handle.argc++;
                }
            }
        }

        // принятая строка становится командой, команда — действием прибора
        // команда принята не целиком, выполнять её нельзя
        current_stdio_text_protocol_handle.truncated = over;       
        line_length = 0;
        over = false;
        return &current_stdio_text_protocol_handle; 
    }


    
    // 4 Backspace (0x08 или 0x7f): убираем последний символ и стираем его на экране "\b \b"
   //if (symbol == '0x08' || symbol == '0x7F')
   if ((symbol == 0x08|| symbol == 0x7F) && line_length>0)
    {
        putchar(0x08);
        putchar(0x20);
        putchar(0x08);
        over = false;
        line_length --;
        return NULL;
    }
    // 5  печатный символ: кладём в буфер и повторяем в терминал;
    if ((line_length+1) < LINE_SIZE)
    {
        line[line_length] = (char)symbol; //в буфер
        line_length = line_length + 1;
        putchar(symbol); //вывод на экран
        return NULL;
    }
    // 6 буфер полон — помечаем строку как переполненную
    over = true; //сюда дошли остатком цикла, поэтому не перепроверяем
        // строка длиннее буфера или аргументов больше, чем помещается в argv:
    return NULL;
    

}



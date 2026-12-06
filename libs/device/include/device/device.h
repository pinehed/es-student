// device.h

#pragma once


#include <stdbool.h>
#include <stdint.h>

// запасное значение DEVICE_BOARD на случай сборки без определения компилятора
#ifndef FIRMWARE_BOARD
#define FIRMWARE_BOARD "unknown"
#endif


typedef struct
{   char name[20]; 
    char version[10];
    char project[30];
    char repo[50];
    char board [30];
    char serial[35];
    uint32_t manufacturer;
    uint32_t part;
    uint32_t revision;
    char pico_sdk[20];
} device_info_t;

void device_get_info(device_info_t *info);
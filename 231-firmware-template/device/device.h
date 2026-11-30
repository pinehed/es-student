// device.h
#include <stdint.h> //ради uint8_t и uint32_

#pragma once

// константы: имя устройства, версия прошивки, проект, ссылка на репозиторий
#define DEVICE_NAME "es-led-module"
#define FIRMWARE_VERSION "1.1.0"

#define DEVICE_PROJECT "231-firmware-template"
#define DEVICE_REPO "https://github.com/pinehed/es-student"

// запасное значение DEVICE_BOARD на случай сборки без определения компилятора
#ifndef DEVICE_BOARD
#define DEVICE_BOARD "unknown"
#endif


void device_info(void);


//extern struct info_t device_card; 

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
#pragma once
// константы: имя устройства, версия прошивки, проект, ссылка на репозиторий
#define FIRMWARE_NAME "es-adc"
#define FIRMWARE_VERSION "1.0.0"

#define FIRMWARE_PROJECT "311-adc"
#define FIRMWARE_REPO "https://github.com/pinehed/es-student"

// запасное значение DEVICE_BOARD на случай сборки без определения компилятора
#ifndef FIRMWARE_BOARD
#define FIRMWARE_BOARD "unknown"
#endif

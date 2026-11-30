// device.c

#include "device.h"
#include "log.h" 
#include <stdio.h>
#include "pico/unique_id.h"
#include "hardware/regs/addressmap.h"
#include "hardware/regs/sysinfo.h"
#include "pico/version.h"
#include <stddef.h> //offsetof

void device_info(void) //на удаление функц
{
    // читаем серийный номер платы функцией SDK
    char board_id[PICO_UNIQUE_BOARD_ID_SIZE_BYTES * 2 + 1];
    pico_get_unique_board_id_string(board_id, sizeof(board_id));

    // читаем регистр CHIP_ID по адресу и разбираем три поля
    //??? Дописать.И 3 поля
    volatile uint32_t *chip_id = (uint32_t *)(SYSINFO_BASE + SYSINFO_CHIP_ID_OFFSET);
    uint32_t id = *chip_id;

    uint32_t manufacturer = (id & SYSINFO_CHIP_ID_MANUFACTURER_BITS) >> SYSINFO_CHIP_ID_MANUFACTURER_LSB;
    uint32_t part = (id & SYSINFO_CHIP_ID_PART_BITS) >> SYSINFO_CHIP_ID_PART_LSB;
    uint32_t revision = (id & SYSINFO_CHIP_ID_REVISION_BITS) >> SYSINFO_CHIP_ID_REVISION_LSB;

    // печатаем пять строк паспорта
    printf("project: %s\n", DEVICE_PROJECT);
    printf("repo: %s\n", DEVICE_REPO);
    printf("board: %s\n", DEVICE_BOARD);
    printf("serial: %s\n", board_id);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n", manufacturer, part, revision);
    printf("pico-sdk: %s\n", PICO_SDK_VERSION_STRING);
}

void device_get_info(device_info_t *info)
{ 
    // читаем серийный номер платы функцией SDK
    pico_get_unique_board_id_string(info-> serial, sizeof(info-> serial));

    strncpy(info->version, FIRMWARE_VERSION, sizeof(info->version) - 1);//копирует: (куда, что, сколько)
    strncpy(info-> project, DEVICE_PROJECT, sizeof(info-> project) - 1);//копирует: (куда, что, сколько)
    strncpy(info-> repo, DEVICE_REPO, sizeof(info-> repo) - 1);
    strncpy(info-> board , DEVICE_BOARD, sizeof(info-> board ) - 1);
    strncpy(info->pico_sdk,PICO_SDK_VERSION_STRING, sizeof(info->pico_sdk) - 1);

    // читаем регистр CHIP_ID по адресу и разбираем три поля
    volatile uint32_t *chip_id = (uint32_t *)(SYSINFO_BASE + SYSINFO_CHIP_ID_OFFSET);
    uint32_t id = *chip_id;
    info->manufacturer = (id & SYSINFO_CHIP_ID_MANUFACTURER_BITS) >> SYSINFO_CHIP_ID_MANUFACTURER_LSB;
    info->part = (id & SYSINFO_CHIP_ID_PART_BITS) >> SYSINFO_CHIP_ID_PART_LSB;
    info->revision = (id & SYSINFO_CHIP_ID_REVISION_BITS) >> SYSINFO_CHIP_ID_REVISION_LSB;
}


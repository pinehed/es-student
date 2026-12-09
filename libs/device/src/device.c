// device.c

#include "device/device.h"
#include "logging/log.h" 
#include <stdio.h>
#include <string.h>
#include "pico/unique_id.h"
#include "hardware/regs/addressmap.h"
#include "hardware/regs/sysinfo.h"
#include "pico/version.h"
#include <stddef.h> //offsetof
#include "../../../231-firmware-template/firmware.h"



void device_get_info(device_info_t *info)
{ 
    // читаем серийный номер платы функцией SDK
    pico_get_unique_board_id_string(info-> serial, sizeof(info-> serial));

    strncpy(info->version, FIRMWARE_VERSION, sizeof(info->version) - 1);//копирует: (куда, что, сколько)
    strncpy(info-> project, FIRMWARE_PROJECT, sizeof(info-> project) - 1);//копирует: (куда, что, сколько)
    strncpy(info-> repo, FIRMWARE_REPO, sizeof(info-> repo) - 1);
    strncpy(info-> board , FIRMWARE_BOARD, sizeof(info-> board ) - 1);
    strncpy(info->pico_sdk,PICO_SDK_VERSION_STRING, sizeof(info->pico_sdk) - 1);

    // читаем регистр CHIP_ID по адресу и разбираем три поля
    volatile uint32_t *chip_id = (uint32_t *)(SYSINFO_BASE + SYSINFO_CHIP_ID_OFFSET);
    uint32_t id = *chip_id;
    info->manufacturer = (id & SYSINFO_CHIP_ID_MANUFACTURER_BITS) >> SYSINFO_CHIP_ID_MANUFACTURER_LSB;
    info->part = (id & SYSINFO_CHIP_ID_PART_BITS) >> SYSINFO_CHIP_ID_PART_LSB;
    info->revision = (id & SYSINFO_CHIP_ID_REVISION_BITS) >> SYSINFO_CHIP_ID_REVISION_LSB;
}


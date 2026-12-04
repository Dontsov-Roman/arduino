#ifndef DEVICE_INFO_STRUCT_H
#define DEVICE_INFO_STRUCT_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include "esp_efuse.h"
#include "esp_efuse_table.h"

#define DEVICE_TYPE_GPS_TRACKER 0x01
// 32 Bytes total
struct __attribute__((packed)) DeviceIdentity
{
    uint8_t magic;
    uint8_t hwVersion;
    uint16_t deviceType;
    uint8_t deviceId[16];
    uint8_t reserved[12];
};
#endif

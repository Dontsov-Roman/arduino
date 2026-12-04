#ifndef DEVICE_META_INFO_H
#define DEVICE_META_INFO_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include "DeviceIdentityStruct.h"
class DeviceMetaInfo
{
public:
    DeviceIdentity &getId();
    const char *getUuid();

protected:
    void read();
    void readUuid();
    DeviceIdentity id;
    char uuidStr[37];
};
#endif

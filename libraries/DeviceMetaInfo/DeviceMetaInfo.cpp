#include <DeviceMetaInfo.h>

// void DeviceMetaInfo::read()
// {
//     esp_err_t err = esp_efuse_read_block(EFUSE_BLK3, &this->id, 0, sizeof(DeviceIdentity) * 8);

//     if (err != ESP_OK || this->id.magic != 0xAA)
//     {
//         Serial.println("eFuse BLOCK3 is not set or damaged");
//         return;
//     }
// }
void DeviceMetaInfo::read()
{
    const uint8_t mockUuid[16] = {
        0x55, 0x0e, 0x84, 0x00, 0xe2, 0x9b, 0x41, 0xd4,
        0xa7, 0x16, 0x44, 0x66, 0x55, 0x44, 0x00, 0x00};

    this->id.magic = 0xAA;
    this->id.hwVersion = 1;
    this->id.deviceType = DEVICE_TYPE_GPS_TRACKER;

    memcpy(this->id.deviceId, mockUuid, 16);
}
void DeviceMetaInfo::readUuid()
{
    snprintf(this->uuidStr, sizeof(this->uuidStr),
             "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
             id.deviceId[0], id.deviceId[1], id.deviceId[2], id.deviceId[3],
             id.deviceId[4], id.deviceId[5], id.deviceId[6], id.deviceId[7],
             id.deviceId[8], id.deviceId[9], id.deviceId[10], id.deviceId[11],
             id.deviceId[12], id.deviceId[13], id.deviceId[14], id.deviceId[15]);
}
const char *DeviceMetaInfo::getUuid()
{
    return this->uuidStr;
}
DeviceIdentity &DeviceMetaInfo::getId()
{
    return this->id;
}
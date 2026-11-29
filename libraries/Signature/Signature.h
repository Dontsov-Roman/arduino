#ifndef SIGNATURE_H
#define SIGNATURE_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include "ISignature.h"
#include <string.h>
#include "esp_ds.h"
#include "mbedtls/sha256.h"
#include <cstring>
#include <cstdio>

class Signature : public ISignature
{
public:
    esp_err_t sign(const char *payload, uint8_t *signature);
    bool check(const char *payload, uint8_t *signature);

protected:
    uint8_t innerSignature[256];
    uint8_t shaHash[32];
    size_t signatureLength = 32;
    esp_ds_data_t deviceDsData;
};
#endif

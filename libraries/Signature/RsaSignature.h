#ifndef RSA_SIGNATURE_H
#define RSA_SIGNATURE_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <string.h>
#include <cstdio>
#include <cstring>
#include <ArduinoJson.h>
#include "esp_ds.h"
#include "mbedtls/sha256.h"
#include "ISignature.h"

class RsaSignature : public ISignature
{
public:
    esp_err_t sign(const char *payload, uint8_t *signature);
    esp_err_t signJson(JsonDocument &payload, JsonDocument &outPayload);
    bool check(const char *payload, uint8_t *signature);

protected:
    void createHash(const char *payload, uint8_t *hash);
    esp_err_t createSignature(uint8_t *hash, uint8_t *signature);

    uint8_t innerSignature[256];
    uint8_t shaHash[32];
    size_t signatureLength = 32; // TODO:Recheck it, probably should be as argument in createSignature or as DI.
    esp_ds_data_t deviceDsData;
    String serializedJson;
};
#endif

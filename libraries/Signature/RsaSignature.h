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
#include <cstdint>
#include <ArduinoJson.h>
#include "esp_ds.h"
#include "mbedtls/sha256.h"
#include <mbedtls/base64.h>
#include "ISignature.h"

class RsaSignature : public ISignature
{
public:
    static constexpr size_t SIGNATURE_LEN = 256;
    static constexpr size_t BASE64_BUF_LEN = 360;
    static constexpr size_t BASE64_OUT_LEN = 344;

    const char *sign(const char *payload) override;

    const char *signCanonical(
        const char *method,
        const char *path,
        int64_t timestamp,
        uint64_t seq,
        const char *payload);

    bool check(const char *payload, uint8_t *signature);

protected:
    void createHash(const char *payload, uint8_t *hash) override;
    esp_err_t createSignature(uint8_t *hash, uint8_t *signature) override;
    bool encode(const uint8_t *rawSignature, size_t rawLen, char *base64Out, size_t maxOutSize) override;

    const char *buildCanonical(
        const char *method,
        const char *path,
        int64_t timestamp,
        uint64_t seq,
        const char *payload);

    uint8_t innerSignature[SIGNATURE_LEN];
    char base64Signature[BASE64_BUF_LEN];
    uint8_t shaHash[32];

    size_t signatureLength = BASE64_OUT_LEN;

    esp_ds_data_t deviceDsData;
    String serializedJson;
    String canonicalBuffer;
};
#endif
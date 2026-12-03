#ifndef I_SIGNATURE_H
#define I_SIGNATURE_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif

class ISignature
{
public:
    esp_err_t virtual sign(const char *payload, uint8_t *signature);
    esp_err_t virtual signJson(JsonDocument &payload, JsonDocument &outPayload);
    bool virtual check(const char *payload, uint8_t *signature);

protected:
    void virtual createHash(const char *payload, uint8_t *hash);
    esp_err_t virtual createSignature(uint8_t *hash, uint8_t *signature);
};
#endif

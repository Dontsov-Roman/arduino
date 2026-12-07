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
    const char virtual *sign(const char *payload);
    bool virtual check(const char *payload, uint8_t *signature);

protected:
    void virtual createHash(const char *payload, uint8_t *hash);
    esp_err_t virtual createSignature(uint8_t *hash, uint8_t *signature);
    bool virtual encode(const uint8_t *rawSignature, size_t rawLen, char *base64Out, size_t maxOutSize);
};
#endif

#include "RsaSignature.h"

esp_err_t RsaSignature::sign(const char *payload, uint8_t *signature)
{
    if (!payload || !signature)
    {
        return ESP_ERR_INVALID_ARG;
    }

    mbedtls_sha256(
        reinterpret_cast<const unsigned char *>(payload),
        strlen(payload),
        this->shaHash,
        0 // 0 - SHA-256 (possible: SHA-224)
    );

    esp_err_t err = esp_ds_sign(
        this->shaHash,
        &this->deviceDsData,
        HMAC_KEY4,
        signature);

    return err;
}

esp_err_t RsaSignature::signJson(JsonDocument &payload, JsonDocument &outPayload)
{
    serializeJson(payload, this->serializedJson);
    esp_err_t err = this->sign(this->serializedJson.c_str(), this->innerSignature);
    outPayload["payload"] = payload;
    outPayload["signature"] = this->innerSignature;

    return err;
}

bool RsaSignature::check(const char *payload, uint8_t *signature)
{
    esp_err_t err = this->sign(payload, this->innerSignature);
    if (err != ESP_OK)
    {
        return false;
    }
    return memcmp(signature, this->innerSignature, this->signatureLength) == 0;
}

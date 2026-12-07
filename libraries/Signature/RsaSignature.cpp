#include "RsaSignature.h"

const char *RsaSignature::sign(const char *payload)
{
    if (!payload)
    {
        return nullptr;
    }

    this->createHash(payload, this->shaHash);

    if (this->createSignature(this->shaHash, this->innerSignature) != ESP_OK)
    {
        return nullptr;
    }

    if (!this->encode(this->innerSignature, SIGNATURE_LEN, this->base64Signature, BASE64_BUF_LEN))
    {
        return nullptr;
    }

    return this->base64Signature;
}

void RsaSignature::createHash(const char *payload, uint8_t *hash)
{
    mbedtls_sha256(
        reinterpret_cast<const unsigned char *>(payload),
        strlen(payload),
        hash,
        0 // 0 - SHA-256 (possible: SHA-224)
    );
}

esp_err_t RsaSignature::createSignature(uint8_t *hash, uint8_t *signature)
{
    return esp_ds_sign(
        this->shaHash,
        &this->deviceDsData,
        HMAC_KEY4,
        signature);
}

bool RsaSignature::check(const char *payload, uint8_t *signature)
{
    const char *result = this->sign(payload);
    if (result == nullptr)
    {
        return false;
    }
    return memcmp(signature, this->base64Signature, this->signatureLength) == 0;
}

bool RsaSignature::encode(const uint8_t *rawSignature, size_t rawLen, char *base64Out, size_t maxOutSize)
{
    size_t base64Len = 0;
    int ret = mbedtls_base64_encode(
        reinterpret_cast<unsigned char *>(base64Out),
        maxOutSize,
        &base64Len,
        rawSignature,
        rawLen);

    if (ret != 0)
    {
        return false;
    }

    base64Out[base64Len] = '\0';
    return true;
}
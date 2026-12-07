#include "RsaSignature.h"

const char *RsaSignature::buildCanonical(
    const char *method,
    const char *path,
    int64_t timestamp,
    uint64_t seq,
    const char *payload)
{
    if (!method || !path || !payload)
    {
        return nullptr;
    }

    char metaBuf[48];
    int metaLen = snprintf(metaBuf, sizeof(metaBuf), "\n%lld\n%llu\n",
                           static_cast<long long>(timestamp),
                           static_cast<unsigned long long>(seq));
    if (metaLen < 0 || static_cast<size_t>(metaLen) >= sizeof(metaBuf))
    {
        return nullptr;
    }

    size_t totalLen = strlen(method) + 1 + strlen(path) + metaLen + strlen(payload);

    this->canonicalBuffer = "";
    if (!this->canonicalBuffer.reserve(totalLen))
    {
        return nullptr;
    }

    this->canonicalBuffer += method;
    this->canonicalBuffer += '\n';
    this->canonicalBuffer += path;
    this->canonicalBuffer += metaBuf;
    this->canonicalBuffer += payload;

    return this->canonicalBuffer.c_str();
}

const char *RsaSignature::signCanonical(
    const char *method,
    const char *path,
    int64_t timestamp,
    uint64_t seq,
    const char *payload)
{
    const char *canonical = this->buildCanonical(method, path, timestamp, seq, payload);
    if (!canonical)
    {
        return nullptr;
    }

    return this->sign(canonical);
}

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
        hash,
        &this->deviceDsData,
        HMAC_KEY4,
        signature);
}

bool RsaSignature::check(const char *payload, uint8_t *signature)
{
    const char *result = this->sign(payload);
    if (result == nullptr || signature == nullptr)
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

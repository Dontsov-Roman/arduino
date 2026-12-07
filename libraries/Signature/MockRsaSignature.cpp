#include "MockRsaSignature.h"

void MockRsaSignature::createHash(const char *payload, uint8_t *hash)
{
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);

    if (mbedtls_sha256_starts(&ctx, 0) != 0)
    {
        mbedtls_sha256_free(&ctx);
        return;
    }

    mbedtls_sha256_update(&ctx, reinterpret_cast<const unsigned char *>(payload), strlen(payload));
    mbedtls_sha256_finish(&ctx, hash);
    mbedtls_sha256_free(&ctx);
}
esp_err_t MockRsaSignature::createSignature(uint8_t *hash, uint8_t *signature)
{
    mbedtls_pk_context pk;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;

    mbedtls_pk_init(&pk);
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);

    esp_err_t status = this->signWithContext(pk, entropy, ctr_drbg, hash, signature);

    // Освобождение сработает гарантированно при любом исходе внутри signWithContext
    mbedtls_pk_free(&pk);
    mbedtls_ctr_drbg_free(&ctr_drbg);
    mbedtls_entropy_free(&entropy);

    return status;
}

esp_err_t MockRsaSignature::signWithContext(
    mbedtls_pk_context &pk,
    mbedtls_entropy_context &entropy,
    mbedtls_ctr_drbg_context &ctr_drbg,
    uint8_t *hash,
    uint8_t *signature)
{
    const char *pers = "esp32_mock_sign";
    size_t rawSigLen = 0;

    if (mbedtls_ctr_drbg_seed(&ctr_drbg, mbedtls_entropy_func, &entropy,
                              reinterpret_cast<const unsigned char *>(pers), strlen(pers)) != 0)
    {
        return ESP_FAIL;
    }

    int ret = mbedtls_pk_parse_key(
        &pk,
        reinterpret_cast<const unsigned char *>(this->mockedRsaPrivateKey),
        strlen(this->mockedRsaPrivateKey) + 1,
        nullptr,
        0,
        mbedtls_ctr_drbg_random,
        &ctr_drbg);

    if (ret != 0)
    {
        Serial.printf("Ошибка парсинга ключа: -0x%04X\n", -ret);
        return ESP_FAIL;
    }

    ret = mbedtls_pk_sign(
        &pk,
        MBEDTLS_MD_SHA256,
        hash,
        32,
        signature,
        SIGNATURE_LEN,
        &rawSigLen,
        mbedtls_ctr_drbg_random,
        &ctr_drbg);

    if (ret != 0 || rawSigLen != SIGNATURE_LEN)
    {
        Serial.printf("Ошибка подписи: -0x%04X\n", -ret);
        return ESP_FAIL;
    }

    return ESP_OK;
}

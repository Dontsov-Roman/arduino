#include "MockRsaSignature.h"

void MockRsaSignature::createHash(const char *payload, uint8_t *hash)
{
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);

    if (mbedtls_sha256_starts(&ctx, 0) != 0)
    { // 0 = SHA-256 (не SHA-224)
        mbedtls_sha256_free(&ctx);
        return;
    }

    mbedtls_sha256_update(&ctx, (const unsigned char *)payload, strlen(payload));
    mbedtls_sha256_finish(&ctx, hash);
    mbedtls_sha256_free(&ctx);
}

esp_err_t MockRsaSignature::createSignature(uint8_t *hash, uint8_t *signature)
{

    mbedtls_pk_context pk;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    const char *pers = "esp32_mock_sign";

    mbedtls_pk_init(&pk);
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);

    // Init random generator
    if (mbedtls_ctr_drbg_seed(&ctr_drbg, mbedtls_entropy_func, &entropy, (const unsigned char *)pers, strlen(pers)) != 0)
    {
        return false;
    }

    // Parse private key
    int ret = mbedtls_pk_parse_key(&pk, (const unsigned char *)this->mockedRsaPrivateKey, strlen(this->mockedRsaPrivateKey) + 1, NULL, 0, mbedtls_ctr_drbg_random, &ctr_drbg);
    if (ret != 0)
    {
        Serial.printf("Ошибка парсинга ключа: -0x%04X\n", -ret);
        return false;
    }

    // PKCS#1 v1.5
    ret = mbedtls_pk_sign(&pk, MBEDTLS_MD_SHA256, hash, 32, signature, MBEDTLS_PK_SIGNATURE_MAX_SIZE, &this->signatureLength, mbedtls_ctr_drbg_random, &ctr_drbg);

    mbedtls_pk_free(&pk);
    mbedtls_ctr_drbg_free(&ctr_drbg);
    mbedtls_entropy_free(&entropy);

    return ESP_OK;
}

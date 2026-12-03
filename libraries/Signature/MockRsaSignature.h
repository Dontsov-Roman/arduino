#ifndef MOCK_RSA_SIGNATURE_H
#define MOCK_RSA_SIGNATURE_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <string.h>
#include <cstdio>
#include <cstring>

#include "mbedtls/sha256.h"
#include "mbedtls/pk.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "RsaSignature.h"

class MockRsaSignature : public RsaSignature
{
    // public:
    //     esp_err_t sign(const char *payload, uint8_t *signature);
    //     esp_err_t signJson(JsonDocument &payload, JsonDocument &outPayload);
    //     bool check(const char *payload, uint8_t *signature);

protected:
    void createHash(const char *payload, uint8_t *hash);
    esp_err_t createSignature(uint8_t *hash, uint8_t *signature);

private:
    const char *mockedRsaPrivateKey = R"(-----BEGIN RSA PRIVATE KEY-----
MIIEnwIBAAKCAQEAvEHvYMMSmuACSP3Qj6wpZMKoYgnBKPwjsGSjxopIVVbAWpIS
3OnQb/E23iZk/C3wr+RUR66pytfZwQJUTSJtogtxOF25P5LbAXavsbR/bV15hrDT
sw098CuNiJ9DFHfaeEaUs9K+ioBXpmah6q97zheKZFAENSZWsqSIu1iXECoE66UR
6/JGJ+LMfifziLZMj5qhlXK0BACK+BLBb52rtTQ2kihhOm3din9BneQIfY72mIdM
+/DL0X6YBtRAfTR4ShLmELXVrtqICfPtzPS/BSrpriZjmC0xLhetfGU2tYhKqglE
a399mEpqHhs3MjLaDR9GC9DDqSGtydC0AP4SZwIDAQABAoH/KqbFlSadEHmwCtl2
ZxaaSjnP7GZJXP/DFjO250RtHuiIq/xsSaCvmK0NwUbxmjDOVwtkDNmFnm9I5nGg
p9kk/ZGaFSsmzUB4XdyF8bzzIdQLtHhbfjWB0ugLKOjsSbbdyGI1TohwovBw60JV
bNZVNlwe/psiWOhWvCKK1+c6Um7Obp9fv7pQyJ61nZnT5CYr0S3cuqRhLX4sUqqJ
tPsx3cz7kPr2oBGC0dTL7BhkuyfrF3MkgVOAyGg3TVwP4TWxIAIAY7DvVGPOh8Tn
WCE+YBLRWs4tBfgrPA33ZpGdVx5Z1olxOf1iqm4CPCDA+PtFSdQIoZDhdyKNeNWk
dQsRAoGBAPixoJyqrsBwOHRyVfkKDfyHxA5qdZSTC/BPaFeP0Roy3OJBwDvIOeZr
GUD/S9Qme4odUmDjS25f7vDKgZV8UGek4h4ELZ1WjFT/VG3JsBSbOoB7MHqN/+UQ
ydS+1H/xNsvilb8l4tQbNGKGs44G5EbGOqdvMJWMmtYT61vh+OhlAoGBAMHJx4VF
Omj6KCreUAWQaj6GSr+2AQ6U1Ci2nclUrhsCXGjDVCcv2xaDZ7JCYdhquEgUEJQE
6/MIBtSoIII5Ehf+yrSj9SIvJd+IFMG4Fe7ODnSM5lO6FmFIdK8B0tp6disbzvkT
JzPWLYkSY0wJKjD7bAaD6PSYCy1Oq3W64/TbAn9VfLm5IPLxM6I0ZRkogkxMgl7i
lbXVXLa95I35i3ZViyZioDd0VV+R1T7ZGOj4BEJzN6EZrQhA6Lk6DGJ/ADyjZApW
Rxlm/FlA3oQnOS1N6A40HCSN/EH6e8rlVrO1RzWO4FSZYGyYfMGFHMicCcJukbWX
2KDax3pyHGbLLuJhAoGBAKL00MiqzFFWesyBoXzsUcs+FkFcBUuDr1yFI+4XPUkN
FTQrfOpu/abS3TIzTCA2rbw+0yoFcXwutb/BmYSoBSUUZtS8Qvh5+TkdL4cvC5KC
x/kOOukRRJyN10ELIYoDDLd3bPZaOs8GPchUJBfeZRJHejGIXy6/ZDa3PsuDWwmd
AoGAKxKKBdC+QoBK77twQVkKNrqIMzjFIn6myRNATxGaZ7nBI12hYeGRDh6hG3Mz
EPCEQVEBAJDDDFnLEetpW7rZkrzijwrKzThH7U2OAAmE5KPgAuh8ULL2l9/73Pym
kxO+wHp+HaVXhTqAF8VlDJt5itpfFiJlhhBIwH5jsqIdMAo=
-----END RSA PRIVATE KEY-----
)";
};
#endif

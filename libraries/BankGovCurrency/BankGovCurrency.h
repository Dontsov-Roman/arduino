#ifndef BANK_GOV_CURRENCY_H
#define BANK_GOV_CURRENCY_H
#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <ArduinoJson.h>
#include <SimpleTimeout.h>
#include <IHttpClient.h>
#include <UrlBuilder.h>

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
struct CurrencyItem
{
    const char *cc;
    float rate;
    const char *name;
};

class BankGovCurrency
{
private:
    SimpleTimeout *timeout;
    IHttpClient *client;
    JsonDocument doc;

public:
    BankGovCurrency(SimpleTimeout *timeout, IHttpClient *client);
    void begin();
    void loop();
    void getCurrency();
    JsonDocument *getLastJsonDoc();
    void serializeToSerial();

    CurrencyItem currencies[6] = {
        {"USD", 0.0f, "US Dollar"},
        {"EUR", 0.0f, "Euro"},
        {"XAU", 0.0f, "Gold"},
        {"XAG", 0.0f, "Silver"},
        {"XPT", 0.0f, "Platinum"},
        {"XPD", 0.0f, "Paladium"},
    };
};
#endif

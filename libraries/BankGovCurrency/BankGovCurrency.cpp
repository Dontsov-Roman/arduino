#include "BankGovCurrency.h"

BankGovCurrency::BankGovCurrency(SimpleTimeout *timeout, IHttpClient *client)
{

    this->client = client;
    this->timeout = timeout;
}

void BankGovCurrency::begin()
{
    this->client->setDefaultPort(true);
    this->client->setSecure(true);
    this->client->begin();
}

void BankGovCurrency::loop()
{
    if (this->timeout->checkTimeout())
    {
        this->getCurrency();
        this->serializeToSerial();
    }
}

void BankGovCurrency::getCurrency()
{
    const size_t CURRENCY_COUNT = sizeof(this->currencies) / sizeof(this->currencies[0]);
    ResponseStruct *r = this->client->get();
    DeserializationError error = deserializeJson(this->doc, r->response);
    if (error)
    {
        return;
    }

    JsonArray array = this->doc.as<JsonArray>();

    for (JsonObject item : array)
    {
        const char *cc = item["cc"];
        if (!cc)
            continue;
        for (size_t i = 0; i < CURRENCY_COUNT; i++)
        {
            if (strcmp(cc, this->currencies[i].cc) == 0)
            {
                this->currencies[i].rate = item["rate"].as<float>();
                break;
            }
        }
    }
}

JsonDocument *BankGovCurrency::getLastJsonDoc()
{
    return &this->doc;
}

void BankGovCurrency::serializeToSerial()
{
    Serial.println("BankCurrency:");
    const size_t CURRENCY_COUNT = sizeof(currencies) / sizeof(currencies[0]);
    for (size_t i = 0; i < CURRENCY_COUNT; i++)
    {
        Serial.println(this->currencies[i].cc);
        Serial.println(this->currencies[i].rate);
    }
}
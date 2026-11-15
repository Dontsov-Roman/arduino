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
    Serial.println("BankCurrency get response to doc...");
    ResponseStruct *r = this->client->get();
    deserializeJson(this->doc, r->response);
    Serial.println(r->code);
    Serial.println(r->response);
}

JsonDocument *BankGovCurrency::getLastJsonDoc()
{
    return &this->doc;
}

void BankGovCurrency::serializeToSerial()
{
    Serial.println("BankCurrency:");
    serializeJson(this->doc, Serial);
    Serial.println("");
}
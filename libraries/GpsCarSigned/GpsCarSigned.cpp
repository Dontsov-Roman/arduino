#include <GpsCarSigned.h>

GpsCarSigned::GpsCarSigned(
    GpsReader *gpsReader,
    IWifiClient *wifiClient,
    IHttpClient *client,
    ISimpleDisplay *display,
    ISignature *signature)
{
    this->gpsReader = gpsReader;
    this->client = client;
    this->wifiClient = wifiClient;
    this->display = display;
    this->displaySwitcher = SimpleDisplaySwitcher(this->display);
    this->timeout = SimpleTimeout(10000);
    this->signature = signature;
}
void GpsCarSigned::sendData()
{
    this->signature->signJson(this->gpsReader->toJson(), this->lastSentDoc);
    String payload;
    serializeJson(this->lastSentDoc, payload);

    ResponseStruct *rp = this->client->post(payload.c_str());
}
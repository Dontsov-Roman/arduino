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
    this->lastSentDoc = this->gpsReader->toJson();
    uint8_t rawSignature[256] = {0};

    serializeJson(this->lastSentDoc, this->lastSentPayload);
    this->lastSignature = this->signature->sign(this->lastSentPayload.c_str());

    if (!this->lastSignature || this->lastSignature == nullptr)
    {
        return;
    }
    // this->lastSignature = reinterpret_cast<const char *>(rawSignature);
    HeaderStruct signatureHeader{signatureHeaderName, this->lastSignature};

    this->headers.clear();
    this->headers.push_back(this->defaultHeaders[0]);
    this->headers.push_back(this->defaultHeaders[1]);
    this->headers.push_back(signatureHeader);
    this->client->setHeaders(&this->headers);

    ResponseStruct *rp = this->client->post(this->lastSentPayload.c_str());
}
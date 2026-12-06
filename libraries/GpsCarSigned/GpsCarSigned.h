#ifndef GPS_CAR_SIGNED_H
#define GPS_CAR_SIGNED_H
#define GPS_QUERY_KEY "gps"
#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <GpsReader.h>
#include <SimpleTimeout.h>
#include <ISimpleDisplay.h>
#include <SimpleDisplaySwitcher.h>
#include <IHttpClient.h>
#include <IWifiClient.h>
#include <GpsCar.h>
#include <ISignature.h>
#include <ArduinoJson.h>

class GpsCarSigned : public GpsCar
{
public:
    GpsCarSigned(
        GpsReader *gpsReader,
        IWifiClient *wifiClient,
        IHttpClient *client,
        ISimpleDisplay *display,
        ISignature *signature);
    static constexpr const char *signatureHeaderName = HTTP_HEADER_SIGNATURE;
    static constexpr const char *jsonHeaderName = HTTP_HEADER_CONTENT_TYPE;
    static constexpr const char *jsonHeaderValue = HTTP_HEADER_CONTENT_TYPE_JSON;

protected:
    void sendData();
    ISignature *signature;
    JsonDocument lastSentDoc;
    String lastSentPayload;
    const char *lastSignature;
    const std::vector<HeaderStruct> defaultHeaders = {{jsonHeaderName, jsonHeaderValue}};
    std::vector<HeaderStruct> headers;
};

#endif

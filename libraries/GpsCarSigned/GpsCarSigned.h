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

protected:
    void sendData();
    ISignature *signature;
    JsonDocument lastSentDoc;
};

#endif

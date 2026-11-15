#ifndef I_WIFI_CLIENT_H
#define I_WIFI_CLIENT_H
#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <WiFiClient.h>

class IWifiClient
{
public:
    virtual void begin();
    virtual bool isConnected();
    virtual String getLocalIP();
    virtual WiFiClient *getClient();
    virtual WiFiClient *getSecureClient();
};
#endif

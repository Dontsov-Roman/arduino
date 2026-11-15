#include "WifiClientEsp32.h"

WifiClientEsp32::WifiClientEsp32()
{
    this->wifiMulti = WiFiMulti();
}
WifiClientEsp32::WifiClientEsp32(const char *wifiSsid,
                                 const char *wifiPassword)
{
    this->wifiSsid = wifiSsid;
    this->wifiPassword = wifiPassword;
    this->wifiMulti = WiFiMulti();
}
void WifiClientEsp32::begin()
{
    WiFi.mode(WIFI_STA);
    this->wifiMulti.addAP(this->wifiSsid, this->wifiPassword);
    Serial.print("Connecting to WiFi.");
    while (!this->isConnected())
    {
        delay(500);
        Serial.print(".");
    }
    Serial.print("Connected");
    Serial.println("");
}
bool WifiClientEsp32::isConnected()
{
    return this->wifiMulti.run() == WL_CONNECTED;
}
String WifiClientEsp32::getLocalIP()
{
    return WiFi.localIP().toString();
}
WiFiClient *WifiClientEsp32::getClient()
{
    return &this->client;
}
WiFiClient *WifiClientEsp32::getSecureClient()
{
    return &this->secureClient;
}
void WifiClientEsp32::setInsecure()
{
    this->secureClient.setInsecure();
}
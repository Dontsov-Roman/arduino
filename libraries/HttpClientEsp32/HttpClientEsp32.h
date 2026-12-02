#ifndef ESP_32_HTTP_CLIENT_H
#define ESP_32_HTTP_CLIENT_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <WiFi.h>
#include <WiFiClient.h>
#include <IWifiClient.h>

#include <HTTPClient.h>
#include <IHttpClient.h>

class HttpClientEsp32 : public IHttpClient
{
public:
    HttpClientEsp32(
        const char *host,
        const char *url);

    HttpClientEsp32(
        const char *host,
        const char *url,
        const char *port);

    HttpClientEsp32(
        const char *host,
        const char *url,
        WiFiClient *wifiClient);

    HttpClientEsp32(
        const char *host,
        const char *url,
        const char *port,
        WiFiClient *wifiClient);

    void begin();
    ResponseStruct *get();
    ResponseStruct *get(String url);
    ResponseStruct *get(String key, String value);
    ResponseStruct *post(const char *body);
    ResponseStruct *post(JsonDocument &json);
    ResponseStruct *post(char *body);
    ResponseStruct *post(char *body, String key, String value);
    void setHost(const char *host);
    void setSecure(bool isSecure);
    void setDefaultPort(bool isDefaultPort);
    void setTimeout(int timeout);
    void setHeaders(const std::vector<HeaderStruct> *headers);

    Stream &getStream();
    Stream &getStream(const char *url, const char *method, const char *body);
    void useHTTP10(bool val);
    void finishStream();

protected:
    HTTPClient http;
    WiFiClient client;
    WiFiClient *wifiClient;
    ResponseStruct lastResponse;
    ResponseStruct *request(String url, const char *method, char *body);
    ResponseStruct *request(String url, const char *method, const char *body);
    String generateQueryUrl(String url, String key, String value);
    void addHttpHeaders();
    bool isSecure = false;
    bool isDefaultPort = false;

private:
    char fullUrl[64];
    const char *host;
    const char *port;
    const char *url;
    const std::vector<HeaderStruct> *headers;
};
#endif

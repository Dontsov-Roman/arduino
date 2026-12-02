#include "HttpClientEsp32.h"

HttpClientEsp32::HttpClientEsp32(
    const char *host,
    const char *url)
{
    this->host = host;
    this->url = url;
    this->lastResponse = ResponseStruct{};
}
HttpClientEsp32::HttpClientEsp32(
    const char *host,
    const char *url,
    const char *port)
{
    this->host = host;
    this->url = url;
    this->port = port;
    this->lastResponse = ResponseStruct{};
}

HttpClientEsp32::HttpClientEsp32(
    const char *host,
    const char *url,
    WiFiClient *wifiClient)
{
    this->host = host;
    this->url = url;
    this->wifiClient = wifiClient;
    this->lastResponse = ResponseStruct{};
}
HttpClientEsp32::HttpClientEsp32(
    const char *host,
    const char *url,
    const char *port,
    WiFiClient *wifiClient)
{
    this->host = host;
    this->url = url;
    this->port = port;
    this->wifiClient = wifiClient;
    this->lastResponse = ResponseStruct{};
}

void HttpClientEsp32::begin()
{
    if (this->isSecure)
    {
        if (sizeof(this->port) > 0 && !this->isDefaultPort)
        {
            sprintf(this->fullUrl, "https://%s:%s%s", this->host, this->port, this->url);
        }
        else
        {
            sprintf(this->fullUrl, "https://%s%s", this->host, this->url);
        }
    }
    else
    {
        if (sizeof(this->port) > 0 && !this->isDefaultPort)
        {
            sprintf(this->fullUrl, "http://%s:%s%s", this->host, this->port, this->url);
        }
        else
        {
            sprintf(this->fullUrl, "http://%s%s", this->host, this->url);
        }
    }
    this->http.setReuse(true);
    this->setTimeout(5000);
}
ResponseStruct *HttpClientEsp32::get()
{
    char *body;
    return this->request(this->fullUrl, HTTP_METHOD_GET, body);
}
ResponseStruct *HttpClientEsp32::get(String url)
{
    char *body;
    String newUrl;
    if (this->isSecure)
    {
        newUrl += "https://";
    }
    else
    {
        newUrl += "http://";
    }
    newUrl += this->host;
    if (sizeof(this->port) > 0 && !this->isDefaultPort)
    {
        newUrl += ":";
        newUrl += this->port;
    }
    newUrl += url;
    return this->request(newUrl, HTTP_METHOD_GET, body);
}

ResponseStruct *HttpClientEsp32::get(String key, String value)
{
    char *body;
    return this->request(this->generateQueryUrl(this->fullUrl, key, value), HTTP_METHOD_GET, body);
}

ResponseStruct *HttpClientEsp32::post(char *body)
{
    return this->request(this->fullUrl, HTTP_METHOD_POST, body);
}

ResponseStruct *HttpClientEsp32::post(JsonDocument &json)
{
    String str;
    serializeJson(json, str);
    return this->request(this->fullUrl, HTTP_METHOD_POST, str.c_str());
}
ResponseStruct *HttpClientEsp32::post(const char *body)
{
    return this->request(this->fullUrl, HTTP_METHOD_POST, body);
}
ResponseStruct *HttpClientEsp32::post(char *body, String key, String value)
{
    return this->request(this->generateQueryUrl(this->fullUrl, key, value), HTTP_METHOD_POST, body);
}
ResponseStruct *HttpClientEsp32::request(String url, const char *method, const char *body)
{
    if (this->http.begin(*this->wifiClient, url))
    {
        this->addHttpHeaders();
        if (method == HTTP_METHOD_POST)
        {
            this->lastResponse.code = http.POST(body);
        }
        else
        {
            this->lastResponse.code = http.GET();
        }

        if (this->lastResponse.code > 0)
        {
            this->lastResponse.response = this->http.getString();
        }
        else
        {
            Serial.printf("[HTTP] GET...%s failed, error: %s\n", url, http.errorToString(this->lastResponse.code).c_str());
        }
        this->http.end();
        return &this->lastResponse;
    }
    else
    {
        Serial.println("[HTTP] Unable to connect");
    }
    this->lastResponse.code = 0;
    this->client.flush();
    return &this->lastResponse;
}

ResponseStruct *HttpClientEsp32::request(String url, const char *method, char *body)
{
    return this->request(url, method, body);
}

void HttpClientEsp32::setHost(const char *host)
{
    this->host = host;
}
String HttpClientEsp32::generateQueryUrl(String url, String key, String value)
{
    String newUrl = "";
    newUrl += url;
    newUrl += "?";
    newUrl += key;
    newUrl += "=";
    newUrl += value;
    return newUrl;
}
void HttpClientEsp32::setSecure(bool isSecure)
{
    this->isSecure = isSecure;
}

void HttpClientEsp32::setDefaultPort(bool isDefaultPort)
{
    this->isDefaultPort = isDefaultPort;
}

void HttpClientEsp32::setTimeout(int timeout)
{
    http.setTimeout(timeout);
}

void HttpClientEsp32::setHeaders(const std::vector<HeaderStruct> *headers)
{
    this->headers = headers;
}

Stream &HttpClientEsp32::getStream()
{
    const char *body;
    return this->getStream(this->fullUrl, HTTP_METHOD_GET, body);
}

Stream &HttpClientEsp32::getStream(const char *url, const char *method, const char *body)
{
    if (this->http.begin(*this->wifiClient, url))
    {
        this->addHttpHeaders();
        if (method == HTTP_METHOD_POST)
        {
            this->lastResponse.code = http.POST(body);
        }
        else
        {
            this->lastResponse.code = http.GET();
        }

        if (this->lastResponse.code == 0)
        {
            Serial.printf("[HTTP] GET...%s failed, error: %s\n", url, http.errorToString(this->lastResponse.code).c_str());
        }
    }
    else
    {
        Serial.println("[HTTP] Unable to connect");
    }
    return this->http.getStream();
}
void HttpClientEsp32::finishStream()
{
    this->client.flush();
    this->http.end();
}
void HttpClientEsp32::useHTTP10(bool val)
{
    this->http.useHTTP10(val);
}
void HttpClientEsp32::addHttpHeaders()
{
    if (this->headers != nullptr && this->headers->size() > 0)
    {
        for (const auto &item : *this->headers)
        {
            this->http.addHeader(item.name, item.value, false, true);
        }
    }
}
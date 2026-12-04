#include <GpsCarSigned.h>
#include <SoftwareSerial.h>
#include <GpsReader.h>
// #include <WifiHttpClient.h>
#include <SimpleOled.h>

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "RsaSignature.h"
#include "MockRsaSignature.h"
#include "DeviceMetaInfo.h"
#include <WifiClientEsp32.h>
#include <HttpClientEsp32.h>
#include "definitions.h"

#define SCREEN_WIDTH 128    // OLED display width, in pixels
#define SCREEN_HEIGHT 32    // OLED display height, in pixels
#define OLED_RESET -1       // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
SimpleOled simpleOled(&display);

const char *wifiSsid = STASSID;
const char *wifiPassword = STAPSK;
const char *host = HOST;
const char *port = PORT;
const char *url = URL;
const char *jsonHeaderName = HTTP_HEADER_CONTENT_TYPE;
const char *jsonHeaderValue = HTTP_HEADER_CONTENT_TYPE_JSON;

SoftwareSerial ss(A4, A3);
GpsReader gpsReader(&ss);
WifiClientEsp32 wifiClient(wifiSsid, wifiPassword);
HttpClientEsp32 httpClient(host, url, port);
// RsaSignature rsaSignature;
MockRsaSignature rsaSignature;
DeviceMetaInfo deviceInfo;

const std::vector<HeaderStruct> headers = {{jsonHeaderName, jsonHeaderValue}};

GpsCarSigned gpsCar(&gpsReader, &wifiClient, &httpClient, &simpleOled, &rsaSignature);

void setup()
{
    Serial.begin(115200);
    ss.begin(9600);
    httpClient.setHeaders(&headers);

    wifiClient.begin();

    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
    {
        Serial.println(F("SSD1306 allocation failed"));
    }

    gpsCar.begin();
}

void loop()
{
    gpsCar.loop();
}

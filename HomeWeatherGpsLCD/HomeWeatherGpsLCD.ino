#include <Arduino.h>
#include <stdlib.h>
// #include <esp_display_panel.hpp>

#include <lvgl.h>
#include "lvgl_v8_port.h"

#include <WifiClientEsp32.h>
#include <WiFiClientSecure.h>
#include <HttpClientEsp32.h>
#include <HomeLvgl.h>
#include <BankGovCurrency.h>
#include "definitions.h"

using namespace esp_panel::drivers;
using namespace esp_panel::board;

const char *wifiSsid = STASSID;
const char *wifiPassword = STAPSK;
const char *host = HOST;
const char *port = PORT;
const char *url = URL;
const char *ntpServer = NTP_SERVER;
const long gmtOffset = GMT_OFFSET;
const int dayLightOffset = DAY_LIGHT_OFFSET;

const char *openWeatherHost = OPEN_WEATHER_HOST;
const char *openWeatherUrl = OPEN_WEATHER_URL;
const char *openWeatherPort = OPEN_WEATHER_PORT;
const char *openWeatherApiKey = OPEN_WEATHER_API_KEY;
char *openWeatherLat = OPEN_WEATHER_LAT;
char *openWeatherLng = OPEN_WEATHER_LNG;
char *endptr;
double homeLatitude = strtod(OPEN_WEATHER_LAT, &endptr);
double homeLongitude = strtod(OPEN_WEATHER_LNG, &endptr);

const char *bankCurrencyHost = BANK_CURRENCY_HOST;
const char *bankCurrencyUrl = BANK_CURRENCY_URL;
const char *bankCurrencyPort = BANK_CURRENCY_PORT;

SimpleTimeout ntpTimer(1000);
SimpleTimeout openWeatherTimer(15 * 60 * 1000);
SimpleTimeout bankCurrencyTimer(15 * 60 * 1000);

WifiClientEsp32 wifiClient(wifiSsid, wifiPassword);
HttpClientEsp32 httpClient(host, url, port, wifiClient.getClient());
HttpClientEsp32 httpClientOW(openWeatherHost, openWeatherUrl, openWeatherPort, wifiClient.getClient());
HttpClientEsp32 httpClientBankCurrency(bankCurrencyHost, bankCurrencyUrl, wifiClient.getSecureClient());

OpenWeather openWeather(&httpClientOW, &openWeatherTimer, openWeatherApiKey);
BankGovCurrency bankCurrency(&bankCurrencyTimer, &httpClientBankCurrency);
NtpTime ntpTime(&ntpTimer, ntpServer, gmtOffset, dayLightOffset);
HomeLvgl mylvgl(&wifiClient, &httpClient, &ntpTime, &openWeather, homeLatitude, homeLongitude);
void setup()
{
    Serial.begin(115200);
    openWeather.setCoords(openWeatherLat, openWeatherLng);
    openWeather.setCount(mylvgl.getWeatherTileCount());
    wifiClient.begin();
    wifiClient.setInsecure();
    Serial.println("Initializing board");
    Board *board = new Board();
    board->init();
    bankCurrency.begin();

#if LVGL_PORT_AVOID_TEARING_MODE
    auto lcd = board->getLCD();
    // When avoid tearing function is enabled, the frame buffer number should be set in the board driver
    lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB && CONFIG_IDF_TARGET_ESP32S3
    auto lcd_bus = lcd->getBus();
    /**
     * As the anti-tearing feature typically consumes more PSRAM bandwidth, for the ESP32-S3, we need to utilize the
     * "bounce buffer" functionality to enhance the RGB data bandwidth.
     * This feature will consume `bounce_buffer_size * bytes_per_pixel * 2` of SRAM memory.
     */
    if (lcd_bus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB)
    {
        static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
    }
#endif
#endif
    assert(board->begin());

    Serial.println("Initializing LVGL");
    lvgl_port_init(board->getLCD(), board->getTouch());

    Serial.println("Creating UI");
    /* Lock the mutex due to the LVGL APIs are not thread-safe */
    lvgl_port_lock(-1);
    mylvgl.begin();
    lvgl_port_unlock();
    mylvgl.setDefaultText();
}

void loop()
{
    // Serial.println("IDLE loop");
    mylvgl.loop();
    bankCurrency.loop();
    delay(1000);
}
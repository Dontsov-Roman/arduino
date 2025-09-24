#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>
#include <RoomLightSerial.h>
#include <RoomLightCommands.h>
#include <RoomLightServerMediator.h>
#include <ESP8266WebServer.h>
#include "definitions.h"

const char *ssid = STASSID;
const char *password = STAPSK;
const String token = AUTH_TOKEN;
const String thingId = THING_ID;

SoftwareSerial softwareSerial(D5, D7); // RX, TX
TransferStruct transferStruct;
RoomLightSerial roomSerial(&softwareSerial);
ESP8266WebServer server(80);
RoomLightServerMediator mediator(&roomSerial, &server, token, thingId);

void setup()
{
  Serial.begin(SERIAL_BEGIN);

  softwareSerial.begin(SOFTWARE_SERIAL_BEGIN);
  softwareSerial.setTimeout(SOFTWARE_SERIAL_TIMEOUT);
  mediator.begin(ssid, password);
}

void loop()
{
  mediator.toggle();
  // delay(GLOBAL_DELAY);
}

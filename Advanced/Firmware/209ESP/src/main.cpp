#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "keys.h"
#include "../lib/wireless.h"

void setup() {
  Serial.begin(9600);
  setupWifi();

  connectWifi(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  getWifiStatus();

  delay(5000);

  sendJSONReading(1, 230000, 500, 11500, 1000, SERVER_URL, APIKEY);
}

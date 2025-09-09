#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "keys.h"
#include "../lib/wireless.h"

#define SEQ 0
#define RMS_V 1000
#define RMS_C 100
#define AVG_P 10000
#define V_Points "1,2,3,2,1,2,3,2,1,2"
#define C_Points "5,6,7,8,9,0,1,2,3,4"
#define P_Points "1,2,3,4,4,4,4,4,4,4"
#define TIME     "1,2,3,4,5,6,7,8,9,10"

void setup() {
  Serial.begin(9600);
  setupWifi();

  connectWifi(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  getWifiStatus();

  delay(5000);

  sendJSONReading(SEQ, RMS_V, RMS_C, AVG_P, V_Points, C_Points, P_Points, TIME, SERVER_URL, APIKEY);
}

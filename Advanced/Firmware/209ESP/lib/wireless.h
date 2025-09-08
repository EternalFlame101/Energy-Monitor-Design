#ifndef WIRELESS_H
#define WIRELESS_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "cJSON.h"

void setupWifi();

void connectWifi(const char* ssid, const char* password);

void getWifiStatus();

void sendJSON(int buffer[40]);

void sendJSONReading(int seq, int vrms_mV, int irms_mA, int pavg_cW, int t_ms, const char* server, const char* apiKey);

void recieveUART(); // to be implemented later

#endif // WIRELESS_H
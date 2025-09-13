#ifndef WIRELESS_H
#define WIRELESS_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "cJSON.h"

#define MAX_POINTS_LEN 1500

struct UARTReading {
    int vrms_mV;
    int irms_mA;
    int pavg_cW;
    char voltagePoints[MAX_POINTS_LEN];
    char currentPoints[MAX_POINTS_LEN];
    char powerPoints[MAX_POINTS_LEN];
    char timePoints[MAX_POINTS_LEN];
};

void setupWifi();

void connectWifi(const char* ssid, const char* password);

bool getWifiStatus();

void sendJSONReading(int seq, int vrms_mV, int irms_mA, int pavg_cW,
     const char* voltagePoints, const char* currentPoints,
     const char* powerPoints, const char* time,
     const char* server, const char* apiKey);

bool readLine(char* buf, size_t bufLen);

bool readUARTReading(UARTReading &reading);

#endif // WIRELESS_H
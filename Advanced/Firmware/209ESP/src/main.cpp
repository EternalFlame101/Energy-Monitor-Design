#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <math.h>

#include "keys.h"
#include "../lib/wireless.h"

#define SEQ_START 0
// #define RMS_V 230000  // example Vrms in mV
// #define RMS_C 500     // example Irms in mA
// #define AVG_P 1200    // example average power in cW

#define MAX_TIME_LEN 256 

// State
int seq = SEQ_START;

// Generate a time string starting from startValue, count numbers
void generateTimePoints(char* buf, size_t bufLen, int startValue, int count) {
    int pos = 0;
    for (int i = 0; i < count; i++) {
        int n = snprintf(buf + pos, bufLen - pos, "%d%s", startValue + i, (i == count - 1) ? "" : ",");
        pos += n;
        if (pos >= bufLen) break;
    }
}

static UARTReading reading;

void setup() {
  Serial.begin(9600);

  delay(1000);

  Serial.println("Beginning setup");

  setupWifi();
  connectWifi(WIFI_SSID, WIFI_PASSWORD);

  Serial.println("Ending setup");

  delay(1000);
}

void loop() {
  char timePoints[MAX_TIME_LEN];

  if (!getWifiStatus()) WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  generateTimePoints(timePoints, sizeof(timePoints), seq * 40 + 1, 40);

  if (readUARTReading(reading)) {
    Serial.println("Received reading:");
    Serial.printf("Seq: %d, Vrms: %d, Irms: %d, Pavg: %d\n", reading.vrms_mV, reading.irms_mA, reading.pavg_cW);
    Serial.printf("Voltage points: %s\n", reading.voltagePoints);
    Serial.printf("Current points: %s\n", reading.currentPoints);
    Serial.printf("Power points: %s\n", reading.powerPoints);

    // Send JSON
    sendJSONReading(seq, reading.vrms_mV, reading.irms_mA, reading.pavg_cW,
                    reading.voltagePoints, reading.currentPoints, reading.powerPoints,
                    timePoints, SERVER_URL, APIKEY);
  }

  //delay(50); // wait between posts
}

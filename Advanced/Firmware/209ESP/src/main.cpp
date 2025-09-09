#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <math.h>

#include "keys.h"
#include "../lib/wireless.h"

#define SEQ_START 0
#define RMS_V 230000  // example Vrms in mV
#define RMS_C 500     // example Irms in mA
#define AVG_P 1200    // example average power in cW

// --- Config ---
const int NUM_POINTS = 20;   // number of samples per POST
const float FREQ = 1.0;      // sine frequency (Hz)
const float SAMPLE_RATE = 100.0; // samples per second

// State
int seq = SEQ_START;
unsigned long sampleIndex = 0;

void setup() {
  Serial.begin(115200);
  setupWifi();
  connectWifi(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  getWifiStatus();

  // Buffers to hold CSV strings
  String vStr, cStr, pStr, tStr;

  // Generate NUM_POINTS samples
  for (int i = 0; i < NUM_POINTS; i++) {
    float t = sampleIndex / SAMPLE_RATE;  // time in seconds

    // Generate sine waves with different amplitude/phase
    float v = 325.0 * sin(2 * PI * FREQ * t);         // ~230 Vrms sine
    float c = 10.0  * sin(2 * PI * FREQ * t + PI/4);  // shifted current
    float p = v * c / 100.0;                          // fake power

    // Append to CSV strings
    vStr += String((int)v);
    cStr += String((int)c);
    pStr += String((int)p);
    tStr += String((int)(t * 1000));  // time in ms

    if (i < NUM_POINTS - 1) {
      vStr += ",";
      cStr += ",";
      pStr += ",";
      tStr += ",";
    }

    sampleIndex++;
  }

  // Send JSON
  sendJSONReading(seq++, RMS_V, RMS_C, AVG_P,
                  vStr.c_str(), cStr.c_str(), pStr.c_str(), tStr.c_str(),
                  SERVER_URL, APIKEY);

  delay(5000); // wait between posts
}

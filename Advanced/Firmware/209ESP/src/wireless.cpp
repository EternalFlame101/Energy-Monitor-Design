#include "../lib/wireless.h"

void setupWifi(){
    // setup station mode
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
}

void connectWifi(const char* ssid, const char* password){
    // WiFi.scanNetworks will return the number of networks found
    int n = WiFi.scanNetworks();
    Serial.println("scan done");

    if (n == 0) {
        Serial.println("no networks found");
    } else {
        Serial.print(n);
        Serial.println(" networks found");
        for (int i = 0; i < n; ++i) {
        // Print SSID and RSSI for each network found
        Serial.print(i + 1);
        Serial.print(": ");
        Serial.print(WiFi.SSID(i));
        Serial.print(" (");
        Serial.print(WiFi.RSSI(i));
        Serial.print(")");
        Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN)?" ":"*");
        delay(10);
        }
    }

    WiFi.begin(ssid, password);
}

void getWifiStatus(){
    if (WiFi.status() != WL_CONNECTED){
        Serial.print("WiFi not connected!");
    }else{
        Serial.println("WiFi Connected");
    }
}

void sendJSONArray(int buffer[40], const char* server) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected!");
        return;
    }

    // Create JSON array
    cJSON *jsonArray = cJSON_CreateArray();
    for (int i = 0; i < 40; i++) {
        cJSON_AddItemToArray(jsonArray, cJSON_CreateNumber(buffer[i]));
    }

    // Convert JSON to string
    char* jsonString = cJSON_PrintUnformatted(jsonArray);

    // Send HTTP POST
    HTTPClient http;
    http.begin(server);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(jsonString);
    if (httpResponseCode > 0) {
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
        Serial.println(http.getString());  // Optional: response body
    } else {
        Serial.print("Error on sending POST: ");
        Serial.println(httpResponseCode);
    }

    // Cleanup
    http.end();
    free(jsonString);
    cJSON_Delete(jsonArray);
}

void sendJSONReading(int seq, int vrms_mV, int irms_mA, int pavg_cW, int t_ms, const char* server, const char* apiKey) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected!");
        return;
    }

    // Create root JSON object
    cJSON *root = cJSON_CreateObject();
    if (!root) return;

    cJSON_AddStringToObject(root, "device", "esp32-1");  // change device ID
    cJSON_AddNumberToObject(root, "seq", seq);
    cJSON_AddNumberToObject(root, "vrms_mV", vrms_mV);
    cJSON_AddNumberToObject(root, "irms_mA", irms_mA);
    cJSON_AddNumberToObject(root, "pavg_cW", pavg_cW);
    cJSON_AddNumberToObject(root, "t_ms", t_ms);

    char *jsonString = cJSON_PrintUnformatted(root);

    // Send HTTP POST
    HTTPClient http;
    http.begin(server);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Auth", apiKey);  // match Flask header

    int httpCode = http.POST(jsonString);
    if (httpCode > 0) {
        Serial.print("POST response: ");
        Serial.println(httpCode);
        Serial.println(http.getString());
    } else {
        Serial.print("POST failed: ");
        Serial.println(httpCode);
    }

    http.end();
    free(jsonString);
    cJSON_Delete(root);
}

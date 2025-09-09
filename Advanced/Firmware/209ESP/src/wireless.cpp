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

void sendJSONReading(int seq, int vrms_mV, int irms_mA, int pavg_cW,
     const char* voltagePoints, const char* currentPoints, 
     const char* powerPoints, const char* time,
     const char* server, const char* apiKey){

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected!");
        return;
    }

    // Create root JSON object
    cJSON *root = cJSON_CreateObject();
    if (!root) return;

    cJSON_AddStringToObject(root, "device", "esp32-1");  
    cJSON_AddNumberToObject(root, "seq", seq);
    cJSON_AddNumberToObject(root, "vrms_mV", vrms_mV);
    cJSON_AddNumberToObject(root, "irms_mA", irms_mA);
    cJSON_AddNumberToObject(root, "pavg_cW", pavg_cW);

    // --- Add arrays ---
    cJSON *vArr = cJSON_CreateIntArray((int*)nullptr, 0); // placeholder
    cJSON *iArr = cJSON_CreateIntArray((int*)nullptr, 0);
    cJSON *pArr = cJSON_CreateIntArray((int*)nullptr, 0);
    cJSON *tArr = cJSON_CreateIntArray((int*)nullptr, 0);

    // Helper to parse CSV strings into cJSON array
    auto parseCSV = [](const char* str, cJSON* arr) {
        char buf[128];
        strncpy(buf, str, sizeof(buf));
        buf[sizeof(buf)-1] = '\0';
        char* token = strtok(buf, ",");
        while (token) {
            cJSON_AddNumberToObject(arr, "", atoi(token)); // use AddItemToArray instead
            cJSON_AddItemToArray(arr, cJSON_CreateNumber(atoi(token)));
            token = strtok(NULL, ",");
        }
    };

    parseCSV(voltagePoints, vArr);
    parseCSV(currentPoints, iArr);
    parseCSV(powerPoints, pArr);
    parseCSV(time, tArr);

    cJSON_AddItemToObject(root, "voltagePoints", vArr);
    cJSON_AddItemToObject(root, "currentPoints", iArr);
    cJSON_AddItemToObject(root, "powerPoints", pArr);
    cJSON_AddItemToObject(root, "time", tArr);

    char *jsonString = cJSON_PrintUnformatted(root);

    // Send HTTP POST
    HTTPClient http;
    http.begin(server);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Auth", apiKey);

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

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

bool getWifiStatus(){
    if (WiFi.status() != WL_CONNECTED){
        Serial.print("WiFi not connected!");
        return false;
    }else{
        Serial.println("WiFi Connected");
        return true;
    }
}

void sendJSONReading(int seq, int vrms_mV, int irms_mA, int pavg_cW,
     const char* voltagePoints, const char* currentPoints, 
     const char* powerPoints, const char* timePoints,
     const char* server, const char* apiKey) {

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected!");
        return;
    }

    cJSON *root = cJSON_CreateObject();
    if (!root) return;

    cJSON_AddStringToObject(root, "device", "esp32-1");  
    cJSON_AddNumberToObject(root, "seq", seq);
    cJSON_AddNumberToObject(root, "vrms_mV", vrms_mV);
    cJSON_AddNumberToObject(root, "irms_mA", irms_mA);
    cJSON_AddNumberToObject(root, "pavg_cW", pavg_cW);

    // Create empty arrays
    cJSON *vArr = cJSON_CreateArray();
    cJSON *iArr = cJSON_CreateArray();
    cJSON *pArr = cJSON_CreateArray();
    cJSON *tArr = cJSON_CreateArray();

    auto parseCSV = [](const char* str, cJSON* arr) {
        char buf[256];
        strncpy(buf, str, sizeof(buf));
        buf[sizeof(buf)-1] = '\0';
        char* token = strtok(buf, ",");
        while (token) {
            cJSON_AddItemToArray(arr, cJSON_CreateNumber(atoi(token)));
            token = strtok(NULL, ",");
        }
    };

    parseCSV(voltagePoints, vArr);
    parseCSV(currentPoints, iArr);
    parseCSV(powerPoints, pArr);
    parseCSV(timePoints, tArr);

    cJSON_AddItemToObject(root, "voltagePoints", vArr);
    cJSON_AddItemToObject(root, "currentPoints", iArr);
    cJSON_AddItemToObject(root, "powerPoints", pArr);
    cJSON_AddItemToObject(root, "timePoints", tArr);

    char *jsonString = cJSON_PrintUnformatted(root);
    Serial.println("DEBUG JSON payload:");
    //Serial.println(jsonString);

    HTTPClient http;
    http.begin(server);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Auth", apiKey);

    int httpCode = http.POST(jsonString);
    if (httpCode > 0) {
        Serial.printf("POST response: %d\n", httpCode);
        Serial.println(http.getString());
    } else {
        Serial.printf("POST failed: %d\n", httpCode);
    }

    http.end();
    cJSON_free(jsonString);
    cJSON_Delete(root);

    seq++;
}

bool readLine(char* buf, size_t bufLen) {
    size_t idx = 0;
    while (true) {
        if (Serial.available() > 0) {
            char c = Serial.read();
            if (c == '\n') {
                buf[idx] = '\0';
                return true;
            } else {
                if (idx < bufLen - 1) {
                    buf[idx++] = c;
                }
            }
        }
    }
}

bool readUARTReading(UARTReading &reading) {
    char line[MAX_POINTS_LEN];

    // Read numeric values
    // Read vrms_mV
    if (!readLine(line, sizeof(line))) return false;
    reading.vrms_mV = atoi(line);   // Convert string to int

    // Read irms_mA
    if (!readLine(line, sizeof(line))) return false;
    reading.irms_mA = atoi(line);   // Convert string to int

    // Read pavg_cW
    if (!readLine(line, sizeof(line))) return false;
    reading.pavg_cW = atoi(line);   // Convert string to int

    // Read points values
    if (!readLine(line, sizeof(line))) return false;
    strncpy(reading.voltagePoints, line, MAX_POINTS_LEN);

    if (!readLine(line, sizeof(line))) return false;
    strncpy(reading.currentPoints, line, MAX_POINTS_LEN);

    if (!readLine(line, sizeof(line))) return false;
    strncpy(reading.powerPoints, line, MAX_POINTS_LEN);

    if (!readLine(line, sizeof(line))) return false;
    strncpy(reading.timePoints, line, MAX_POINTS_LEN);

    return true;
}
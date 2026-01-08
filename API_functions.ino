void API_task() {
    //
    if(digitalRead(recall_token_pin) == LOW){
        recallToken();
    }else if(digitalRead(next_token_pin) == LOW){
        callNextPatient();
    }
    // }else if(digitalRead(next_token_pin) == HIGH){
    //     LOG("next token not pressed");
    // }else if(digitalRead(recall_token_pin) == HIGH){
    //     LOG("recall token not pressed");
    // }
}

static void sendHttpRequest(SSLClient& httpClient,
                            const char* host,
                            uint16_t port,
                            const char* method,
                            const char* path,
                            const char* contentType,
                            const char* body) {

    Serial.println("\n[" + String(method) + " URL] https://" + host + path);

    httpClient.setTimeout(15000);

    if (!httpClient.connect(host, port)) {
        Serial.println("[HTTP] Connection failed");
        return;
    }

    // ---- Send request ----
    httpClient.printf("%s %s HTTP/1.1\r\n", method, path);
    httpClient.printf("Host: %s\r\n", host);
    httpClient.println("User-Agent: ESP32-SSLClient");
    httpClient.println("Accept: */*");
    httpClient.println("Connection: close");   // ⭐ IMPORTANT
    
    if (body && body[0]) {
        httpClient.printf("Content-Type: %s\r\n",
                          contentType ? contentType : "application/json");
        httpClient.printf("Content-Length: %d\r\n", strlen(body));
        httpClient.println();
        httpClient.print(body);
    } else {
        httpClient.println("Content-Length: 0");
        httpClient.println();
    }

    httpClient.flush();
    Serial.println("[HTTP SEND] ok");

    // ---- Read response ----
    uint32_t lastData = millis();
    bool headersEnded = false;
    char statusLine[96] = {0};
    uint8_t idx = 0;
    uint32_t headerMatch = 0;

    while (millis() - lastData < 5000) {   // ⏱ max wait 5 sec
        while (httpClient.available()) {
            char c = httpClient.read();
            lastData = millis();

            if (!headersEnded) {
                if (c == '\n' && idx < sizeof(statusLine) - 1) {
                    statusLine[idx] = '\0';
                    Serial.println("[HTTP RESPONSE] " + String(statusLine));
                }
                if (c != '\r' && idx < sizeof(statusLine) - 1) {
                    statusLine[idx++] = c;
                }

                headerMatch = (headerMatch << 8) | (uint8_t)c;
                if (headerMatch == 0x0D0A0D0AUL) {
                    headersEnded = true;
                    Serial.println("[ BODY ]");
                }
            } else {
                Serial.write(c);
                handle_incoming_data(c);
            }
        }

        if (!httpClient.connected()) break;
        delay(5);
    }

    httpClient.stop();
    Serial.println("\n[HTTP DONE]");
}

void handle_incoming_data(char c) {
    static String chunkLine = "";
    static int chunkSize = -1;
    static int bytesRead = 0;
    static String responseBody = "";

    // Reading chunk size line
    if (chunkSize < 0) {
        if (c == '\n') {
            chunkSize = strtol(chunkLine.c_str(), NULL, 16);
            chunkLine = "";
            bytesRead = 0;

            if (chunkSize == 0) {
                // End of body
                Serial.println("\n[JSON COMPLETE]");
                Serial.println(responseBody);
                process_json(responseBody);
            }
        } else if (c != '\r') {
            chunkLine += c;
        }
        return;
    }

    // Reading chunk data
    if (bytesRead < chunkSize) {
        responseBody += c;
        bytesRead++;
        return;
    }

    // Skip trailing CRLF after chunk
    if (bytesRead >= chunkSize) {
        if (c == '\n') {
            chunkSize = -1;
        }
    }
}
void process_json(const String& json) {
    Serial.println("[PROCESSING JSON]");
    Serial.println(json);

    // Example (ArduinoJson)
    /*
    StaticJsonDocument<256> doc;
    deserializeJson(doc, json);
    const char* msg = doc["message"];
    int id = doc["id"];
    */
}


String mac = WiFi.macAddress();
uint32_t currentToken = 0;

void registerDevice() {
    LOG("registering device");
    int8_t rssi = WiFi.RSSI();
    String ssid = WiFi.SSID();
    StaticJsonDocument<256> doc;
    doc["command"] = "register";
    doc["macId"] = mac;
    doc["Rssi"] = rssi;
    doc["ssid"] = ssid;
    char buffer[27];
    getCurrentDateTimeISO8601(buffer);
    doc["timestamp"] = buffer;
    char body[256];
    serializeJson(doc, body);
    LOG(body);
    sendHttpRequest(client, device_essentials.API_HOST, 443, "POST", "/api/v1/users/register", "application/json", body);
}

//{"macId":"A8:42:E3:5B:12:28","Rssi":-58,"ssid":"AiZo_TeQ","timestamp":"2026-01-06T13:56:030Z"}

void callNextPatient() {
    StaticJsonDocument<128> doc;
    doc["command"] = "callnext";
    doc["currentToken"] = device_state.token_number;    
    doc["macId"] = mac;
    char buffer[27];
    getCurrentDateTimeISO8601(buffer);
    doc["timestamp"] = buffer;

    char body[128];
    serializeJson(doc, body);
    LOG(body);
    sendHttpRequest(client, device_essentials.API_HOST, 443, "GET", "/api/v1/users/callnext", nullptr, nullptr);
}

void recallToken() {
    StaticJsonDocument<128> doc;
    doc["command"] = "recalltoken";
    doc["currentToken"] = device_state.token_number;
    doc["macId"] = mac;
    char buffer[27];
    getCurrentDateTimeISO8601(buffer);
    doc["timestamp"] = buffer;
    char body[128];
    serializeJson(doc, body);
    LOG(body);
    sendHttpRequest(client, device_essentials.API_HOST, 443, "POST", "/api/v1/users/recalltoken", "application/json", body);
}

/*

//dummy json 
1.register
{
    "mac": "mac",
    "rssi": "rssi",
    "ssid": "ssid",
    "timestamp": "timestamp"
}

2.call next patient
{
    "currentToken": "currentToken",
    "mac": "mac",
    "timestamp": "timestamp"
}

3.recall token
{
    "currentToken": "currentToken",
    "mac": "mac",
    "timestamp": "timestamp"
}

*/
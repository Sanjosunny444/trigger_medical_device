

//adding these bools to avoid multiple triggers on button hold
bool is_recall_button_released = true;
bool is_next_button_released = true;

void API_task() {
    bool recallState = digitalRead(recall_token_pin);
    bool nextState   = digitalRead(next_token_pin);

    // Recall button
    if (recallState == LOW && is_recall_button_released) {
        recallToken();
        is_recall_button_released = false;
    }
    if (recallState == HIGH) {
        is_recall_button_released = true;
    }

    // Next button
    if (nextState == LOW && is_next_button_released) {
        callNextPatient();
        is_next_button_released = false;
    }
    if (nextState == HIGH) {
        is_next_button_released = true;
    }
}

static void sendHttpRequest(SSLClient& httpClient,
                            const char* host,
                            uint16_t port,
                            const char* method,
                            const char* path,
                            const char* contentType,
                            const char* body) {

    httpClient.setTimeout(15000);

    if (!httpClient.connect(host, port)) {
        return;
    }

    httpClient.printf("%s %s HTTP/1.1\r\n", method, path);
    httpClient.printf("Host: %s\r\n", host);
    httpClient.println("User-Agent: ESP32-SSLClient");
    httpClient.println("Accept: application/json");
    httpClient.println("Connection: close");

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

    char response[1024];
    size_t respLen = 0;
    bool bodyStarted = false;

    uint32_t lastData = millis();
    while (millis() - lastData < 5000) {
        while (httpClient.available()) {
            char c = httpClient.read();
            lastData = millis();

            if (!bodyStarted) {
                static uint32_t match = 0;
                match = (match << 8) | (uint8_t)c;
                if (match == 0x0D0A0D0AUL) {
                    bodyStarted = true;
                }
            } else {
                if (respLen < sizeof(response) - 1) {
                    response[respLen++] = c;
                }
            }
        }
        if (!httpClient.connected()) break;
    }

    httpClient.stop();
    response[respLen] = '\0';   // ✅ null-terminate

    // ---- Remove chunk size line (e.g. "2c\r\n") ----
    char* jsonStart = strchr(response, '\n');
    if (jsonStart) {
        jsonStart++; // skip newline
    } else {
        jsonStart = response;
    }

    // ---- Remove trailing "\n0" or "\r\n0" ----
    char* endMarker = strstr(jsonStart, "\n0");
    if (endMarker) {
        *endMarker = '\0';
    }

    process_json(jsonStart);
}
//{"command":"register_device","message":"Device registered successfully"}
//{ command : 'call_next', message: 'Patient called successfully', token_number: token_number + 1 });
void process_json(const char* json) {
    LOG("\njson:\n%s\n", json);

    StaticJsonDocument<2048> doc;
    DeserializationError err = deserializeJson(doc, json);

    if (err) {
        LOG("JSON parse failed: %s", err.c_str());
        return;
    }

    // Check if command exists
    if (!doc.containsKey("command")) {
        LOG("No command field in JSON");
        return;
    }

    const char* command = doc["command"];
    if (!command) {
        LOG("command is null");
        return;
    }

    LOG("command: %s", command);

    if (strcmp(command, "register") == 0) {
        LOG("Device registered successfully");
        device_state.counter_number = doc["counter_number"] | 0;
        for (int i = 1; i <= 10; i++) {  // blink 3 times
            showTokenShiftUI(i*10);
            delay(100);
        }
        showTokenInfoCard(device_state.token_number, device_state.counter_number);

    } else if (strcmp(command, "callnext") == 0) {
        device_state.token_number   = doc["token_number"] | 0;
        device_state.counter_number = doc["counter_number"] | 0;
        if(device_state.token_number == 0 && device_state.counter_number == 0){ //if token and counter are zero, then no patient is called
            return;
        }
        LOG("next patient called");
        LOG("token and counter is : %d %d",
            device_state.token_number,
            device_state.counter_number);
            for (int i = 1; i <= 10; i++) {  
            showTokenShiftUI(i*10);
            delay(100);
        }
        showTokenInfoCard(device_state.token_number, device_state.counter_number);

    } else if (strcmp(command, "recalltoken") == 0) {
        // device_state.token_number   = doc["token_number"] | 0;
        // device_state.counter_number = doc["counter_number"] | 0;
        LOG("token recalled");
        LOG("token and counter is : %d %d",
            device_state.token_number,
            device_state.counter_number);
        // for (int i = 0 ; i <= 10; i++) {
        //     showTokenShiftUI(i*10);
        //     delay(100);
        // }
        // showTokenInfoCard(device_state.token_number, device_state.counter_number);

    } else {
        LOG("unknown command: %s", command);
    }
}




String mac = WiFi.macAddress();
uint32_t currentToken = 0;

void registerDevice() {
    LOG("registering device");
    int8_t rssi = WiFi.RSSI();// range of wifi maybe helps in debugging connectivity issues
    String ssid = WiFi.SSID();// ssid of wifi maybe helps in load balancing if multiple APs are there.
    StaticJsonDocument<256> doc;
    doc["command"] = "register";
    doc["macId"] = mac; //mac address is string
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

//{ "command": "register", "mac": "mac", "rssi": "rssi", "ssid": "ssid", "timestamp": "timestamp" }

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

// { "command": "callnext", "currentToken": "currentToken", "mac": "mac", "timestamp": "timestamp" }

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

// { "command": "recalltoken", "currentToken": "currentToken", "mac": "mac", "timestamp": "timestamp" }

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
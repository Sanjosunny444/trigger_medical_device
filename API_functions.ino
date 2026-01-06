void API_task() {
    
    // e.g., Send periodic data to cloud API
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
            }
        }

        if (!httpClient.connected()) break;
        delay(5);
    }

    httpClient.stop();
    Serial.println("\n[HTTP DONE]");
}

void API_task() {

    // e.g., Send periodic data to cloud API
}

// static void sendHttpRequest(SSLClient& httpClient, const char* host, uint16_t port,
//                             const char* method, const char* path, const char* contentType, const char* body) {
//     Serial.println("\n[" + String(method) + " URL] https://" + String(host) + String(path));

//     httpClient.setTimeout(25000);
//     if (!httpClient.connect(host, port)) {
//         Serial.println("[" + String(method) + "] Connection failed");
//         return;
//     }
//     Serial.println("[" + String(method) + " SEND] ok");

//     // Send HTTP request
//     httpClient.printf("%s %s HTTP/1.1\r\n", method, path);
//     httpClient.printf("Host: %s\r\n", host);
//     httpClient.println("User-Agent: ESP32-SSLClient");
//     httpClient.println("Accept: */*");
//     httpClient.println("Accept-Encoding: identity");
//     if (body && body[0]) {
//         httpClient.printf("Content-Type: %s\r\n", contentType ? contentType : "application/json");
//         httpClient.printf("Content-Length: %d\r\n", strlen(body));
//         httpClient.println();
//         httpClient.print(body);
//     } else {
//         httpClient.println("Content-Length: 0");
//         httpClient.println();
//     }
//     httpClient.flush();

//     // Read response
//     bool statusPrinted = false, headersEnded = false;
//     char statusLine[96] = {0};
//     size_t statusIdx = 0;
//     uint32_t headerMatch = 0;

//     while (true) {
//         int avail = httpClient.available();
//         if (avail > 0) {
//             for (int i = 0; i < avail; i++) {
//                 char c = httpClient.read();
//                 if (!statusPrinted) {
//                     if (c == '\n') {
//                         statusLine[statusIdx] = '\0';
//                         Serial.println("[" + String(method) + " RESPONSE] " + String(statusLine));
//                         statusPrinted = true;
//                     } else if (c != '\r' && statusIdx < sizeof(statusLine) - 1) {
//                         statusLine[statusIdx++] = c;
//                     }
//                     continue;
//                 }
//                 if (!headersEnded) {
//                     headerMatch = (headerMatch << 8) | (uint8_t)c;
//                     if (headerMatch == 0x0D0A0D0AUL) {
//                         headersEnded = true;
//                         Serial.println("[ BODY ]");
//                     }
//                     continue;
//                 }
//                 Serial.write(c);
//             }
//         } else {
//             if (!httpClient.connected()) break;
//             delay(10);
//         }
//     }

//     httpClient.stop();
//     Serial.println("\n[ DONE ]");
// }
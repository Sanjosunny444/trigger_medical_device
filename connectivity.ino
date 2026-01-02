



void connectivity_task() {
    LOG("connectivity_task running");
    if(device_state.connection_state == not_connected || device_state.connection_state == wifi_connection){ //if not set or wifi
        device_state.connection_state = wifi_connection;// default to wifi
        //check if wifi task is already enabled
        if(!tWiFi.isEnabled()){
            tWiFi.enable();
        }
    }else if(device_state.connection_state == ethernet_connection){
        LOG("switching to ethernet state");
        LOG("device_state.connection_state: %d", device_state.connection_state);
        tWiFi.disable();
        device_state.connection_state = 2;
        tEthernet.enable();
    }
    // Coordination logic (e.g., check overall connectivity state)
}

void wifi_task() {
    //Serial.println("wifi_task running");
    if (WiFi.status() != WL_CONNECTED) {
        if(!is_wifi_initialized ){
            if(wait_for_10_seconds == 0){
            wifi_intialize();
            }else{
                Serial.print(".");
                wait_for_10_seconds--;
            }
        }
    }else{
        Serial.println("Connected to WiFi");
        is_wifi_initialized = true;
        inAPMode = false;
    }
}

void wifi_intialize() {
    String ssid = NVS.getString("wifi_ssid");
    String password = NVS.getString("wifi_password");
    Serial.println("wifi ssid and password: " + ssid + " " + password);
    //check if ssid and password existing in NVS
    if(wait_for_10_seconds != 0 && (ssid != "" || password != "")){
        wait_for_10_seconds --;
    }else if(WiFi.status() != WL_CONNECTED && wait_for_10_seconds == 0 && is_wifi_initialized){
        device_state.connection_state = ethernet_connection;
        Serial.println("switching to ethernet state as wifi  not connected");
        startAPMode();
    }
    if (ssid != "" && password != "" && wait_for_10_seconds == 0) {
        WiFi.mode(WIFI_STA);
        WiFi.begin(ssid.c_str(), password.c_str());
        Serial.print("Connecting to WiFi ");
        wait_for_10_seconds = 10;
    }else if(wait_for_10_seconds == 0){
        Serial.println("No wifi credentials found in NVS");
        is_wifi_initialized = true;
        startAPMode();
        Serial.println("swiasdching to ethernet state");
        device_state.connection_state = ethernet_connection;
    }
}

void ethernet_task() {
    Serial.println("ethernet_task running");
    // Add Ethernet logic (requires Ethernet library/hardware)
}
void startAPMode() {
    Serial.println("Starting AP mode...");
    inAPMode = true;
    WiFi.mode(WIFI_AP);
    String password_for_AP = "sanjo@123";
    WiFi.softAP("ESP32-Setup", password_for_AP.c_str()); // Open AP (no password)

    server.on("/", HTTP_GET, handleRoot);
    server.on("/", HTTP_POST, []() {
        if (server.hasArg("ssid") && server.hasArg("password")) {
            String ssid = server.arg("ssid");
            String password = server.arg("password");

            // Save to NVS
            NVS.setString("wifi_ssid", ssid);
            NVS.setString("wifi_password", password);
            // Respond with success
            server.send(200, "text/html", 
                "<html><body>"
                "<h3>Saved! Rebooting...</h3>"
                "<script>setTimeout(() => window.location.href='/', 3000);</script>"
                "</body></html>");

            delay(2000);
            device_state.connection_state = wifi_connection;
            ESP.restart(); // Reboot to apply new credentials
        } else {
            server.send(400, "text/plain", "Missing SSID or password");
        }
    });

    server.begin();
    Serial.println("AP mode started. Connect to 'ESP32-Setup' and visit 192.168.4.1");
}

void handleRoot() {
    String html = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>WiFi Setup</title>
  <style>body { font-family: Arial; text-align: center; background: #f0f0f0; }</style>
</head>
<body>
  <h2>ESP32 WiFi Manager</h2>
  <form method="post">
    <p><label>SSID:<br><input name="ssid" maxlength="30" required></label></p>
    <p><label>Password:<br><input name="password" maxlength="30" type="password"></label></p>
    <p><input type="submit" value="Save & Connect"></p>
  </form>
</body>
</html>
)rawliteral";
    server.send(200, "text/html", html);
}
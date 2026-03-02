



void connectivity_task() {
    //LOG("connectivity_task running");
    if(device_state.connection_state == not_connected || device_state.connection_state == wifi_connection){ //if not set or wifi
        device_state.connection_state = wifi_connection;// default to wifi
        //check if wifi task is already enabled
        if(!tWiFi.isEnabled()){
            tWiFi.enable();
            wait_for_10_seconds = 0;
            is_wifi_initialized = false;
        }
        if(tEthernet.isEnabled()){
          tEthernet.disable();  
        }
    }else if(device_state.connection_state == ethernet_connection){
        LOG("switching to ethernet state at connectivity task");
        tWiFi.disable();
        device_state.connection_state = 2;
        tEthernet.enable();
    }
}
void wifi_task() {
    //Serial.println("wifi_task running");
    if (WiFi.status() != WL_CONNECTED) {
            wifi_intialize();
    }else{
        // Serial.println("Connected to WiFi");
        if(!tTime.isEnabled()){
            tTime.enable();
            showWiFiStatusUI(true);
        }
        is_wifi_initialized = true;
        //inAPMode = false;
    }
}

void wifi_intialize() {
    String ssid = NVS.getString("wifi_ssid");
    String password = NVS.getString("wifi_password");
    Serial.println("wifi ssid and password: " + ssid + " " + password);
    if(ssid == "" || password == ""){ //case 1 : no wifi credentials -- go to ap mode and switch to ethernet 
    //ap mode will handle if in future wifi credentials are added (systems restarts)
        startAPMode();
        is_wifi_initialized = false;
        device_state.connection_state = ethernet_connection;
        return;
    }
    //case 2: wifi credentials found but wifi need time to connect
    //initilise with begin and then wait for 10 seconds if not connected then switch to ethernet
    if ( !is_wifi_initialized ){
        WiFi.mode(WIFI_STA);
        WiFi.begin(ssid.c_str(), password.c_str());
        is_wifi_initialized = true;
        LOG("Connecting to WiFi ");
        wait_for_10_seconds = 10;
    }else{
        wait_for_10_seconds --;
        LOG("wait_for_10_seconds: %d", wait_for_10_seconds);
        if(wait_for_10_seconds == 0){
            device_state.connection_state = ethernet_connection;
            Serial.println("switching to ethernet state as wifi  not connected");
            showErrorUI("Wifi not connected");
            startAPMode();
        }
    }
}

void ethernet_task() { //cuurently a dummy task
    LOG("ethernet_task running ");
    if(wait_for_10_seconds_2 <10){
        LOG("wait_for_10_seconds_2: %d ", wait_for_10_seconds_2);
        wait_for_10_seconds_2 ++;
    }else{
        device_state.connection_state = wifi_connection;
        Serial.println("switching to wifi state as ethernet not connected at ethernet task");
        tEthernet.disable();
    }
    // Add Ethernet logic (requires Ethernet library/hardware)
}
void startAPMode() {
    LOG("Starting AP mode...");
    inAPMode = true;
    WiFi.mode(WIFI_AP);
    String password_for_AP = "trigger@123";
    WiFi.softAP("ESP32-Setup", password_for_AP.c_str()); // Open AP (no password)

    server.on("/", HTTP_GET, handleRoot);
    server.on("/", HTTP_POST, []() {
       //check the  if the checkbox is ticked or not
        if(server.hasArg("set_api_host")){
                        if (server.hasArg("api_host")) {
                String host = server.arg("api_host");
                LOG("API host set to: " + host);
                NVS.setString("host",host);
                server.send(200, "text/html", 
                "<html><body>"
                "<h3>API host set to: " + host + "</h3>"
                "<script>setTimeout(() => window.location.href='/', 3000);</script>"
                "</body></html>");
            }
        }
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
    LOG("AP mode started. Connect to 'ESP32-Setup' and visit 192.168.4.1");
}

void handleRoot() {
    String html = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>WiFi Setup</title>
  <style>
    body { font-family: Arial; text-align: center; background: #f0f0f0; }
  </style>
</head>
<body>
  <h2>ESP32 WiFi Manager</h2>
  <form method="post">
    <p>
      <label>SSID:<br>
      <input name="ssid" maxlength="30" required></label>
    </p>

    <p>
      <label>Password:<br>
      <input name="password" maxlength="30" type="password"></label>
    </p>

    <hr>

    <p>
      <label>
        <input type="checkbox" name="set_api_host" value="1">
        Set API Host
      </label>
    </p>

    <p>
      <label>API Host:<br>
      <input name="api_host" maxlength="127"></label>
    </p>

    <p><input type="submit" value="Save & Connect"></p>
  </form>
</body>
</html>
)rawliteral";

    server.send(200, "text/html", html);
}

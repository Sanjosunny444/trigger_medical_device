#include "includes.h"
// Task definitions (enabled = false initially)
Task tConnectivity(20000, TASK_FOREVER, &connectivity_task, &ts, false);  // e.g., every 5s
Task tWiFi(2000, TASK_FOREVER, &wifi_task, &ts, false);
Task tEthernet(2000, TASK_FOREVER, &ethernet_task, &ts, false);
Task tAPI(500, TASK_FOREVER, &API_task, &ts, false);
Task tBLE(2000, TASK_FOREVER, &BLE_task, &ts, false);
Task tTime(1000, TASK_FOREVER, &Time_Task, &ts, false);
String host_dummy = "";
void setup() {
    Serial.begin(115200);  // Use 115200 for reliable logging
    LOG("Setup started.");
    NVS.begin();    
    NVS.getString("host", host_dummy);
    strncpy(device_essentials.API_HOST, host_dummy.c_str(), sizeof(device_essentials.API_HOST) - 1);
    device_essentials.API_HOST[sizeof(device_essentials.API_HOST) - 1] = '\0';
    Serial.print("the host is :");
    Serial.println(device_essentials.API_HOST);
    tBLE.enable();
    tConnectivity.enable(); 
    LOG("Setup completed.");
    tft.init();              // 🔥 REQUIRED
    tft.setRotation(1); 
    showWelcomeUI();
    pinMode(recall_token_pin, INPUT_PULLUP);
    pinMode(next_token_pin, INPUT_PULLUP);
    pinMode(start_session_pin, INPUT_PULLUP);
    pinMode(stop_session_pin, INPUT_PULLUP);
}

void loop() {
    if (inAPMode) {
        server.handleClient(); // Handle web form while in AP mode
    }
    ts.execute();  // Must be called to run enabled tasks
}

void showWelcomeUI() {
  LOG("showWelcomeUI");
  tft.fillScreen(BG_COLOR);
  drawHeader("SYSTEM STARTUP", PRIMARY);

  drawCard(20, 50, 280, 140);

  tft.setTextColor(PRIMARY, CARD_BG);
  tft.drawCentreString("TOKEN DEVICE", 160, 80, 4);

  tft.setTextColor(SUB_TEXT, CARD_BG);
  tft.drawCentreString("Booting firmware...", 160, 120, 2);

  drawFooter("Firmware v1.0  |  Secure Mode", SUCCESS);
  delay(3000);
}
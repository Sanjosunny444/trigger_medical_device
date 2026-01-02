#include "includes.h"
// Task definitions (enabled = false initially)
Task tConnectivity(20000, TASK_FOREVER, &connectivity_task, &ts, false);  // e.g., every 5s
Task tWiFi(2000, TASK_FOREVER, &wifi_task, &ts, false);
Task tEthernet(2000, TASK_FOREVER, &ethernet_task, &ts, false);
Task tAPI(2000, TASK_FOREVER, &API_task, &ts, false);
Task tBLE(2000, TASK_FOREVER, &BLE_task, &ts, false);
Task tTime(2000, TASK_FOREVER, &Time_Task, &ts, false);

void setup() {
    Serial.begin(115200);  // Use 115200 for reliable logging
    Serial.println("Starting setup...");
    NVS.begin();      
    tBLE.enable();
    tConnectivity.enable(); 
    Serial.println("Setup complete.");
}

void loop() {
    if (inAPMode) {
        server.handleClient(); // Handle web form while in AP mode
    }
    ts.execute();  // Must be called to run enabled tasks
}


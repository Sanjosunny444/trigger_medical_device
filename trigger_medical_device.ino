#include "includes.h"

// Task definitions (enabled = false initially)
Task tConnectivity(5000, TASK_FOREVER, &connectivity_task, &ts, false);  // e.g., every 5s
Task tWiFi(2000, TASK_FOREVER, &wifi_task, &ts, false);
Task tEthernet(2000, TASK_FOREVER, &ethernet_task, &ts, false);
Task tAPI(2000, TASK_FOREVER, &API_task, &ts, false);
Task tBLE(2000, TASK_FOREVER, &BLE_task, &ts, false);

void setup() {
    Serial.begin(115200);  // Use 115200 for reliable logging
    Serial.println("Starting setup...");

    // Enable tasks you want to run
    tBLE.enable();   
    tWiFi.enable();
    tAPI.enable();
    tEthernet.enable();     
    tConnectivity.enable(); 

    Serial.println("Setup complete.");
}

void loop() {
    ts.execute();  // Must be called to run enabled tasks
}

// === Task Implementations ===

void connectivity_task() {
    Serial.println("connectivity_task running");
    // Coordination logic (e.g., check overall connectivity state)
}

void wifi_task() {
    Serial.println("wifi_task running");
    // Example: Reconnect if WiFi drops
    if (WiFi.status() != WL_CONNECTED) {
        // WiFi.reconnect(); or custom logic
    }
}

void ethernet_task() {
    Serial.println("ethernet_task running");
    // Add Ethernet logic (requires Ethernet library/hardware)
}

void API_task() {
    Serial.println("API_task running");
    // e.g., Send periodic data to cloud API
}

void BLE_task() {
    Serial.println("BLE_task running");
    // Add BLE advertising or connection logic
}
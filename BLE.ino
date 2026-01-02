


void BLE_task() {
    if(Serial.available() > 0){
        if(Serial.read() == '1'){
            //clear ssid and password for testing
            NVS.setString("wifi_ssid", "");
            NVS.setString("wifi_password", "");
        }
    }
    // Add BLE advertising or connection logic
}


void Time_Task() {
    
}

void init_time_logic() {
    configTime(19800, 0, "pool.ntp.org", "time.google.com");
    Serial.println("Waiting for time...");
}

bool isTimeSynchronized() {
    struct tm timeinfo;
    return (getLocalTime(&timeinfo)); // Returns true if time is successfully obtained
}

void LOG(const char* format, ...) {
   if (debug == 1) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    Serial.print(buffer);
   }
}
void LOG(const String &data) {
   if (debug == 1) {
        Serial.println(data); 
    }
}

void LOG(int data) {
   if (debug == 1) {
        Serial.println(data); 
    }
}

void LOG(float data, int decimalPlaces) {
     if (debug == 1) {
        Serial.println(data, decimalPlaces);
     }
}

void LOG(char data) {
   if (debug == 1) {
        Serial.println(data); 
    }
}

void LOG(size_t data) {
   if (debug == 1) {
        Serial.println(data); 
    }
}

void LOG(const IPAddress& data) {
   if (debug == 1) {
        Serial.println(data); 
    }
}
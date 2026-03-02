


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

uint8_t wait_few_seconds_to_init_again = 10;
void Time_Task() {
    if(device_state.time_sync_status == not_synced && !isTimeSynchronized()){
        init_time_logic();
        device_state.time_sync_status = synced;
    }
    if(isTimeSynchronized()){
        //LOG("time ok");
        if(device_state.time_sync_status == synced){
            device_state.time_sync_status = server_synced;
            LOG("server synced");
            inAPMode = false;
             time_t now = time(nullptr);
            // SSLClient expects: days since 0000-01-01 (proleptic Gregorian)
            // Unix epoch (1970-01-01) = day 719528
            uint32_t days = now / 86400UL + 719528UL;
            uint32_t seconds = now % 86400UL;
            client.setVerificationTime(days, seconds);
            tAPI.enable();
            //sendHttpRequest(client, server_client, 443, "GET", "/posts/1", nullptr, nullptr);
            registerDevice();
        }
    }
    else{
        LOG("time not ok");
        if(wait_few_seconds_to_init_again != 0){
            wait_few_seconds_to_init_again --;
            //LOG("wait_few_seconds_to_init_again: %d", wait_few_seconds_to_init_again);
        }else{
            //LOG("init time logic");
            init_time_logic();
            wait_few_seconds_to_init_again = 10;
        }
    }
}

void getCurrentDateTimeISO8601(char* buffer) {
    time_t now = time(nullptr);
    struct tm tm_local;
    localtime_r(&now, &tm_local);  // Local time = IST (because of configTime)

    sprintf(buffer, "%04d-%02d-%02dT%02d:%02d:%02d0Z",
            tm_local.tm_year + 1900,
            tm_local.tm_mon + 1,
            tm_local.tm_mday,
            tm_local.tm_hour,
            tm_local.tm_min,
            tm_local.tm_sec);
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
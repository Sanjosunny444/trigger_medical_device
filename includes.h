#ifndef INCLUDES_H
#define INCLUDES_H

// Basic includes
#include <Arduino.h>
#include <TaskScheduler.h>
#include <WiFi.h>
#include <ArduinoNvs.h>
#include <WebServer.h>
#include <time.h>          // For NTP/time
#include <SSLClient.h>
#include "trust_anchors.h"
#include <ArduinoJson.h>

// Task function declarations
void connectivity_task();
void wifi_task();
void ethernet_task();
void API_task();
void BLE_task();
void Time_Task();

// Scheduler instance
Scheduler ts;
WebServer server(80);
WiFiClient base_client;
SSLClient client(base_client, TAs, (size_t)TAs_NUM, 34); // pin 34 for entropy

//boolean declarations
bool inAPMode = false;
bool is_wifi_initialized = false;

//int declarations
int wait_for_10_seconds = 0;
uint8_t wait_for_10_seconds_2 = 0;

//charecters declarations
const char server_client[] = "jsonplaceholder.typicode.com";//for test

//function declarations
static void sendHttpRequest(SSLClient& httpClient, const char* host, uint16_t port,
                            const char* method, const char* path, const char* contentType, const char* body);

void init_time_logic();
void wifi_intialize();
void startAPMode();
void handleRoot();
void registerDevice();

//enum and struct declarations
enum {not_connected, wifi_connection, ethernet_connection};
enum {not_synced, synced,server_synced};

//constants pins for triggers (as switches, buttons etc)
const int next_token_pin = 21;
const int recall_token_pin = 22;

struct state_managment{
    uint8_t connection_state = not_connected;
    uint8_t time_sync_status = false; 
    uint32_t token_number = 0;
};

state_managment device_state;

struct essentials_to_be_saved{
    char API_HOST[128] = "project-app-backend-z4hg.onrender.com";
};

essentials_to_be_saved device_essentials;
    

//LOG mangament
#define debug 1
void LOG(int data);
void LOG(float data, int decimalPlaces = 2);
void LOG(char data);
void LOG(const char* format, ...);
void LOG(size_t data);
void LOG(const IPAddress& data);

#endif // INCLUDES_H
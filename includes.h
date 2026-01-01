#ifndef INCLUDES_H
#define INCLUDES_H

// Basic includes
#include <Arduino.h>
#include <TaskScheduler.h>
#include <WiFi.h>
#include <ArduinoNvs.h>
#include <WebServer.h>

// Task function declarations
void connectivity_task();
void wifi_task();
void ethernet_task();
void API_task();
void BLE_task();

// Scheduler instance
Scheduler ts;
WebServer server(80);

//boolean declarations
bool inAPMode = false;
bool is_wifi_initialized = false;

//int declarations
int wait_for_10_seconds = 0;

#endif // INCLUDES_H
#ifndef INCLUDES_H
#define INCLUDES_H

// Basic includes
#include <Arduino.h>
#include <TaskScheduler.h>
#include <WiFi.h>
#include <ArduinoNvs.h>

// Task function declarations
void connectivity_task();
void wifi_task();
void ethernet_task();
void API_task();
void BLE_task();

// Scheduler instance
Scheduler ts;

#endif // INCLUDES_H
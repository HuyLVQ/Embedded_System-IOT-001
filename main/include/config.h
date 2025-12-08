#ifndef __CONFIG__
#define __CONFIG__

#pragma once

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <WebServer.h>

const int SHORT_SENSOR_DELAY = 1000;
const int LONG_SENSOR_DELAY = 5000;
const int LDC_DELAY = 1000;
const int MODBUS_DELAY = 1000;

extern volatile float glob_temperature;
extern volatile float glob_humidity;
extern volatile float glob_flux;
extern volatile uint16_t glob_modbus_readout;

const String AP_SSID = "DOPAMINE";
const String AP_PASSWORD = "HUY";

extern SemaphoreHandle_t xBinarySemaphoreShortSensorRead;
extern SemaphoreHandle_t xBinarySemaphoreLongSensorRead;
extern SemaphoreHandle_t xBinarySemaphoreModbusRead;

#endif __CONFIG__
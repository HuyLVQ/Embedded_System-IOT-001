#include <Arduino.h>
#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\config.h"
#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\main_server.h"

// Định nghĩa thực sự — CHỈ Ở ĐÂY DUY NHẤT!
volatile float glob_temperature = 0.0f;
volatile float glob_humidity    = 0.0f;
volatile float glob_flux        = 0.0f;
volatile uint16_t glob_modbus_readout = 0;

bool isAPMode = true;
bool isWifiConnected = false;

// Định nghĩa semaphore (sẽ được tạo thật trong setup())
SemaphoreHandle_t xBinarySemaphoreShortSensorRead = NULL;
SemaphoreHandle_t xBinarySemaphoreLongSensorRead  = NULL;
SemaphoreHandle_t xBinarySemaphoreModbusRead      = NULL;
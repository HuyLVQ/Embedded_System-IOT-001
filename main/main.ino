#include <Arduino.h>
#include "Wire.h"

#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\config.h"
#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\pinout.h"
#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\main_server.h"
#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\sensor.h"

void dummy_task(void *pvParameters)
{
  float value = *(float*)pvParameters;

  glob_flux        = value + 0.1f;
  glob_temperature = value + 0.2f;
  glob_humidity    = value + 0.3f;
  glob_modbus_readout = (uint16_t)(value + 100);

  for (;;) 
  {
    glob_flux += 0.01f;
    glob_temperature -= 0.02f;
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(115200);

  init_sensor();

  delay(500);

  float testValue = 36.6f;

  xBinarySemaphoreShortSensorRead = xSemaphoreCreateBinary();
  xBinarySemaphoreLongSensorRead  = xSemaphoreCreateBinary();
  xBinarySemaphoreModbusRead      = xSemaphoreCreateBinary();

  xSemaphoreGive(xBinarySemaphoreShortSensorRead);
  xSemaphoreGive(xBinarySemaphoreLongSensorRead);
  xSemaphoreGive(xBinarySemaphoreModbusRead);

  xTaskCreate(main_server_task, "WebServer", 8192, NULL, 3, NULL);
  xTaskCreate(display_lcd_task, "LCDTask", 12288, NULL, 3, NULL);
  xTaskCreate(dummy_task, "DummyTask", 2048, (void*)&testValue, 2, NULL);


  Serial.println("All tasks created!");
}

void loop() {
  vTaskDelay(1000 / portTICK_PERIOD_MS);  // giữ watchdog và idle task sống
}
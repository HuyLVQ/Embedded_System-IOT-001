#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\sensor.h"


BH1750 bh1750_instance(BH1750_addr);
DHT20 dht20_instance;
LiquidCrystal_I2C lcd_instance(0x27, 16, 2);


void init_sensor()
{
    Wire.begin(SDA_PIN, SCL_PIN);

    xBinarySemaphoreShortSensorRead = xSemaphoreCreateBinary();
    xSemaphoreGive(xBinarySemaphoreShortSensorRead);

    xBinarySemaphoreLongSensorRead = xSemaphoreCreateBinary();
    xSemaphoreGive(xBinarySemaphoreLongSensorRead);

    // bh1750_instance.configure(bh1750_instance.CONTINUOUS_HIGH_RES_MODE);
    // bh1750_instance.begin();

    // dht20_instance.begin();

    lcd_instance.init();
    lcd_instance.clear();
    lcd_instance.backlight();

}

void read_short_sensor_task(void *pvParameters)
{
    for(;;)
    {
        xSemaphoreTake(xBinarySemaphoreShortSensorRead, portMAX_DELAY);
        float _flux = bh1750_instance.readLightLevel();
        glob_flux = _flux ? (_flux > -1.0f) : glob_flux;

        Serial.print("SHORT: ");
        Serial.println(glob_flux);

        xSemaphoreGive(xBinarySemaphoreShortSensorRead);
        vTaskDelay(pdMS_TO_TICKS(SHORT_SENSOR_DELAY));
    }
}

void read_long_sensor_task(void *pvParameters)
{
    for(;;)
    {
        xSemaphoreTake(xBinarySemaphoreLongSensorRead, portMAX_DELAY);
        dht20_instance.read();
        glob_humidity = dht20_instance.getHumidity();
        glob_temperature = dht20_instance.getTemperature();

        Serial.print("LONG: HUMID ");
        Serial.print(glob_humidity);
        Serial.print(" __ TEMP ");
        Serial.println(glob_temperature);

        xSemaphoreGive(xBinarySemaphoreLongSensorRead);
        vTaskDelay(pdMS_TO_TICKS(LONG_SENSOR_DELAY));
    }
}

void display_lcd_task(void *pvParameters)
{
    for(;;)
    {
        time_t now = time(nullptr);
        struct tm *t = localtime(&now);

        char buffer[20];
        snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d",
                t->tm_hour, t->tm_min, t->tm_sec);

        lcd_instance.setCursor(0, 0);
        lcd_instance.print(buffer);

        char sensor_buf[16];
        snprintf(sensor_buf, sizeof(sensor_buf),
                 "H:%.1f T:%.1f", glob_humidity, glob_temperature);

        lcd_instance.setCursor(0, 1);
        lcd_instance.print(sensor_buf);

        vTaskDelay(pdMS_TO_TICKS(LDC_DELAY));
    }
}
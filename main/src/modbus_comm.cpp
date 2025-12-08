#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\modbus_comm.h"


ModbusRTU modbus_instance;
bool modbus_transaction_done = true;
uint16_t temp_buffer[1] = {0};

void init_modbus()
{
    Serial2.begin(MODBUS_BAUD, SERIAL_8N1, RXD2, TXD2);

    modbus_instance.begin(&Serial2, RE_DE);
    modbus_instance.master();

    xBinarySemaphoreModbusRead = xSemaphoreCreateBinary();
    xSemaphoreGive(xBinarySemaphoreModbusRead);
}

bool modbus_read_callback(Modbus::ResultCode event, uint16_t transactionId, void* data)
{
    modbus_transaction_done = true;
    return true;
}

void modbus_task(void *pvParameters)
{
    while(1)
    {
        xSemaphoreTake(xBinarySemaphoreModbusRead, portMAX_DELAY);
        modbus_transaction_done = false;


        modbus_instance.readHreg(
            SLAVE_ADDR,
            REGISTER_ADDR,
            temp_buffer,
            REGISTER_COUNT,
            modbus_read_callback
        );

        while (!modbus_transaction_done)
        {
            modbus_instance.task();   
            vTaskDelay(1);
        }

        glob_modbus_readout = temp_buffer[0];
        xSemaphoreGive(xBinarySemaphoreModbusRead);
        vTaskDelay(pdMS_TO_TICKS(MODBUS_DELAY));
    }
}
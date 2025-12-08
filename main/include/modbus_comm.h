#ifndef __MODBUS_COMM__
#define __MODBUS_COMM__

#include <ModbusRTU.h>
#include "config.h"
#include "pinout.h"

const int MODBUS_BAUD = 9600;

const byte SLAVE_ADDR = 0x00;

const byte REGISTER_ADDR = 0x00;
const byte REGISTER_ADDR_HIGH = (REGISTER_ADDR >> 16);
const byte REGISTER_ADDR_LOW  = REGISTER_ADDR & 0xFF;

const byte FUNCTION_CODE = 0x03;

const byte REGISTER_COUNT = 0x01;
const byte REGISTER_COUNT_HIGH = (REGISTER_COUNT >> 16) & 0xFF;
const byte REGISTER_COUNT_LOW  = REGISTER_COUNT & 0xFF;

extern ModbusRTU modbus_instance;
extern bool modbus_transaction_done;
extern uint16_t temp_buffer[1];

void init_modbus();
bool modbus_read_callback(Modbus::ResultCode event, uint16_t transactionId, void* data);
void modbus_task(void *pvParameters);

#endif

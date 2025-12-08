#ifndef __SENSOR__
#define __SENSOR__

#pragma once

#include <DHT20.h>
#include <BH1750.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "pinout.h"
#include <time.h>

const byte BH1750_addr = 0x76; 

extern BH1750 bh1750_instance;
extern DHT20 dht20_instance;
extern LiquidCrystal_I2C lcd_instance;

void init_sensor();
void read_short_sensor_task(void *pvParameters);
void read_long_sensor_task(void *pvParameters);
void display_lcd_task(void *pvParameters);

#endif __SENSOR__

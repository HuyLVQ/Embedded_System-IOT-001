#ifndef __MAIN_SERVER__
#define __MAIN_SERVER__
#pragma once

#include <WiFi.h>
#include <WebServer.h>

#include "config.h"
#include "html_pages.h"
#include "pinout.h"

extern bool isWifiConnected;

extern WebServer server;
extern bool isAPMode;

String mainPage();
String settingsPage();

void startAP();
void setupServer();
void connectToWiFi();

void main_server_task(void *pvParameters);

#endif __MAIN_SERVER__
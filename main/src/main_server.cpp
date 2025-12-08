#include "E:\16_Embedded_System_LAB\ASSIGNMENT\Assigment_002\main\include\main_server.h"

WebServer server(80);

unsigned long connect_start_ms = 0;
bool connecting = false;

String mainPage()
{
  float temperature = glob_temperature;             // Save the current record of Temperature
  float humidity = glob_humidity;                   // Save the current record of Humidity
  float flux = glob_flux;                           // Save the current record of Flux

  return HOME_PAGE;
}

String settingsPage()
{
  return SETTINGS_PAGE;
}


void connectToWiFi(String wifi_ssid, String wifi_password)
{
  WiFi.mode(WIFI_STA);                                                  // Switch the Device State to STA Mode
  if (wifi_password.isEmpty())                                          // Connect to the Wifi with the given parameters
  {
    WiFi.begin(wifi_ssid.c_str());
  }
  else
  {
    WiFi.begin(wifi_ssid.c_str(), wifi_password.c_str());
  }
}

void handleRoot() { server.send(200, "text/html", mainPage()); }        // Content Type: Text HTML for displaying the Page


void handleSensors()
{

  xSemaphoreTake(xBinarySemaphoreShortSensorRead, portMAX_DELAY);
  float _flux = glob_flux;
  xSemaphoreGive(xBinarySemaphoreShortSensorRead);

  xSemaphoreTake(xBinarySemaphoreLongSensorRead, portMAX_DELAY);
  float _temperature = glob_temperature;
  float _humidity = glob_humidity;
  xSemaphoreGive(xBinarySemaphoreLongSensorRead);

  xSemaphoreTake(xBinarySemaphoreModbusRead, portMAX_DELAY);
  float _modbus_read = glob_modbus_readout;
  xSemaphoreGive(xBinarySemaphoreModbusRead);


  String json = "{\"temp\":" + String(_temperature)
                + ",\"hum\":" + String(_humidity) 
                + ",\"flux\":" + String(_flux) 
                + ",\"modbus\":" + String(_modbus_read) +"}";
  server.send(200, "application/json", json);                           // Content Type: Application - Json for encompassing the 
                                                                        //      information in json message for the Page to parse
}

void handleSettings() { server.send(200, "text/html", settingsPage()); }// Content Type: Text HTML for displaying the Page    

void handleConnect()
{
  String _wifi_ssid = server.arg("ssid");                               // Read the ssid Argument from Server when in Access Point (AP) Mode for entering Station (STA) Mode
  String _wifi_password = server.arg("pass");                           // Read the password Argument from Server when in Access Point (AP) Mode for entering Station (STA) Mode
  
  server.send(200, "text/plain", "Connecting....");                     // Content Type: Plain Text - for displaying a simple message
  
  isAPMode = false;                                                     // Turn off the AP Mode flag as the MCU is currently working as STA Mode
  connecting = true;
  connect_start_ms = millis();

  connectToWiFi(_wifi_ssid, _wifi_password);                            // Connect to Wifi with the given parameters
}

void setupServer()
{
  server.on("/", HTTP_GET, handleRoot);                                 // Assign the 'return to root' request to handler to display Home Page
  server.on("/sensors", HTTP_GET, handleSensors);                       // Assign the 'sensor data' request to handler to display Sensor Page
  server.on("/settings", HTTP_GET, handleSettings);                     // Assign the 'go to settings tab' request to handler to display Settings Page
  server.on("/connect", HTTP_GET, handleConnect);                       // Assign the 'connect to wifi' request handler to connect to Wifi
  server.begin();                                                       // Begin Server Operation
}

void startAP()
{
  WiFi.mode(WIFI_AP);                                                   // Switch the Device State to AP Mode (by default)
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  Serial.print("AP Mode IP: ");
  Serial.println(WiFi.softAPIP());

  isAPMode = true;
  connecting = false;
}



void main_server_task(void *pvParameters)
{
  pinMode(BOOT_PIN, INPUT_PULLUP);

  startAP();                                                            // Set the Device State to AP Mode (by default)
  setupServer();                                                        // Assign the Handlers to corresponding Requests

  while (1)                                                             // Infinite loop
  {
    server.handleClient();                                              // Read the incoming HTML Requests
                                                                        // Send the HTTP feedbacks by corresponding Handlers to Client

    if (digitalRead(BOOT_PIN) == LOW)                                   // If the BOOT_PIN is pressed, reset the Device State to AP Mode
    {   
      vTaskDelay(100);                                                  // Delay for eliminating re-bouncings
      if (digitalRead(BOOT_PIN) == LOW)
      {
        if (!isAPMode)
        {
          startAP();
          setupServer();
        }
      }
    }

    if (connecting)                                                     // If the Connecting to Wifi Handler called and serviced
    {
      if (WiFi.status() == WL_CONNECTED)
      {
        Serial.print("STA IP address: ");                               // Print on the Terminal the new IP Address
        Serial.println(WiFi.localIP());
        isWifiConnected = true;                                         // Flag the Internet access

        isAPMode = false;
        connecting = false;
      }

      else if (millis() - connect_start_ms > 10000)
      { 
        Serial.println("WiFi connect failed! Back to AP.");
        startAP();
        setupServer();
        connecting = false;
        isWifiConnected = false;
      }
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
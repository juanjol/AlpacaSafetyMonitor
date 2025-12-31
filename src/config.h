#pragma once
// General
#define DEVICENAME          "AlpacaESP32driver"
#define VERSION             "v1.2.1"
#define COPYRIGHT           "2021 Njål Brekke & 2023 @agnuca"
#define SAFETYMONITOR2_ENABLE     false
#define DEBUG

// WiFi config
#define HOSTNAME             "alpaca_esp32"
#define TCP_PORT             3117
#define WIFI_MAX_APS         3        // Maximum number of configurable access points
#define WIFI_MAX_RETRIES     3        // Number of connection attempts per AP
#define WIFI_RETRY_DELAY     5000     // Delay between retries in ms (5 seconds)
#define WIFI_CONNECT_TIMEOUT 10       // Timeout per attempt in seconds
#define AP_SSID              "alpaca_esp32_config"  // Fallback access point SSID
#define AP_PASSWORD          "alpaca123"             // AP password (min 8 characters)

// Predefined WiFi credentials (optional - leave empty "" to configure via web)
// WiFi Network 1 (high priority)
#define WIFI_SSID_1          ""           // e.g.: "HomeNetwork"
#define WIFI_PASS_1          ""           // e.g.: "MyPassword123"

// WiFi Network 2 (medium priority)
#define WIFI_SSID_2          ""           // e.g.: "WorkNetwork"
#define WIFI_PASS_2          ""           // e.g.: "Password456"

// WiFi Network 3 (low priority)
#define WIFI_SSID_3          ""           // e.g.: "BackupNetwork"
#define WIFI_PASS_3          ""           // e.g.: "Backup789"
//#define ESP_DRD_USE_EEPROM   false //true
//#define DRD_TIMEOUT          3
//#define DRD_ADDRESS          0
//#define ESP_DRD_USE_SPIFFS   false //true

// ASCOM Alpaca
#define ALPACA_UDP_PORT     32227
#define ALPACA_TCP_PORT     80

// MLX90614 sensor
#define SDApin 22     // Pins at SDA=22 SCL=21. Change them as required
#define SCLpin 21
#define bme_i2caddress 0x76





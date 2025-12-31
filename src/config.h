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
#define WIFI_MAX_APS         3        // Número máximo de puntos de acceso configurables
#define WIFI_MAX_RETRIES     3        // Número de intentos de conexión por cada AP
#define WIFI_RETRY_DELAY     5000     // Delay entre reintentos en ms (5 segundos)
#define WIFI_CONNECT_TIMEOUT 10       // Timeout por intento en segundos
#define AP_SSID              "alpaca_esp32_config"  // SSID del punto de acceso fallback
#define AP_PASSWORD          "alpaca123"             // Contraseña del AP (min 8 caracteres)

// Credenciales WiFi predefinidas (opcional - dejar vacío "" para configurar vía web)
// Red WiFi 1 (prioridad alta)
#define WIFI_SSID_1          ""           // Ej: "MiRedCasa"
#define WIFI_PASS_1          ""           // Ej: "MiPassword123"

// Red WiFi 2 (prioridad media)
#define WIFI_SSID_2          ""           // Ej: "RedTrabajo"
#define WIFI_PASS_2          ""           // Ej: "Password456"

// Red WiFi 3 (prioridad baja)
#define WIFI_SSID_3          ""           // Ej: "RedRespaldo"
#define WIFI_PASS_3          ""           // Ej: "Respaldo789"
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





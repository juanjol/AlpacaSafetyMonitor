#include "main.h"

#if SAFETYMONITOR2_ENABLE
  #define N_SAFETYMONITORS 2
#else
  #define N_SAFETYMONITORS 1
#endif

SafetyMonitor safetymonitor[N_SAFETYMONITORS] = {
  SafetyMonitor()
#if SAFETYMONITOR2_ENABLE
  ,SafetyMonitor()
#endif
};


#if OBSERVINGCONDITIONS2_ENABLE
  #define N_OBSERVINGCONDITIONSS 2
#else
  #define N_OBSERVINGCONDITIONSS 1
#endif

ObservingConditions observingconditions[N_OBSERVINGCONDITIONSS] = {
  ObservingConditions()
#if OBSERVINGCONDITIONS2_ENABLE
  ,ObservingConditions()
#endif
};




WiFiServer tcpServer(TCP_PORT);
WiFiClient tcpClient;

AlpacaServer alpacaServer("Alpaca_ESP32");
AsyncWebServer wifiWebServer(8080);  // Servidor web para gestión WiFi en puerto 8080
/*
Adafruit_BME280 bme;  // I2C
Adafruit_MLX90614 mlx = Adafruit_MLX90614();
*/
void setup() {
  // setup serial
  Serial.begin(115200, SERIAL_8N1);

  setup_wifi();

  // setup WiFi Web Manager (only if connected)
  if (WiFi.status() == WL_CONNECTED) {
    setup_wifi_web_server();
  }

  // setup ASCOM Alpaca server
  alpacaServer.begin(ALPACA_UDP_PORT, ALPACA_TCP_PORT);
  //alpacaServer.debug;   // uncoment to get Server messages in Serial monitor

  // add devices
  for(uint8_t i=0; i<N_SAFETYMONITORS; i++) {
    safetymonitor[i].begin();
    alpacaServer.addDevice(&safetymonitor[i]);
  }

  for(uint8_t i=0; i<N_OBSERVINGCONDITIONSS; i++) {
    observingconditions[i].begin();
    alpacaServer.addDevice(&observingconditions[i]);
  }
  
  
  // load settings
  alpacaServer.loadSettings();

  meteo1.setup_i2cmlxbme();
}
  
void loop() {
  if (millis() > lastTimeRan + measureDelay)  {   // read every measureDelay without blocking Webserver
    meteo1.update_i2cmlxbme(measureDelay);
    safetymonitor[0].update(meteo1,measureDelay);
    observingconditions[0].update(meteo1,measureDelay);
    lastTimeRan = millis();
  }
  delay(50); 
}

// Estructura para almacenar credenciales WiFi
struct WiFiCredentials {
  String ssid;
  String password;
};

// Cargar credenciales WiFi desde Preferences o usar predefinidas
void loadWiFiCredentials(WiFiCredentials credentials[WIFI_MAX_APS]) {
  Preferences preferences;
  preferences.begin("wifi", true);  // Modo solo lectura

  for (int i = 0; i < WIFI_MAX_APS; i++) {
    String ssidKey = "ssid" + String(i);
    String passKey = "pass" + String(i);

    String savedSSID = preferences.getString(ssidKey.c_str(), "");
    String savedPass = preferences.getString(passKey.c_str(), "");

    // Si hay credenciales guardadas, usarlas
    if (savedSSID.length() > 0) {
      credentials[i].ssid = savedSSID;
      credentials[i].password = savedPass;
    }
    // Si no, usar las predefinidas desde config.h
    else {
      if (i == 0) {
        credentials[i].ssid = WIFI_SSID_1;
        credentials[i].password = WIFI_PASS_1;
      } else if (i == 1) {
        credentials[i].ssid = WIFI_SSID_2;
        credentials[i].password = WIFI_PASS_2;
      } else if (i == 2) {
        credentials[i].ssid = WIFI_SSID_3;
        credentials[i].password = WIFI_PASS_3;
      }
    }
  }

  preferences.end();
}

// Guardar credenciales WiFi en Preferences
void saveWiFiCredentials(WiFiCredentials credentials[WIFI_MAX_APS]) {
  Preferences preferences;
  preferences.begin("wifi", false);  // Modo escritura

  for (int i = 0; i < WIFI_MAX_APS; i++) {
    String ssidKey = "ssid" + String(i);
    String passKey = "pass" + String(i);

    preferences.putString(ssidKey.c_str(), credentials[i].ssid);
    preferences.putString(passKey.c_str(), credentials[i].password);
  }

  preferences.end();
  Serial.println(F("# WiFi credentials saved to memory"));
}

// Intentar conectar a una red WiFi específica con reintentos
bool tryConnectToWiFi(String ssid, String password, uint8_t maxRetries) {
  Serial.println(F("# ----------------------------------------"));
  Serial.print(F("# Trying to connect to: "));
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  for (uint8_t attempt = 1; attempt <= maxRetries; attempt++) {
    Serial.print(F("#   Attempt "));
    Serial.print(attempt);
    Serial.print(F(" of "));
    Serial.println(maxRetries);

    WiFi.begin(ssid.c_str(), password.c_str());

    // Esperar conexión con timeout
    unsigned long startAttempt = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttempt < (WIFI_CONNECT_TIMEOUT * 1000)) {
      delay(100);
      digitalWrite(PIN_WIFI_LED, !digitalRead(PIN_WIFI_LED));  // Parpadeo
    }

    if (WiFi.status() == WL_CONNECTED) {
      digitalWrite(PIN_WIFI_LED, HIGH);  // LED encendido fijo
      Serial.println(F("#   SUCCESS! Connected to WiFi"));
      Serial.print(F("#   IP Address: "));
      Serial.println(WiFi.localIP());
      Serial.print(F("#   Signal: "));
      Serial.print(WiFi.RSSI());
      Serial.println(F(" dBm"));
      return true;
    }

    Serial.println(F("#   Failed"));
    digitalWrite(PIN_WIFI_LED, LOW);

    if (attempt < maxRetries) {
      Serial.print(F("#   Retrying in "));
      Serial.print(WIFI_RETRY_DELAY / 1000);
      Serial.println(F(" seconds..."));
      delay(WIFI_RETRY_DELAY);
    }
  }

  Serial.print(F("# Failed to connect to "));
  Serial.println(ssid);
  return false;
}

// Iniciar modo AP fallback
void startAPMode() {
  Serial.println(F("# ========================================"));
  Serial.println(F("# ENTERING FALLBACK ACCESS POINT MODE"));
  Serial.println(F("# ========================================"));
  Serial.print(F("# AP SSID: "));
  Serial.println(AP_SSID);
  Serial.print(F("# AP Password: "));
  Serial.println(AP_PASSWORD);
  Serial.println(F("# Connect to: http://192.168.4.1"));
  Serial.println(F("# ========================================"));

  digitalWrite(PIN_WIFI_LED, LOW);

  ESP_WiFiManager wifiManager(HOSTNAME);

  if (!wifiManager.startConfigPortal(AP_SSID, AP_PASSWORD)) {
    Serial.println(F("# Failed to start Config Portal"));
  } else {
    Serial.println(F("# Config Portal started"));
    Serial.println(F("# Waiting for configuration..."));
  }
}

// Función principal de configuración WiFi
void setup_wifi()
{
  pinMode(PIN_WIFI_LED, OUTPUT);
  digitalWrite(PIN_WIFI_LED, LOW);

  Serial.println(F("\n# ========================================"));
  Serial.println(F("# WiFi Multi-AP Connection Manager"));
  Serial.println(F("# ========================================"));

  // Cargar credenciales WiFi
  WiFiCredentials credentials[WIFI_MAX_APS];
  loadWiFiCredentials(credentials);

  // Mostrar credenciales configuradas
  Serial.println(F("# Configured networks:"));
  int validNetworks = 0;
  for (int i = 0; i < WIFI_MAX_APS; i++) {
    if (credentials[i].ssid.length() > 0) {
      validNetworks++;
      Serial.print(F("#   ["));
      Serial.print(i + 1);
      Serial.print(F("] "));
      Serial.println(credentials[i].ssid);
    }
  }

  if (validNetworks == 0) {
    Serial.println(F("#   No networks configured"));
    Serial.println(F("# Starting AP mode for initial setup..."));
    startAPMode();
    return;
  }

  Serial.print(F("# Total networks to try: "));
  Serial.println(validNetworks);
  Serial.println(F("# ========================================"));

  // Intentar conectar a cada red en orden
  bool connected = false;
  for (int i = 0; i < WIFI_MAX_APS && !connected; i++) {
    if (credentials[i].ssid.length() > 0) {
      Serial.print(F("# Network "));
      Serial.print(i + 1);
      Serial.print(F(" of "));
      Serial.println(validNetworks);

      connected = tryConnectToWiFi(credentials[i].ssid,
                                    credentials[i].password,
                                    WIFI_MAX_RETRIES);

      if (connected) {
        Serial.println(F("# ========================================"));
        Serial.println(F("# WiFi Connection Successful!"));
        Serial.println(F("# ========================================"));

        // Iniciar mDNS
        if(!MDNS.begin(HOSTNAME)) {
          Serial.println(F("# Warning: mDNS failed to start"));
        } else {
          Serial.print(F("# mDNS: "));
          Serial.print(HOSTNAME);
          Serial.println(F(".local"));
        }
        break;
      }
    }
  }

  // Si no se conectó a ninguna red, iniciar modo AP
  if (!connected) {
    Serial.println(F("# ========================================"));
    Serial.println(F("# ALL NETWORKS FAILED"));
    Serial.println(F("# ========================================"));
    startAPMode();
  }

  // Estado final del LED
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(PIN_WIFI_LED, HIGH);
  } else {
    digitalWrite(PIN_WIFI_LED, LOW);
  }
}

// ========================================
// PORTAL WEB DE GESTIÓN WiFi
// ========================================

// Página HTML principal de gestión WiFi
const char WIFI_MANAGER_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>WiFi Manager - Alpaca ESP32</title>
    <style>
        body { font-family: Arial, sans-serif; max-width: 800px; margin: 20px auto; padding: 20px; background: #f0f0f0; }
        h1 { color: #333; }
        .card { background: white; padding: 20px; margin: 10px 0; border-radius: 8px; box-shadow: 0 2px 4px rgba(0,0,0,0.1); }
        .status { padding: 10px; border-radius: 4px; margin: 10px 0; }
        .status.connected { background: #d4edda; color: #155724; border: 1px solid #c3e6cb; }
        .status.disconnected { background: #f8d7da; color: #721c24; border: 1px solid #f5c6cb; }
        button { background: #007bff; color: white; border: none; padding: 10px 20px; border-radius: 4px; cursor: pointer; margin: 5px; }
        button:hover { background: #0056b3; }
        button.danger { background: #dc3545; }
        button.danger:hover { background: #c82333; }
        button.success { background: #28a745; }
        button.success:hover { background: #218838; }
        input, select { width: 100%; padding: 8px; margin: 5px 0; border: 1px solid #ddd; border-radius: 4px; box-sizing: border-box; }
        table { width: 100%; border-collapse: collapse; margin: 10px 0; }
        th, td { padding: 12px; text-align: left; border-bottom: 1px solid #ddd; }
        th { background: #f8f9fa; font-weight: bold; }
        .network-item { display: flex; justify-content: space-between; align-items: center; padding: 10px; border-bottom: 1px solid #eee; }
        .signal { font-weight: bold; }
        .signal.strong { color: #28a745; }
        .signal.medium { color: #ffc107; }
        .signal.weak { color: #dc3545; }
        #loading { display: none; text-align: center; padding: 20px; }
        .spinner { border: 4px solid #f3f3f3; border-top: 4px solid #007bff; border-radius: 50%; width: 40px; height: 40px; animation: spin 1s linear infinite; margin: 20px auto; }
        @keyframes spin { 0% { transform: rotate(0deg); } 100% { transform: rotate(360deg); } }
    </style>
</head>
<body>
    <h1>📡 WiFi Manager - Alpaca ESP32</h1>

    <!-- Estado de conexión -->
    <div class="card">
        <h2>Estado de Conexión</h2>
        <div id="connectionStatus" class="status">Cargando...</div>
        <button onclick="updateStatus()">🔄 Actualizar Estado</button>
        <button onclick="reconnect()" class="success">🔌 Reconectar</button>
    </div>

    <!-- Redes configuradas -->
    <div class="card">
        <h2>Redes Configuradas (Máximo 3)</h2>
        <div id="configuredNetworks">Cargando...</div>
    </div>

    <!-- Añadir nueva red -->
    <div class="card">
        <h2>Añadir Nueva Red</h2>
        <div>
            <label>SSID:</label>
            <input type="text" id="newSSID" placeholder="Nombre de la red WiFi">
        </div>
        <div>
            <label>Contraseña:</label>
            <input type="password" id="newPassword" placeholder="Contraseña">
        </div>
        <div>
            <label>Posición (1-3):</label>
            <select id="newPosition">
                <option value="0">Posición 1 (Prioridad Alta)</option>
                <option value="1">Posición 2 (Prioridad Media)</option>
                <option value="2">Posición 3 (Prioridad Baja)</option>
            </select>
        </div>
        <button onclick="addNetwork()" class="success">➕ Añadir Red</button>
    </div>

    <!-- Escanear redes -->
    <div class="card">
        <h2>Redes WiFi Disponibles</h2>
        <button onclick="scanNetworks()">🔍 Escanear Redes</button>
        <div id="loading">
            <div class="spinner"></div>
            <p>Escaneando redes...</p>
        </div>
        <div id="availableNetworks"></div>
    </div>

    <script>
        // Actualizar estado de conexión
        async function updateStatus() {
            try {
                const response = await fetch('/wifi/status');
                const data = await response.json();

                const statusDiv = document.getElementById('connectionStatus');
                if (data.connected) {
                    statusDiv.className = 'status connected';
                    statusDiv.innerHTML = `
                        <strong>✅ Conectado</strong><br>
                        SSID: ${data.ssid}<br>
                        IP: ${data.ip}<br>
                        Señal: ${data.rssi} dBm<br>
                        Hostname: ${data.hostname}
                    `;
                } else {
                    statusDiv.className = 'status disconnected';
                    statusDiv.innerHTML = '<strong>❌ Desconectado</strong><br>El dispositivo no está conectado a ninguna red WiFi';
                }
            } catch (error) {
                console.error('Error:', error);
                alert('Error al obtener el estado');
            }
        }

        // Listar redes configuradas
        async function loadConfiguredNetworks() {
            try {
                const response = await fetch('/wifi/list');
                const data = await response.json();

                const container = document.getElementById('configuredNetworks');
                if (data.networks.length === 0) {
                    container.innerHTML = '<p>No hay redes configuradas</p>';
                } else {
                    let html = '<table><tr><th>Posición</th><th>SSID</th><th>Acciones</th></tr>';
                    data.networks.forEach((net, index) => {
                        if (net.ssid) {
                            html += `<tr>
                                <td>${index + 1}</td>
                                <td>${net.ssid}</td>
                                <td><button class="danger" onclick="removeNetwork(${index})">🗑️ Eliminar</button></td>
                            </tr>`;
                        }
                    });
                    html += '</table>';
                    container.innerHTML = html;
                }
            } catch (error) {
                console.error('Error:', error);
            }
        }

        // Escanear redes disponibles
        async function scanNetworks() {
            const loadingDiv = document.getElementById('loading');
            const resultsDiv = document.getElementById('availableNetworks');

            loadingDiv.style.display = 'block';
            resultsDiv.innerHTML = '';

            try {
                const response = await fetch('/wifi/scan');
                const data = await response.json();

                loadingDiv.style.display = 'none';

                if (data.networks.length === 0) {
                    resultsDiv.innerHTML = '<p>No se encontraron redes</p>';
                } else {
                    let html = '<table><tr><th>SSID</th><th>Señal</th><th>Seguridad</th><th>Acciones</th></tr>';
                    data.networks.forEach(net => {
                        const signalClass = net.rssi > -60 ? 'strong' : net.rssi > -75 ? 'medium' : 'weak';
                        const signalText = net.rssi > -60 ? 'Fuerte' : net.rssi > -75 ? 'Media' : 'Débil';
                        html += `<tr>
                            <td>${net.ssid}</td>
                            <td class="signal ${signalClass}">${net.rssi} dBm (${signalText})</td>
                            <td>${net.encryption}</td>
                            <td><button onclick="useNetwork('${net.ssid}')">📥 Usar</button></td>
                        </tr>`;
                    });
                    html += '</table>';
                    resultsDiv.innerHTML = html;
                }
            } catch (error) {
                loadingDiv.style.display = 'none';
                resultsDiv.innerHTML = '<p>Error al escanear redes</p>';
                console.error('Error:', error);
            }
        }

        // Usar red escaneada
        function useNetwork(ssid) {
            document.getElementById('newSSID').value = ssid;
            window.scrollTo(0, document.querySelector('h2:nth-of-type(2)').offsetTop);
        }

        // Añadir nueva red
        async function addNetwork() {
            const ssid = document.getElementById('newSSID').value;
            const password = document.getElementById('newPassword').value;
            const position = parseInt(document.getElementById('newPosition').value);

            if (!ssid) {
                alert('Por favor, introduce un SSID');
                return;
            }

            try {
                const response = await fetch('/wifi/add', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ ssid, password, position })
                });

                const data = await response.json();
                if (data.success) {
                    alert('Red añadida correctamente');
                    document.getElementById('newSSID').value = '';
                    document.getElementById('newPassword').value = '';
                    loadConfiguredNetworks();
                } else {
                    alert('Error: ' + data.message);
                }
            } catch (error) {
                alert('Error al añadir red');
                console.error('Error:', error);
            }
        }

        // Eliminar red
        async function removeNetwork(position) {
            if (!confirm('¿Estás seguro de eliminar esta red?')) return;

            try {
                const response = await fetch('/wifi/remove', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ position })
                });

                const data = await response.json();
                if (data.success) {
                    alert('Red eliminada');
                    loadConfiguredNetworks();
                } else {
                    alert('Error: ' + data.message);
                }
            } catch (error) {
                alert('Error al eliminar red');
                console.error('Error:', error);
            }
        }

        // Reconectar
        async function reconnect() {
            if (!confirm('¿Reiniciar el dispositivo para reconectar?')) return;

            try {
                await fetch('/wifi/reconnect', { method: 'POST' });
                alert('Reiniciando... Espera 10 segundos y recarga la página.');
            } catch (error) {
                console.error('Error:', error);
            }
        }

        // Cargar datos al inicio
        updateStatus();
        loadConfiguredNetworks();
    </script>
</body>
</html>
)rawliteral";

// Inicializar servidor web de gestión WiFi
void setup_wifi_web_server() {
  // Página principal
  wifiWebServer.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", WIFI_MANAGER_HTML);
  });

  // Estado de conexión
  wifiWebServer.on("/wifi/status", HTTP_GET, [](AsyncWebServerRequest *request){
    StaticJsonDocument<200> doc;
    doc["connected"] = WiFi.status() == WL_CONNECTED;
    doc["ssid"] = WiFi.SSID();
    doc["ip"] = WiFi.localIP().toString();
    doc["rssi"] = WiFi.RSSI();
    doc["hostname"] = HOSTNAME;

    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Listar redes configuradas
  wifiWebServer.on("/wifi/list", HTTP_GET, [](AsyncWebServerRequest *request){
    WiFiCredentials credentials[WIFI_MAX_APS];
    loadWiFiCredentials(credentials);

    StaticJsonDocument<512> doc;
    JsonArray networks = doc.createNestedArray("networks");

    for (int i = 0; i < WIFI_MAX_APS; i++) {
      JsonObject net = networks.createNestedObject();
      net["ssid"] = credentials[i].ssid;
      net["position"] = i;
    }

    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Escanear redes
  wifiWebServer.on("/wifi/scan", HTTP_GET, [](AsyncWebServerRequest *request){
    int n = WiFi.scanNetworks();

    DynamicJsonDocument doc(2048);
    JsonArray networks = doc.createNestedArray("networks");

    for (int i = 0; i < n && i < 20; ++i) {
      JsonObject net = networks.createNestedObject();
      net["ssid"] = WiFi.SSID(i);
      net["rssi"] = WiFi.RSSI(i);
      net["encryption"] = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "Abierta" : "Protegida";
    }

    WiFi.scanDelete();

    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Añadir red
  wifiWebServer.on("/wifi/add", HTTP_POST, [](AsyncWebServerRequest *request){}, NULL,
    [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){
      StaticJsonDocument<200> doc;
      deserializeJson(doc, (char*)data);

      String ssid = doc["ssid"].as<String>();
      String password = doc["password"].as<String>();
      int position = doc["position"];

      if (position < 0 || position >= WIFI_MAX_APS) {
        request->send(400, "application/json", "{\"success\":false,\"message\":\"Posición inválida\"}");
        return;
      }

      WiFiCredentials credentials[WIFI_MAX_APS];
      loadWiFiCredentials(credentials);
      credentials[position].ssid = ssid;
      credentials[position].password = password;
      saveWiFiCredentials(credentials);

      request->send(200, "application/json", "{\"success\":true}");
    }
  );

  // Eliminar red
  wifiWebServer.on("/wifi/remove", HTTP_POST, [](AsyncWebServerRequest *request){}, NULL,
    [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){
      StaticJsonDocument<100> doc;
      deserializeJson(doc, (char*)data);

      int position = doc["position"];

      if (position < 0 || position >= WIFI_MAX_APS) {
        request->send(400, "application/json", "{\"success\":false,\"message\":\"Posición inválida\"}");
        return;
      }

      WiFiCredentials credentials[WIFI_MAX_APS];
      loadWiFiCredentials(credentials);
      credentials[position].ssid = "";
      credentials[position].password = "";
      saveWiFiCredentials(credentials);

      request->send(200, "application/json", "{\"success\":true}");
    }
  );

  // Reconectar
  wifiWebServer.on("/wifi/reconnect", HTTP_POST, [](AsyncWebServerRequest *request){
    request->send(200, "application/json", "{\"success\":true}");
    delay(100);
    ESP.restart();
  });

  wifiWebServer.begin();
  Serial.println(F("# WiFi Web Manager started on port 8080"));
  Serial.print(F("# Access at: http://"));
  Serial.print(WiFi.localIP());
  Serial.println(F(":8080"));
}

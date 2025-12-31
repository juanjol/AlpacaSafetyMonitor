# Gestión WiFi Multi-AP - Alpaca ESP32 Safety Monitor

## 🎯 Características Principales

El dispositivo incluye un **sistema avanzado de gestión WiFi** con soporte para **múltiples puntos de acceso** y gestión completa vía web.

### ✅ Sistema Multi-AP (Hasta 3 Redes)
- Configura **hasta 3 redes WiFi diferentes** con prioridad
- El dispositivo intentará conectarse automáticamente en orden de prioridad
- **3 intentos por cada red** antes de pasar a la siguiente
- **10 segundos de timeout** por intento (configurable)
- **5 segundos de espera** entre reintentos (configurable)

### ✅ Portal Web de Gestión
- **Interface web completa** en el puerto 8080
- **Escaneo de redes** WiFi disponibles
- **Añadir/eliminar redes** sin reprogramar
- **Ver estado** de conexión en tiempo real
- **Gestión de prioridades** de las 3 redes

### ✅ Modo AP Automático (Fallback)
- Si **las 3 redes fallan**, el dispositivo crea un punto de acceso
- Permite reconfigurar credenciales sin cables
- Portal web de configuración integrado

### ✅ Indicador LED de Estado
- **LED apagado**: No conectado o en modo AP
- **LED parpadeando**: Intentando conectar
- **LED encendido fijo**: Conectado exitosamente

---

## 🚀 Inicio Rápido

### Primera Configuración

#### Opción 1: Configurar en el código (antes de compilar)

Edita `src/config.h` y define tus redes WiFi:

```cpp
// Red WiFi 1 (prioridad alta)
#define WIFI_SSID_1          "MiRedCasa"
#define WIFI_PASS_1          "MiPassword123"

// Red WiFi 2 (prioridad media)
#define WIFI_SSID_2          "RedTrabajo"
#define WIFI_PASS_2          "Password456"

// Red WiFi 3 (prioridad baja - opcional)
#define WIFI_SSID_3          "RedRespaldo"
#define WIFI_PASS_3          "Respaldo789"
```

Compila y sube el código. El dispositivo se conectará automáticamente.

#### Opción 2: Configurar vía portal web (primera vez)

Si no defines redes en el código:

1. El dispositivo creará un punto de acceso:
   - **SSID**: `alpaca_esp32_config`
   - **Contraseña**: `alpaca123`

2. Conéctate a esta red WiFi

3. Abre `http://192.168.4.1` en tu navegador

4. Configura tu red WiFi desde el portal

---

## 🌐 Portal Web de Gestión

Una vez conectado a la red WiFi, accede al portal de gestión:

```
http://[IP_DEL_DISPOSITIVO]:8080
```

O usando mDNS:

```
http://alpaca_esp32.local:8080
```

### Funcionalidades del Portal:

#### 📊 Estado de Conexión
- Ver si está conectado o desconectado
- SSID actual
- Dirección IP asignada
- Intensidad de señal (dBm)
- Hostname del dispositivo

#### 📋 Redes Configuradas
- Lista de las 3 redes WiFi guardadas
- Posición y prioridad de cada red
- Opción para eliminar redes

#### ➕ Añadir Nueva Red
- Campo para SSID
- Campo para contraseña
- Selector de posición (1, 2 o 3)
- Prioridad según posición:
  - **Posición 1**: Prioridad Alta (se intenta primero)
  - **Posición 2**: Prioridad Media
  - **Posición 3**: Prioridad Baja

#### 🔍 Escanear Redes WiFi
- Botón para escanear redes cercanas
- Muestra intensidad de señal
- Indica si está protegida o abierta
- Botón "Usar" para autocompletar SSID

#### 🔄 Reconectar
- Reinicia el dispositivo para aplicar cambios
- Útil después de modificar credenciales

---

## 🔄 Comportamiento de Conexión

### Secuencia de Conexión

Cuando el dispositivo arranca, sigue esta lógica:

```
1. Cargar credenciales guardadas o predefinidas
2. ¿Hay redes configuradas?
   NO → Entrar en modo AP fallback
   SÍ → Continuar

3. Para cada red (en orden 1 → 2 → 3):
   a. Intentar conectar (intento 1 de 3)
   b. ¿Conectado? SÍ → FIN ✅
   c. NO → Esperar 5 segundos
   d. Intentar conectar (intento 2 de 3)
   e. ¿Conectado? SÍ → FIN ✅
   f. NO → Esperar 5 segundos
   g. Intentar conectar (intento 3 de 3)
   h. ¿Conectado? SÍ → FIN ✅
   i. NO → Pasar a la siguiente red

4. ¿Se conectó a alguna red?
   NO → Entrar en modo AP fallback
   SÍ → Iniciar servidor web y mDNS
```

### Ejemplo de Salida Serial

#### Conexión exitosa (Red 1):
```
# ========================================
# WiFi Multi-AP Connection Manager
# ========================================
# Configured networks:
#   [1] MiRedCasa
#   [2] RedTrabajo
#   [3] RedRespaldo
# Total networks to try: 3
# ========================================
# Network 1 of 3
# ----------------------------------------
# Trying to connect to: MiRedCasa
#   Attempt 1 of 3
#   SUCCESS! Connected to WiFi
#   IP Address: 192.168.1.100
#   Signal: -45 dBm
# ========================================
# WiFi Connection Successful!
# ========================================
# mDNS: alpaca_esp32.local
# WiFi Web Manager started on port 8080
# Access at: http://192.168.1.100:8080
```

#### Fallo Red 1, éxito Red 2:
```
# Network 1 of 3
# ----------------------------------------
# Trying to connect to: MiRedCasa
#   Attempt 1 of 3
#   Failed
#   Retrying in 5 seconds...
#   Attempt 2 of 3
#   Failed
#   Retrying in 5 seconds...
#   Attempt 3 of 3
#   Failed
# Failed to connect to MiRedCasa
# Network 2 of 3
# ----------------------------------------
# Trying to connect to: RedTrabajo
#   Attempt 1 of 3
#   SUCCESS! Connected to WiFi
#   IP Address: 192.168.0.50
#   Signal: -62 dBm
# ========================================
# WiFi Connection Successful!
# ========================================
```

#### Todas las redes fallan (modo AP):
```
# Network 3 of 3
# ----------------------------------------
# Trying to connect to: RedRespaldo
#   Attempt 3 of 3
#   Failed
# Failed to connect to RedRespaldo
# ========================================
# ALL NETWORKS FAILED
# ========================================
# ========================================
# ENTERING FALLBACK ACCESS POINT MODE
# ========================================
# AP SSID: alpaca_esp32_config
# AP Password: alpaca123
# Connect to: http://192.168.4.1
# ========================================
```

---

## ⚙️ Configuración Avanzada

### Parámetros en `src/config.h`

```cpp
// Configuración WiFi Multi-AP
#define WIFI_MAX_APS         3        // Número máximo de redes (NO CAMBIAR)
#define WIFI_MAX_RETRIES     3        // Intentos por cada red (2-5 recomendado)
#define WIFI_RETRY_DELAY     5000     // ms entre reintentos (3000-10000)
#define WIFI_CONNECT_TIMEOUT 10       // Segundos por intento (5-15)

// Punto de acceso fallback
#define AP_SSID              "alpaca_esp32_config"
#define AP_PASSWORD          "alpaca123"  // Mínimo 8 caracteres

// Credenciales WiFi predefinidas (opcional)
#define WIFI_SSID_1          "TuRedWiFi"
#define WIFI_PASS_1          "TuPassword"

#define WIFI_SSID_2          ""  // Vacío = no configurada
#define WIFI_PASS_2          ""

#define WIFI_SSID_3          ""
#define WIFI_PASS_3          ""
```

### Ejemplos de Configuración

#### Conexión rápida (menos espera):
```cpp
#define WIFI_MAX_RETRIES     2     // Solo 2 intentos por red
#define WIFI_RETRY_DELAY     3000  // 3 segundos entre intentos
#define WIFI_CONNECT_TIMEOUT 8     // 8 segundos timeout
```

#### Conexión persistente (más tolerante):
```cpp
#define WIFI_MAX_RETRIES     5      // 5 intentos por red
#define WIFI_RETRY_DELAY     8000   // 8 segundos entre intentos
#define WIFI_CONNECT_TIMEOUT 15     // 15 segundos timeout
```

#### Solo usar 1 red:
```cpp
#define WIFI_SSID_1          "MiRed"
#define WIFI_PASS_1          "Password"

#define WIFI_SSID_2          ""  // Dejar vacío
#define WIFI_PASS_2          ""

#define WIFI_SSID_3          ""  // Dejar vacío
#define WIFI_PASS_3          ""
```

---

## 🛠️ Gestión de Redes

### Añadir Red vía Portal Web

1. Accede a `http://[IP]:8080`
2. En la sección "Añadir Nueva Red":
   - Introduce el **SSID** (nombre de la red)
   - Introduce la **contraseña**
   - Selecciona **posición** (1, 2 o 3)
3. Click en **"➕ Añadir Red"**
4. La red se guarda automáticamente en la memoria
5. Click en **"🔌 Reconectar"** para aplicar cambios

### Eliminar Red vía Portal Web

1. Accede a `http://[IP]:8080`
2. En "Redes Configuradas" verás la lista
3. Click en **"🗑️ Eliminar"** junto a la red
4. Confirma la eliminación
5. Click en **"🔌 Reconectar"** para aplicar cambios

### Cambiar Prioridad de Red

Para cambiar la prioridad, simplemente elimina y vuelve a añadir la red en la posición deseada.

### Escanear Redes Cercanas

1. Accede a `http://[IP]:8080`
2. En "Redes WiFi Disponibles" click en **"🔍 Escanear Redes"**
3. Espera unos segundos (el ESP32 escaneará)
4. Verás una tabla con:
   - SSID de cada red
   - Intensidad de señal (fuerte/media/débil)
   - Tipo de seguridad
5. Click en **"📥 Usar"** para autocompletar el formulario

---

## 🔐 Almacenamiento de Credenciales

### Dónde se Guardan

Las credenciales WiFi se almacenan en la **memoria no volátil (NVS)** del ESP32 usando la biblioteca `Preferences`.

- **Namespace**: `wifi`
- **Keys**:
  - `ssid0`, `pass0` → Red 1
  - `ssid1`, `pass1` → Red 2
  - `ssid2`, `pass2` → Red 3

### Prioridad de Carga

1. **Primero**: Intenta cargar desde NVS (credenciales guardadas vía web)
2. **Si no hay**: Usa las predefinidas en `config.h`

### Borrar Credenciales Guardadas

Para borrar todas las credenciales guardadas:

```cpp
Preferences preferences;
preferences.begin("wifi", false);
preferences.clear();
preferences.end();
```

O simplemente reflashea el dispositivo:
```bash
platformio run --target erase
platformio run --target upload
```

---

## 🚨 Solución de Problemas

### No puedo acceder al portal web

**Síntomas**: El navegador no carga `http://[IP]:8080`

**Soluciones**:
1. Verifica que el dispositivo está conectado:
   - Revisa el monitor serial
   - Busca el mensaje `# WiFi Connection Successful!`
2. Verifica la IP en el monitor serial
3. Intenta con mDNS: `http://alpaca_esp32.local:8080`
4. Asegúrate de estar en la misma red WiFi
5. Verifica que el puerto 8080 no esté bloqueado

### El dispositivo no se conecta a ninguna red

**Síntomas**: Siempre entra en modo AP

**Soluciones**:
1. Verifica las credenciales en `config.h`
2. Verifica que el SSID y contraseña son correctos
3. Asegúrate de que las redes están en alcance
4. Revisa el monitor serial para ver intentos de conexión
5. Aumenta `WIFI_CONNECT_TIMEOUT` a 15 segundos
6. Reduce la distancia al router

### El LED no funciona

**Síntomas**: El LED WiFi nunca se enciende

**Soluciones**:
1. Verifica que el pin 23 está disponible
2. Cambia el pin en `src/pins.h`:
   ```cpp
   #define PIN_WIFI_LED 2  // Usa GPIO2 o cualquier otro
   ```
3. Verifica que el LED está conectado correctamente

### Las redes guardadas no se cargan

**Síntomas**: El dispositivo no recuerda las redes configuradas

**Soluciones**:
1. Borra la partición NVS:
   ```bash
   platformio run --target erase
   ```
2. Vuelve a subir el código
3. Reconfigura las redes vía portal web

### El portal web no se actualiza

**Síntomas**: Los cambios no se reflejan en la interfaz

**Soluciones**:
1. Haz click en "🔄 Actualizar Estado"
2. Recarga la página (F5 o Ctrl+R)
3. Limpia la caché del navegador
4. Prueba en modo incógnito

### Error "Posición inválida" al añadir red

**Síntomas**: El portal muestra error al añadir red

**Soluciones**:
1. Asegúrate de seleccionar posición 1, 2 o 3
2. No intentes añadir más de 3 redes
3. Elimina una red existente antes de añadir otra

---

## 📡 Integración con ASCOM Alpaca

El sistema WiFi funciona en paralelo con el servidor ALPACA:

- **Puerto 8080**: Portal de gestión WiFi
- **Puerto 80**: Servidor ALPACA HTTP
- **Puerto 32227**: ALPACA UDP Discovery
- **Puerto 3117**: TCP Server (si aplica)

Todos los servicios están disponibles una vez conectado a WiFi.

---

## 🔄 Flujo Completo de Uso

### Caso 1: Primera vez, sin credenciales

```
1. Flashear código → Dispositivo arranca
2. No hay redes configuradas → Modo AP
3. Conectar a "alpaca_esp32_config" (password: alpaca123)
4. Abrir http://192.168.4.1
5. Configurar redes vía portal web
6. Guardar y reiniciar
7. Dispositivo se conecta a la red configurada
8. Acceder a http://[IP]:8080 para gestión futura
```

### Caso 2: Redes predefinidas en código

```
1. Editar config.h con credenciales
2. Flashear código → Dispositivo arranca
3. Intenta conectar a Red 1, 2, 3 en orden
4. Se conecta a la primera disponible
5. Portal web disponible en http://[IP]:8080
6. Gestión completa vía web sin reprogramar
```

### Caso 3: Cambiar de red WiFi

```
1. Acceder a http://[IP]:8080
2. Eliminar red antigua
3. Añadir nueva red en posición 1
4. Click en "Reconectar"
5. Dispositivo se reinicia y conecta a nueva red
```

### Caso 4: Red temporal (viaje, nuevo lugar)

```
1. Añadir nueva red en posición 3 (baja prioridad)
2. Reconectar
3. Cuando vuelvas a casa, la red principal (posición 1) tendrá prioridad
4. No necesitas eliminar la red temporal si hay espacio
```

---

## 📊 Monitoreo y Logs

### Via Monitor Serial

Abre el monitor serial a **115200 baudios** para ver:
- Estado de cada intento de conexión
- Intensidad de señal al conectar
- Errores de conexión
- IP asignada
- Estado del servidor web

### Via Portal Web

El portal web muestra en tiempo real:
- Estado de conexión actual
- SSID conectado
- IP asignada
- Intensidad de señal (RSSI)
- Hostname del dispositivo

---

## 🎓 Conceptos Técnicos

### Sistema de Prioridades

El sistema intenta las redes en orden **1 → 2 → 3**:

- **Red 1**: Máxima prioridad (ej: WiFi de casa)
- **Red 2**: Media prioridad (ej: WiFi del trabajo)
- **Red 3**: Baja prioridad (ej: WiFi de respaldo/móvil)

**No se puede cambiar el orden una vez definido**, pero se puede:
- Eliminar una red y añadirla en otra posición
- Reorganizar eliminando y añadiendo

### Reintentos por Red

Para cada red, el dispositivo hace **3 intentos**:
- **Intento 1**: 10 segundos → Espera 5s
- **Intento 2**: 10 segundos → Espera 5s
- **Intento 3**: 10 segundos → Pasa a siguiente red

**Tiempo total por red**: 3 × (10s + 5s) = ~45 segundos

**Tiempo total máximo**: 45s × 3 redes = **~135 segundos** (2 min 15s)

### Modo AP Fallback

Si las 3 redes fallan:
- WiFi.mode → `WIFI_AP`
- SSID → `alpaca_esp32_config`
- Password → `alpaca123`
- IP → `192.168.4.1`
- Portal → ESP_WiFiManager

El dispositivo permanece en modo AP hasta que configures una red válida.

---

## 🔮 Mejoras Futuras

Ideas para extender el sistema:

- [ ] Reconexión automática si se pierde WiFi durante operación
- [ ] Indicador LED con patrones diferentes (rápido, lento, SOS)
- [ ] Botón físico para forzar modo AP
- [ ] Notificación por email al cambiar de red
- [ ] Guardar historial de conexiones
- [ ] Página de estadísticas (tiempo conectado, cambios de red)
- [ ] API REST completa para integración externa
- [ ] Soporte para WPA3 Enterprise
- [ ] Balanceo automático según señal

---

## 📝 Notas de Versión

### v2.0 - Sistema Multi-AP
- ✅ Soporte para hasta 3 redes WiFi
- ✅ Portal web de gestión completa
- ✅ Sistema de prioridades
- ✅ Reintentos configurables
- ✅ Modo AP fallback automático
- ✅ Almacenamiento persistente en NVS
- ✅ Escaneo de redes disponibles
- ✅ Indicador LED de estado
- ✅ Interface web responsive

### v1.0 - Sistema Básico
- Sistema WiFi simple con ESP_WiFiManager
- Portal de configuración básico
- Sin soporte multi-AP

---

**Versión**: 2.0
**Fecha**: 2025
**Plataforma**: ESP32 con Arduino Framework
**Dependencias**: ESP_WiFiManager, ESPAsyncWebServer, ArduinoJson, Preferences

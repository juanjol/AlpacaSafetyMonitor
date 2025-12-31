# Multi-AP WiFi Management - Alpaca ESP32 Safety Monitor

## 🎯 Key Features

The device includes an **advanced WiFi management system** with support for **multiple access points** and complete web-based management.

### ✅ Multi-AP System (Up to 3 Networks)
- Configure **up to 3 different WiFi networks** with priority
- Device will automatically attempt connection in priority order
- **3 attempts per network** before moving to the next
- **10 second timeout** per attempt (configurable)
- **5 second wait** between retries (configurable)

### ✅ Web Management Portal
- **Complete web interface** on port 8080
- **WiFi network scanning** for available networks
- **Add/remove networks** without reprogramming
- **Real-time connection status** viewing
- **Priority management** for the 3 networks

### ✅ Automatic AP Mode (Fallback)
- If **all 3 networks fail**, device creates an access point
- Allows credential reconfiguration without cables
- Integrated web configuration portal

### ✅ LED Status Indicator
- **LED off**: Not connected or in AP mode
- **LED blinking**: Attempting connection
- **LED solid on**: Successfully connected

---

## 🚀 Quick Start

### Initial Setup

#### Option 1: Configure in code (before compiling)

Edit `src/config.h` and define your WiFi networks:

```cpp
// WiFi Network 1 (high priority)
#define WIFI_SSID_1          "HomeNetwork"
#define WIFI_PASS_1          "MyPassword123"

// WiFi Network 2 (medium priority)
#define WIFI_SSID_2          "WorkNetwork"
#define WIFI_PASS_2          "Password456"

// WiFi Network 3 (low priority - optional)
#define WIFI_SSID_3          "BackupNetwork"
#define WIFI_PASS_3          "Backup789"
```

Compile and upload the code. Device will connect automatically.

#### Option 2: Configure via web portal (first time)

If you don't define networks in code:

1. Device will create an access point:
   - **SSID**: `alpaca_esp32_config`
   - **Password**: `alpaca123`

2. Connect to this WiFi network

3. Open `http://192.168.4.1` in your browser

4. Configure your WiFi network from the portal

---

## 🌐 Web Management Portal

Once connected to WiFi, access the management portal:

```
http://[DEVICE_IP]:8080
```

Or using mDNS:

```
http://alpaca_esp32.local:8080
```

### Portal Features:

#### 📊 Connection Status
- View connected/disconnected status
- Current SSID
- Assigned IP address
- Signal strength (dBm)
- Device hostname

#### 📋 Configured Networks
- List of 3 saved WiFi networks
- Position and priority of each network
- Option to remove networks

#### ➕ Add New Network
- SSID field
- Password field
- Position selector (1, 2, or 3)
- Priority by position:
  - **Position 1**: High Priority (tried first)
  - **Position 2**: Medium Priority
  - **Position 3**: Low Priority

#### 🔍 Scan WiFi Networks
- Button to scan nearby networks
- Shows signal strength
- Indicates if protected or open
- "Use" button to auto-fill SSID

#### 🔄 Reconnect
- Restart device to apply changes
- Useful after modifying credentials

---

## 🔄 Connection Behavior

### Connection Sequence

When device boots, it follows this logic:

```
1. Load saved or predefined credentials
2. Are networks configured?
   NO → Enter fallback AP mode
   YES → Continue

3. For each network (in order 1 → 2 → 3):
   a. Try to connect (attempt 1 of 3)
   b. Connected? YES → END ✅
   c. NO → Wait 5 seconds
   d. Try to connect (attempt 2 of 3)
   e. Connected? YES → END ✅
   f. NO → Wait 5 seconds
   g. Try to connect (attempt 3 of 3)
   h. Connected? YES → END ✅
   i. NO → Move to next network

4. Did it connect to any network?
   NO → Enter fallback AP mode
   YES → Start web server and mDNS
```

### Serial Output Examples

#### Successful connection (Network 1):
```
# ========================================
# WiFi Multi-AP Connection Manager
# ========================================
# Configured networks:
#   [1] HomeNetwork
#   [2] WorkNetwork
#   [3] BackupNetwork
# Total networks to try: 3
# ========================================
# Network 1 of 3
# ----------------------------------------
# Trying to connect to: HomeNetwork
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

#### Network 1 fails, Network 2 succeeds:
```
# Network 1 of 3
# ----------------------------------------
# Trying to connect to: HomeNetwork
#   Attempt 1 of 3
#   Failed
#   Retrying in 5 seconds...
#   Attempt 2 of 3
#   Failed
#   Retrying in 5 seconds...
#   Attempt 3 of 3
#   Failed
# Failed to connect to HomeNetwork
# Network 2 of 3
# ----------------------------------------
# Trying to connect to: WorkNetwork
#   Attempt 1 of 3
#   SUCCESS! Connected to WiFi
#   IP Address: 192.168.0.50
#   Signal: -62 dBm
# ========================================
# WiFi Connection Successful!
# ========================================
```

#### All networks fail (AP mode):
```
# Network 3 of 3
# ----------------------------------------
# Trying to connect to: BackupNetwork
#   Attempt 3 of 3
#   Failed
# Failed to connect to BackupNetwork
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

## ⚙️ Advanced Configuration

### Parameters in `src/config.h`

```cpp
// Multi-AP WiFi Configuration
#define WIFI_MAX_APS         3        // Maximum networks (DO NOT CHANGE)
#define WIFI_MAX_RETRIES     3        // Attempts per network (2-5 recommended)
#define WIFI_RETRY_DELAY     5000     // ms between retries (3000-10000)
#define WIFI_CONNECT_TIMEOUT 10       // Seconds per attempt (5-15)

// Fallback access point
#define AP_SSID              "alpaca_esp32_config"
#define AP_PASSWORD          "alpaca123"  // Minimum 8 characters

// Predefined WiFi credentials (optional)
#define WIFI_SSID_1          "YourNetwork"
#define WIFI_PASS_1          "YourPassword"

#define WIFI_SSID_2          ""  // Empty = not configured
#define WIFI_PASS_2          ""

#define WIFI_SSID_3          ""
#define WIFI_PASS_3          ""
```

### Configuration Examples

#### Fast connection (less waiting):
```cpp
#define WIFI_MAX_RETRIES     2     // Only 2 attempts per network
#define WIFI_RETRY_DELAY     3000  // 3 seconds between attempts
#define WIFI_CONNECT_TIMEOUT 8     // 8 second timeout
```

#### Persistent connection (more tolerant):
```cpp
#define WIFI_MAX_RETRIES     5      // 5 attempts per network
#define WIFI_RETRY_DELAY     8000   // 8 seconds between attempts
#define WIFI_CONNECT_TIMEOUT 15     // 15 second timeout
```

#### Use only 1 network:
```cpp
#define WIFI_SSID_1          "MyNetwork"
#define WIFI_PASS_1          "Password"

#define WIFI_SSID_2          ""  // Leave empty
#define WIFI_PASS_2          ""

#define WIFI_SSID_3          ""  // Leave empty
#define WIFI_PASS_3          ""
```

---

## 🛠️ Network Management

### Add Network via Web Portal

1. Access `http://[IP]:8080`
2. In "Add New Network" section:
   - Enter **SSID** (network name)
   - Enter **password**
   - Select **position** (1, 2, or 3)
3. Click **"➕ Add Network"**
4. Network is automatically saved to memory
5. Click **"🔌 Reconnect"** to apply changes

### Remove Network via Web Portal

1. Access `http://[IP]:8080`
2. In "Configured Networks" you'll see the list
3. Click **"🗑️ Remove"** next to the network
4. Confirm removal
5. Click **"🔌 Reconnect"** to apply changes

### Change Network Priority

To change priority, simply remove and re-add the network in the desired position.

### Scan Nearby Networks

1. Access `http://[IP]:8080`
2. In "Available WiFi Networks" click **"🔍 Scan Networks"**
3. Wait a few seconds (ESP32 will scan)
4. You'll see a table with:
   - SSID of each network
   - Signal strength (strong/medium/weak)
   - Security type
5. Click **"📥 Use"** to auto-fill the form

---

## 🔐 Credential Storage

### Where They're Stored

WiFi credentials are stored in **ESP32 non-volatile memory (NVS)** using the `Preferences` library.

- **Namespace**: `wifi`
- **Keys**:
  - `ssid0`, `pass0` → Network 1
  - `ssid1`, `pass1` → Network 2
  - `ssid2`, `pass2` → Network 3

### Loading Priority

1. **First**: Try to load from NVS (credentials saved via web)
2. **If none**: Use predefined ones from `config.h`

### Clear Saved Credentials

To clear all saved credentials:

```cpp
Preferences preferences;
preferences.begin("wifi", false);
preferences.clear();
preferences.end();
```

Or simply reflash the device:
```bash
platformio run --target erase
platformio run --target upload
```

---

## 🚨 Troubleshooting

### Cannot access web portal

**Symptoms**: Browser doesn't load `http://[IP]:8080`

**Solutions**:
1. Verify device is connected:
   - Check serial monitor
   - Look for message `# WiFi Connection Successful!`
2. Verify IP in serial monitor
3. Try with mDNS: `http://alpaca_esp32.local:8080`
4. Ensure you're on the same WiFi network
5. Verify port 8080 isn't blocked

### Device doesn't connect to any network

**Symptoms**: Always enters AP mode

**Solutions**:
1. Verify credentials in `config.h`
2. Verify SSID and password are correct
3. Ensure networks are in range
4. Check serial monitor to see connection attempts
5. Increase `WIFI_CONNECT_TIMEOUT` to 15 seconds
6. Reduce distance to router

### LED doesn't work

**Symptoms**: WiFi LED never lights up

**Solutions**:
1. Verify pin 23 is available
2. Change pin in `src/pins.h`:
   ```cpp
   #define PIN_WIFI_LED 2  // Use GPIO2 or any other
   ```
3. Verify LED is connected correctly

### Saved networks not loading

**Symptoms**: Device doesn't remember configured networks

**Solutions**:
1. Erase NVS partition:
   ```bash
   platformio run --target erase
   ```
2. Re-upload code
3. Reconfigure networks via web portal

### Web portal doesn't update

**Symptoms**: Changes not reflected in interface

**Solutions**:
1. Click "🔄 Refresh Status"
2. Reload page (F5 or Ctrl+R)
3. Clear browser cache
4. Try in incognito mode

### "Invalid position" error when adding network

**Symptoms**: Portal shows error when adding network

**Solutions**:
1. Ensure you select position 1, 2, or 3
2. Don't try to add more than 3 networks
3. Remove an existing network before adding another

---

## 📡 ASCOM Alpaca Integration

WiFi system works in parallel with ALPACA server:

- **Port 8080**: WiFi management portal
- **Port 80**: ALPACA HTTP server
- **Port 32227**: ALPACA UDP Discovery
- **Port 3117**: TCP Server (if applicable)

All services available once connected to WiFi.

---

## 🔄 Complete Usage Flow

### Case 1: First time, no credentials

```
1. Flash code → Device boots
2. No networks configured → AP mode
3. Connect to "alpaca_esp32_config" (password: alpaca123)
4. Open http://192.168.4.1
5. Configure networks via web portal
6. Save and restart
7. Device connects to configured network
8. Access http://[IP]:8080 for future management
```

### Case 2: Predefined networks in code

```
1. Edit config.h with credentials
2. Flash code → Device boots
3. Tries to connect to Network 1, 2, 3 in order
4. Connects to first available
5. Web portal available at http://[IP]:8080
6. Complete management via web without reprogramming
```

### Case 3: Change WiFi network

```
1. Access http://[IP]:8080
2. Remove old network
3. Add new network in position 1
4. Click "Reconnect"
5. Device restarts and connects to new network
```

### Case 4: Temporary network (travel, new location)

```
1. Add new network in position 3 (low priority)
2. Reconnect
3. When you return home, main network (position 1) will have priority
4. No need to remove temporary network if there's space
```

---

## 📊 Monitoring and Logs

### Via Serial Monitor

Open serial monitor at **115200 baud** to see:
- Status of each connection attempt
- Signal strength when connecting
- Connection errors
- Assigned IP
- Web server status

### Via Web Portal

Web portal shows in real-time:
- Current connection status
- Connected SSID
- Assigned IP
- Signal strength (RSSI)
- Device hostname

---

## 🎓 Technical Concepts

### Priority System

System tries networks in order **1 → 2 → 3**:

- **Network 1**: Maximum priority (e.g., home WiFi)
- **Network 2**: Medium priority (e.g., work WiFi)
- **Network 3**: Low priority (e.g., backup/mobile WiFi)

**Order cannot be changed once defined**, but you can:
- Remove a network and add it in another position
- Reorganize by removing and adding

### Retries per Network

For each network, device makes **3 attempts**:
- **Attempt 1**: 10 seconds → Wait 5s
- **Attempt 2**: 10 seconds → Wait 5s
- **Attempt 3**: 10 seconds → Move to next network

**Total time per network**: 3 × (10s + 5s) = ~45 seconds

**Maximum total time**: 45s × 3 networks = **~135 seconds** (2 min 15s)

### Fallback AP Mode

If all 3 networks fail:
- WiFi.mode → `WIFI_AP`
- SSID → `alpaca_esp32_config`
- Password → `alpaca123`
- IP → `192.168.4.1`
- Portal → ESP_WiFiManager

Device remains in AP mode until you configure a valid network.

---

## 🔮 Future Improvements

Ideas to extend the system:

- [ ] Automatic reconnection if WiFi drops during operation
- [ ] LED indicator with different patterns (fast, slow, SOS)
- [ ] Physical button to force AP mode
- [ ] Email notification when changing networks
- [ ] Connection history logging
- [ ] Statistics page (time connected, network changes)
- [ ] Complete REST API for external integration
- [ ] WPA3 Enterprise support
- [ ] Automatic balancing by signal strength

---

## 📝 Version Notes

### v2.0 - Multi-AP System
- ✅ Support for up to 3 WiFi networks
- ✅ Complete web management portal
- ✅ Priority system
- ✅ Configurable retries
- ✅ Automatic fallback AP mode
- ✅ Persistent storage in NVS
- ✅ Available network scanning
- ✅ LED status indicator
- ✅ Responsive web interface

### v1.0 - Basic System
- Simple WiFi system with ESP_WiFiManager
- Basic configuration portal
- No multi-AP support

---

**Version**: 2.0
**Date**: 2025
**Platform**: ESP32 with Arduino Framework
**Dependencies**: ESP_WiFiManager, ESPAsyncWebServer, ArduinoJson, Preferences

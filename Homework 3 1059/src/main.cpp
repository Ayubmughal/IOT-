/*
 * Homework-3: ESP32 Wi-Fi Connection Using Static IP Address
 * Course : Embedded IoT Systems
 * Student: Ayub mughal (24-NTU-CS-FL-1059)
 *
 * The ESP32 runs in Station (STA) mode, gets a manually configured
 * IP address via WiFi.config() (called BEFORE WiFi.begin()), connects
 * to Wi-Fi, and prints its network configuration to the Serial Monitor.
 *
 * Build environments (see platformio.ini):
 *   wokwi          -> Wokwi simulation (defines WOKWI_SIM)
 *   esp32_physical -> real ESP32 board
 */

#include <Arduino.h>
#include <WiFi.h>

#ifdef WOKWI_SIM
// ---------------- Wokwi simulation (Wokwi-GUEST network 10.13.37.0/24) ----
const char* WIFI_SSID     = "Wokwi-GUEST";   // open network, no password
const char* WIFI_PASSWORD = "";

IPAddress staticIP(10, 13, 37, 200);         // ESP32 address
IPAddress gatewayIP(10, 13, 37, 1);          // Wokwi gateway
IPAddress subnetMask(255, 255, 255, 0);      // Subnet Mask
IPAddress primaryDNS(8, 8, 8, 8);            // Google DNS
IPAddress secondaryDNS(8, 8, 4, 4);          // optional
#else
// ---------------- Physical ESP32 + real Wi-Fi ------------------------------
const char* WIFI_SSID     = "Ayyub Shahid";
const char* WIFI_PASSWORD = "ayyub592";

// Gateway and Subnet Mask taken from `ipconfig` on the PC.
// The PC is 192.168.100.14, so the ESP32 uses a different free address (.200).
IPAddress staticIP(192, 168, 100, 200);      // ESP32 address
IPAddress gatewayIP(192, 168, 100, 1);       // Default Gateway
IPAddress subnetMask(255, 255, 255, 0);      // Subnet Mask
IPAddress primaryDNS(8, 8, 8, 8);            // Google DNS
IPAddress secondaryDNS(8, 8, 4, 4);          // optional
#endif

const unsigned long CONNECT_TIMEOUT_MS = 20000;  // stop trying after 20 s

void printNetworkConfig() {
  Serial.println("WiFi Connected Successfully!");
  Serial.println("Network Configuration:");
  Serial.print("IP Address: ");    Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");       Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet Mask: ");   Serial.println(WiFi.subnetMask());
  Serial.print("Primary DNS: ");   Serial.println(WiFi.dnsIP(0));
  Serial.print("Secondary DNS: "); Serial.println(WiFi.dnsIP(1));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 1) Station mode: ESP32 joins an existing Wi-Fi network as a client
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);   // clear any old connection state
  delay(100);

  // 2) Manual network settings - MUST be called before WiFi.begin()
  if (!WiFi.config(staticIP, gatewayIP, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration failed!");
  }

  // 3) Connect
  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // 4) Wait for WL_CONNECTED (with timeout)
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startTime < CONNECT_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  // 5) Show result
  if (WiFi.status() == WL_CONNECTED) {
    printNetworkConfig();
  } else {
    Serial.println("WiFi connection FAILED. Check SSID, password and static IP settings.");
  }
}

void loop() {
  // Reconnect if the connection drops
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi lost. Reconnecting...");
    WiFi.reconnect();
    delay(5000);
  }
  delay(1000);
}
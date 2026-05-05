#include <WiFi.h>
#include <WiFiUdp.h>

#define WIFI_SSID "RC_CAR_WIFI"
#define WIFI_PASS "123456789" 

const int UDP_PORT = 5000;

struct PacketData {
  int16_t throttle; 
  int16_t steering;
};

// --------------------------------------------------------
// --- ESP32 Pin Mapping ---
// --------------------------------------------------------
const int JOY_THROTTLE_PIN = 35; // Y axis
const int JOY_STEERING_PIN = 34; // X axis
// --------------------------------------------------------

// --------------------------------------------------------
// --- NETWORK SETTINGS ---
// --------------------------------------------------------
WiFiUDP udp;

// Define fixed IP for the Remote (Gateway)
IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

const char *UDP_ADDR = "192.168.4.255"; 

PacketData data; 
// --------------------------------------------------------

void setup() {

  Serial.begin(115200);
  Serial.println("\n--- Remote Control Startup (AP Mode) ---");

  // 1. Force network config to ensure IP is 192.168.4.1
  // This ensures the .255 broadcast address always works mathematically.
  if (!WiFi.softAPConfig(local_IP, gateway, subnet)) {
    Serial.println("AP Config Failed");
  }

  // 2. Start WiFi Access Point
  // Make sure WIFI_SSID and WIFI_PASS are defined in shared.h
  WiFi.softAP(WIFI_SSID, WIFI_PASS);

  Serial.print("AP Started! Connect Mac and RPi to: ");
  Serial.println(WIFI_SSID);
  Serial.print("Remote IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.print("UDP Broadcast target: ");
  Serial.println(UDP_ADDR);
}

void compensateData(int inThrottle, int inSteering) {
  // Deadzone logic
  if ((inThrottle <= 20) && (inThrottle >= -36)) data.throttle = 0;
  if ((inSteering <= 29) &&  (inSteering >= -50)) data.steering = 0;
}

void loop() {

  // Read raw ADC values (Range 0 to 4095)
  int rawThrottle = analogRead(JOY_THROTTLE_PIN);
  int rawSteering = analogRead(JOY_STEERING_PIN);

  // Mapping raw throttle value to backward (-255) and forward (255)
  data.throttle = map(rawThrottle, 0, 4095, -255, 255);

  // Mapping raw steering value to full left (-90) and full right (90)
  // TODO : Set min - max values with true angle measurement
  data.steering = map(rawSteering, 0, 4095, -90, 90);

  // Compensating data noise (Deadzone)
  compensateData(data.throttle, data.steering);
  
  // Sending data via Broadcast
  udp.beginPacket(UDP_ADDR, UDP_PORT);
  udp.write((const uint8_t*)&data, sizeof(PacketData));
  udp.endPacket();

  // Debug to verify values on serial port
  Serial.printf("RawT: %d -> Throt: %d | RawS: %d -> Steer: %d\n", 
                rawThrottle, data.throttle, rawSteering, data.steering);

  // 50Hz (approx 50 commands per second)
  delay(20);
}
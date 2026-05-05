#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESP32Servo.h>

#define WIFI_SSID "RC_CAR_WIFI"
#define WIFI_PASS "123456789"

const int UDP_PORT = 5000;

// --- PINS ---
const int PIN_IN3   = 26;
const int PIN_IN4   = 25;
const int SERVO_PIN = 27; 

// --- PWM MOTORS ---
#define PWM_FREQ 1000  
#define PWM_RES  8

Servo steeringServo;
WiFiUDP udp;

struct __attribute__((packed)) PacketData {
  int16_t throttle;
  int16_t steering;
};

PacketData data = {0, 0};
unsigned long lastRecvTime = 0;
bool isRemoteActive = false;

void stopCar() {
  ledcWrite(PIN_IN3, 0);
  ledcWrite(PIN_IN4, 0);
}

void driveCar(int throttle, int steering) {

  // SERVO 
  int servoAngle = map(steering, -90, 90, 10, 165);
  servoAngle = constrain(servoAngle, 10, 165);
  
  Serial.printf("Steering input: %d -> Servo angle: %d\n", steering, servoAngle);
  steeringServo.write(servoAngle);

  // MOTORS
  if (abs(throttle) < 20) { // Removing noise at RX
    stopCar();
    return;
  }

  int speedPWM = abs(throttle);
  speedPWM = constrain(speedPWM, 0, 255);

  if (throttle > 0) {
    ledcWrite(PIN_IN3, 0);
    ledcWrite(PIN_IN4, speedPWM);
  } else {
    ledcWrite(PIN_IN3, speedPWM);
    ledcWrite(PIN_IN4, 0);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Initialisation servo...");
  steeringServo.setPeriodHertz(50);
  steeringServo.attach(SERVO_PIN, 1000, 2000); 
  
  steeringServo.write(87); // Starting full effective axis

  ledcAttach(PIN_IN3, PWM_FREQ, PWM_RES);
  ledcAttach(PIN_IN4, PWM_FREQ, PWM_RES);
  stopCar();

  Serial.print("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nSuccessfully Connected to Wifi !");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi !");
  }

  udp.begin(UDP_PORT);
  Serial.println("UDP successfully started on port 5000");
}

void loop() {
  int packetSize = udp.parsePacket();

  if (packetSize == sizeof(PacketData)) {
    udp.read((char*)&data, sizeof(PacketData));
    
    lastRecvTime = millis();
    isRemoteActive = true;

    Serial.printf("Packet RX -> Throttle : %d | Steering : %d\n", data.throttle, data.steering);
    driveCar(data.throttle, data.steering);
  }
  else if (packetSize > 0) {
    Serial.printf("⚠️ Incorrect packet format : %d bytes (instead of : %d)\n", 
                  packetSize, sizeof(PacketData));
    udp.flush(); // removing RX stack 
  }

  // FAILSAFE
  if (millis() - lastRecvTime > 500 && isRemoteActive) {
    Serial.println("Signal lost - STOP");
    stopCar();
    steeringServo.write(87);
    isRemoteActive = false;
  }
}
#pragma once 

#define WIFI_SSID "RC_CAR_WIFI"
#define WIFI_PASS "12345678" 

#include <WiFi.h>
#include <WiFiUdp.h>

const int UDP_PORT = 4210;

struct PacketData {
  int16_t throttle; 
  int16_t steering;
};
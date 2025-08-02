#ifndef AP_H
#define AP_H
#include <Arduino.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>

#ifndef APSSID
#define APSSID "Test"
#define APPSK "12345678"
#endif

class AP {
   private:
    const char *ssid = APSSID;
    const char *pass = APPSK;
    IPAddress local_ip;
    IPAddress gateway;
    IPAddress subnet;

   public:
    AP();
    void beginAP();
};
#endif
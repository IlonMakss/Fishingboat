#include <Arduino.h>
#include <ArduinoJson.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <GyverPortal.h>
#include <WebSocketsServer.h>

#include "AP.h"
#include "Echolot.h"
#include "INDEX.h"
#include "MOTION.h"

ESP8266WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);
AP myAP;
GyverPortal ui;
MOTION mM;
Echolot echolot;

int x = 0, y = 0;

int parseNumber(char* str) {
    // Пропускаем нецифровые символы (включая минус)
    while (*str && !isdigit(*str) && *str != '-' && *str != '+') {
        str++;
    }
    if (*str == '\0') return 0;

    return atoi(str);  // atoi сама обработает знак и цифры
}

void json(const char* message) {
    String jsonStr = String((char*)message);  // Переименовали переменную

    char jsonChar[jsonStr.length() + 1];
    jsonStr.toCharArray(jsonChar, sizeof(jsonChar));

    char* ptr = jsonChar;

    char* xStart = strstr(ptr, "\"x\":");
    if (xStart) {
        xStart += 4;
        x = parseNumber(xStart);
    }

    char* yStart = strstr(ptr, "\"y\":");
    if (yStart) {
        yStart += 4;
        y = parseNumber(yStart);
    }
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    if (type == WStype_TEXT) {
        String message = String((char*)payload);
        json(message.c_str());
        Serial.printf("x: %d, y: %d\n", x, y);
        mM.Move(x, y);
        /*int distance = echolot.addValue(echolot.getDistance());
        DynamicJsonDocument doc(1024);
        doc["distance"] = distance;
        String jsonResponse;
        serializeJson(doc, jsonResponse);

        webSocket.sendTXT(num, jsonResponse);*/
    }
}
void handleDistance() {
    int distance = echolot.addValue(echolot.getDistance());
    DynamicJsonDocument doc(1024);
    doc["distance"] = distance;
    doc["timestamp"] = millis();
    String jsonResponse;
    serializeJson(doc, jsonResponse);
    server.send(200, "application/json", jsonResponse);
}
void setup() {
    myAP.beginAP();
    mM.MOTIONInit();
    echolot.begin();

    Serial.begin(9600);
    Serial.print("wew");
    /*ui.attachBuild(build);
    ui.attach(action);
    ui.start();*/

    webSocket.begin();
    webSocket.onEvent(webSocketEvent);
    server.on("/", HTTP_GET, []() {
        Serial.println("Web Server: received a web page request");
        String html = HTML_CONTENT;  // Use the HTML content from the index.h file
        server.send(200, "text/html", html);
    });
    /*server.on("/distance", handleDistance);*/
    server.begin();
}

void loop() {
    /* ui.tick();*/

    /* int filteredDistance = echolot.addValue(echolot.getDistance());
     Serial.print("Filtered: ");
     Serial.println(filteredDistance);

     if (webSocket.connectedClients() > 0) {
         DynamicJsonDocument doc(1024);
         doc["distance"] = filteredDistance;
         doc["timestamp"] = millis();
         String jsonResponse;
         serializeJson(doc, jsonResponse);
         webSocket.broadcastTXT(jsonResponse);
     }*/

    server.handleClient();
    webSocket.loop();
    delay(5);
}

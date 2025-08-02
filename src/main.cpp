#include <Arduino.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <GyverPortal.h>

#include "AP.h"
#include "MOTION.h"

ESP8266WebServer server(80);
AP myAP;
GyverPortal ui;
MOTION mM;
int s;
bool valSwitch;
void build() {
    GP.BUILD_BEGIN();
    GP.THEME(GP_DARK);

    GP.BUTTON("up", "Up");
    GP.BUTTON("left", "Left");
    GP.BUTTON("right", "Right");  // + id компонента, данные с которого кнопка отправит данные по click
    GP.BUTTON("down", "Down");
    GP.CHECK("chk1");

    GP.BUILD_END();
}

void action() {
    if (ui.click()) {
        if (ui.click("up")) {
            mM.up();
        } else if (ui.click("down")) {
            mM.down();
        } else if (ui.click("left")) {
            mM.left();
        } else if (ui.click("right")) {
            mM.right();
        } else if (ui.click("chk1")) {
            /*valSwitch = !valSwitch;  // Toggle switch state
            mM.sw(valSwitch);*/
        }
    }
}
void setup() {
    analogWriteResolution(16);

    myAP.beginAP();
    Serial.begin(9600);
    Serial.print("wew");
    ui.attachBuild(build);
    ui.attach(action);
    ui.start();
    mM.MOTIONInit();
}

void loop() {
    ui.tick();
}

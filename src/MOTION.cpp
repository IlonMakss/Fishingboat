#include "MOTION.h"

#include <Arduino.h>
#include <Servo.h>
Servo myServo;  // Now defined once, here

MOTION::MOTION() {

};
void MOTION::MOTIONInit() {
    pinMode(14, OUTPUT);  // up
    digitalWrite(14, LOW);
    pinMode(12, OUTPUT);  // down
    digitalWrite(12, LOW);

    myServo.attach(4, 544, 2444);
    myServo.write(90);  // Attach the servo on pin 2
}
void MOTION::up() {
    digitalWrite(12, LOW);
    digitalWrite(14, HIGH);
    Serial.print("Up\n");
    delay(200);
    digitalWrite(14, LOW);
};
void MOTION::right() {
    myServo.write(135);
    delay(100);
    myServo.write(90);  // Turn servo to the right
    Serial.print("Right\n");
};
void MOTION::left() {
    myServo.write(45);
    delay(100);
    myServo.write(90);
    Serial.print("Left\n");
};
void MOTION::down() {
    digitalWrite(14, LOW);
    digitalWrite(12, HIGH);
    Serial.print("Down\n");
    delay(200);
    digitalWrite(12, LOW);
};

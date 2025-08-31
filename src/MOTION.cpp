#include "MOTION.h"

#include <Arduino.h>
#include <Servo.h>
Servo myServo;  // Now defined once, here

MOTION::MOTION() {

};
void MOTION::MOTIONInit() {
    analogWriteResolution(16);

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
};
void MOTION::right() {
    myServo.write(135);
};
void MOTION::left() {
    myServo.write(45);
};
void MOTION::down() {
    digitalWrite(14, LOW);
    digitalWrite(12, HIGH);
};
void MOTION::stopTurn() {
    myServo.write(90);  // Turn servo to the right
}
void MOTION::stopMove() {
    digitalWrite(12, LOW);
    digitalWrite(14, LOW);
}
void MOTION::Move(int x, int y) {
    if (y < -3) {
        down();
    } else if (y > 3) {
        up();
    } else {
        stopMove();
    }

    if (x < -3) {
        left();
    } else if (x > 3) {
        right();
    } else {
        stopTurn();
    }
}
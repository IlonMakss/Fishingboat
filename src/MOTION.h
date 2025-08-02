#ifndef MOTION_H
#define MOTION_H
#include <Arduino.h>
#include <Servo.h>
extern Servo myServo;
class MOTION {
   private:
   public:
    MOTION();
    void MOTIONInit();
    void up();
    void right();
    void left();
    void down();
    void sw(bool valSwitch);
};
#endif
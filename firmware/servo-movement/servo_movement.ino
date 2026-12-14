#include <ESP32Servo.h>

Servo joint1;
Servo joint2;
int j1Angle;
int j2Angle;

void setup() {
  joint1.attach(16, 500, 2400);
  joint2.attach(17, 500, 2400);

  j1Angle = 90;
  joint1.write(j1Angle);
  j2Angle = 90;
  joint2.write(j2Angle);
}

void loop() {
  moveTo(joint1, j1Angle, 180, 3);
  //moveTo(joint2, j2Angle, 90, 3);
  moveTo(joint1, j1Angle, 0, 3);
  //moveTo(joint2, j2Angle, 0, 3);
  
}

void moveTo(Servo &s, int &current, int target, int stepDelay) {
  while(current != target) {
    if(current > target) {
      current -= 1;
    } else {
      current += 1;
    }
    s.write(current);
    delay(stepDelay);
  }

}
// No ESP32Servo library needed: we drive the PWM hardware directly.

const int PWM_FREQ = 50;   // 50 Hz → 20 ms period
const int PWM_BITS = 16;   // 16-bit resolution → ~0.3 µs per tick

struct Joint {
  int pin;
  int curDegree;
  int targetDegree;
  unsigned long lastStep;
  int stepDelay = 20;
};

// Convert a pulse width in µs to a 16-bit duty value and send it
void writeServoUs(int pin, int pulseUs) {
  uint32_t duty = (uint32_t)pulseUs * 65536UL / 20000UL;
  ledcWrite(pin, duty);
}

// Convert an angle (0–180°) to a pulse width (500–2400 µs)
void writeAngle(Joint &j, int angle) {
  angle = constrain(angle, 0, 180);
  writeServoUs(j.pin, 500 + angle * 1900 / 180);
}

void joint(Joint &j, int pin, int cur, int target) {
  j.pin = pin;
  ledcAttach(pin, PWM_FREQ, PWM_BITS);
  j.curDegree = cur;
  j.targetDegree = target;
  j.lastStep = 0;
  writeAngle(j, cur);
}

void updateJoint(Joint &j) {
  if (millis() - j.lastStep >= j.stepDelay && j.curDegree != j.targetDegree) {
    if (j.curDegree > j.targetDegree) {
      j.curDegree -= 1;
    } else {
      j.curDegree += 1;
    }
    writeAngle(j, j.curDegree);
    j.lastStep = millis();
  }
  if(millis() - j.lastStep >= j.stepDelay && j.curDegree == j.targetDegree) {
    j.targetDegree = 180 - j.curDegree;
  }
}

Joint joint1;
Joint joint2;
Joint joint3;
Joint joint4;

void setup() {
  joint(joint1, 26, 0, 180);
  joint(joint2, 27, 0, 180);
  joint(joint3, 32, 0, 180);
  joint(joint4, 33, 0, 180);
}

void loop() {
  updateJoint(joint1);
  updateJoint(joint2);
  updateJoint(joint3);
  updateJoint(joint4);
}
// No ESP32Servo library needed: we drive the PWM hardware directly.

const int PWM_FREQ = 50;   // 50 Hz → 20 ms period
const int PWM_BITS = 16;   // 16-bit resolution → ~0.3 µs per tick

struct Joint {
  int pin1;
  int pin2 = -1;
  int curDegree;
  int targetDegree;
  unsigned long lastStep;
  int stepDelay = 20;
  int stepSize = 3;
  int trim = 0;
};

// Convert a pulse width in µs to a 16-bit duty value and send it
void writeServoUs(int pin, int pulseUs) {
  uint32_t duty = (uint32_t)pulseUs * 65536UL / 20000UL;
  ledcWrite(pin, duty);
}

// Convert an angle (0–180°) to a pulse width (500–2400 µs)
void writeAngle(Joint &j, int angle) {
  angle = constrain(angle, 0, 180);
  writeServoUs(j.pin1, 500 + angle * 1900 / 180);
  if(j.pin2 != -1) { 
    int mirroredAngle = 180 - angle + j.trim;
    mirroredAngle = constrain(mirroredAngle, 0, 180);
    writeServoUs(j.pin2, 500 + mirroredAngle * 1900 / 180); 
  }
}

void joint(Joint &j, int pin1, int pin2, int cur, int target) {
  if(pin2 != -1) {
    ledcAttach(pin2, PWM_FREQ, PWM_BITS);
    j.pin2 = pin2;
  }

  j.pin1 = pin1;
  ledcAttach(pin1, PWM_FREQ, PWM_BITS);
  j.curDegree = cur;
  j.targetDegree = target;

  j.lastStep = 0;
  writeAngle(j, cur);
}

void updateJoint(Joint &j) {
  if (millis() - j.lastStep >= j.stepDelay && j.curDegree != j.targetDegree) {
    if (j.curDegree > j.targetDegree) {
      j.curDegree -= j.stepSize;
    } else {
      j.curDegree += j.stepSize;
    }
    if(abs(j.targetDegree - j.curDegree) < j.stepSize) {
      j.curDegree += j.targetDegree - j.curDegree;
    }

    writeAngle(j, j.curDegree);
    j.lastStep = millis();
  }
}

const int NUM_JOINTS = 3;

Joint joints[NUM_JOINTS];

void setup() {
  joint(joints[0], 26, -1, 90, 90); // root
  joint(joints[1], 27, 32, 90, 90); // shoulder
  joint(joints[2], 33, -1, 90, 90); // elbow

  Serial.begin(115200);
}

bool isNumber(String s) {
    if (s.length() == 0) return false;      
    for (int i = 0; i < s.length(); i++) {
      if (!isDigit(s[i])) return false;    
    }
    return true;
}

void handleCommand(String l) {
  int space = l.indexOf(' ');
  l.toLowerCase();

  if(l[0] == 'j' && isNumber(l.substring(1, space)) && isNumber(l.substring(space + 1))) {
    int jNum = l.substring(1, space).toInt();
    int jAngle = l.substring(space + 1).toInt();
    
    if(jNum <=  NUM_JOINTS && jNum != 0) {
      if(jAngle <= 180) {
        joints[jNum - 1].targetDegree = jAngle;
      } else {Serial.println("Please input angle (0-180)");}
    } else {Serial.println("Please input valid joint #");}
  } else {Serial.println("Invalid format: (ex: J1 90)");}
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();            
    handleCommand(line);
  }

  for(int i = 0; i < NUM_JOINTS; i++) {
    updateJoint(joints[i]);
  }
}
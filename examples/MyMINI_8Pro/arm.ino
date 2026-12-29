const int servo_down = 40;
const int servo_L = 120;
const int servo_R = 120;

void arm_openDown()
  {
    servoL(servo_L);
    servoR(servo_R);
    delay(300);
    servoUpDown(servo_down);
    delay(100);
  }
void arm_openUp()
  {
    servoL(servo_L);
    servoR(servo_R);
    delay(300);
    servoUpDown(servo_down+90);
    delay(100);
  }
void arm_closeDown()
  {
    servoL(servo_L-130);
    servoR(servo_R-130);
    delay(100);
    servoUpDown(servo_down);
    delay(50);
  }

void arm_closeUp()
  {
    servoL(servo_L-130);
    servoR(servo_R-130);
    delay(300);
    servoUpDown(servo_down+90);
    delay(100);
  }

void arm_minOpenUp()
  {
    servoL(servo_L-60);
    servoR(servo_R-60);
    delay(300);
    servoUpDown(servo_down+90);
    delay(100);
  }

void arm_upClose()
  {
    servoUpDown(servo_down+90);
    delay(300);
    servoL(servo_L-130);
    servoR(servo_R-130);
    delay(100);
    
  }


void servoL(int angle) {
  servo(10, angle);  // GP10 แขนจับซ้าย
}

void servoR(int angle) {
  servo(0, 180 - angle);  // GP0 แขนจับขวาติดตั้งกลับทิศ
}

void servoUpDown(int angle) {
  servo(1, angle);  // GP1 ยกแขน
}

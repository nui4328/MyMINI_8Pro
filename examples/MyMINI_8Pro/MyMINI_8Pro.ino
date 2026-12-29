#include <MyMINI_8Pro.h>
#include <Wire.h>

void setup() {
  robot_setup();
  set_line_error_monitor(true);

  // วางหุ่นให้นิ่งระหว่างคาลิเบรต BNO055
  if (!gyro_calibrate(false)) Serial.println("Gyro calibration failed");
  //arm_openDown();
  arm_closeUp();
  wait_button();

  ///////////////////////////////////////////////////////////////////////
  fw_gyro(0.0f, 30, 1.2f, 40.0f, 1);  // เดินหน้าประมาณ 30 ซม. รักษาหัวที่ 0°

  // arm_openDown();
  // f_line(30, 30, 0.5f, fr, 1);
  // turn(tcr, 40, f6, 40);
   //turn(tr, 50, 25); 


  ///////////////////////////////////////////////////////////////////////
  

}

void loop() {
  // อ่าน AUX (ADS1115 AIN3) หลังจบภารกิจ
  Serial.println(readADC_F());
  delay(30);
}

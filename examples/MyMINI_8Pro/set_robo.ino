void robot_setup() {
  const uint16_t settleUs = 40;
  const uint8_t adcDiscardReads = 1;
  const uint8_t adcAverageReads = 2;
  const uint8_t smoothingDivisor = 4;

  const uint32_t motorPwmHz = 20000;  // 0 = ตามไดรเวอร์ (DRV8874 15000 Hz, TB6612FNG 20000 Hz) หรือระบุ Hz เช่น 18000
  Serial.begin(115200);
  // เลือก DRV8874 หรือ TB6612FNG ให้ตรงกับไดรเวอร์บนหุ่น
  select_motor_driver(MotorDriverType::DRV8874);
  //select_motor_driver(MotorDriverType::TB6612FNG);
  const uint8_t bno055Address = 0x29;
  if (!set_bno055_address(bno055Address)) {
    Serial.println(F("BNO055 address must be 0x28 or 0x29 before robot_begin()"));
    for (;;) delay(1000);
  }
  select_gyro(GyroModel::BNO055, 1, Wire);
  robot_begin();
  set_motor_pwm_frequency(motorPwmHz);
  if (!motor_driver_ready()) {
    Serial.println(F("Motor driver is not ready; see motor_driver_status()."));
    for (;;) delay(1000);
  }

  if (!configure_sensor_reading(settleUs, adcDiscardReads,
                                adcAverageReads, smoothingDivisor)) {
    Serial.println(F("Invalid sensor reading settings"));
    motor(0, 0);
    for (;;) delay(1000);
  }

  set_servo_pulse_range(10, 500, 2500);
  set_servo_pulse_range(0, 500, 2500);
  set_servo_pulse_range(1, 500, 2500);

  set_line_distance_scale(1.75f);
  set_line_start_alignment(true, 30, 500);
  set_line_ramp_start_speed(5);
  set_line_ramp_ms(200);
  set_line_decel_ramp_cm(100);
  set_line_pid_tuning(0.01255f);

  set_gyro_kd(0.00850f, 0.0125f);
  set_rotate_fallback(300, 550, 50);

  set_turn_overshoot(10);
  set_turn_touch_brake_ms(10);
  set_turn_timeout(3000);
  set_turn_approach_kp(0.150f);
  set_turn_line_search(80, 100);
  set_turn_approach(25, 25, 35);
  set_turn_center_brake(25, 20, 20, 40);
  set_turn_motor(TurnMode::fl, -23, 100);
  set_turn_motor(TurnMode::fr, 100, -23);
  set_turn_motor(TurnMode::cl, -100, 100);
  set_turn_motor(TurnMode::cr, 100, -100);
  set_turn_motor(TurnMode::l, -100, 100);
  set_turn_motor(TurnMode::r, 100, -100);
}

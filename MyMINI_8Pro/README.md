# MyMINI_8Pro

Pico 2 Arduino library and one three-tab sketch, adapted from MyMINI_16Pro for the MyRP chassis. Select Raspberry Pi Pico 2 in the Arduino-Pico core. Use the BNO055_Custom and my_BNO085 libraries from the same dependency bundle as MyMINI_16Pro. The shared gyro implementation includes both drivers; this board selects BNO055 on Wire (GP4/GP5).

| Device | GPIO |
| --- | --- |
| MCP3008 front / rear | CS17 / CS13, shared CLK14, MOSI15, MISO16 |
| Center left / right | ADC GP27 / GP26 |
| TB6612FNG left / right (PWM, IN1, IN2) | 19,20,21 / 6,8,7 |
| DRV8874 left / right (EN, PH, nSLEEP) | 19,20,21 / 6,7,8 |
| Gripper left, right, lift, wrist | 10,0,1,28 |
| Start, front calibration, buzzer | 2,3,9 |
| Rear calibration button | MCP3421 at 0x68 on GP4/GP5 |

In examples/MyMINI_8Pro/set_robo.ino choose MotorDriverType::DRV8874 or MotorDriverType::TB6612FNG before robot_begin(). The example selects DRV8874 and BNO055 address 0x29. Use 0x28 when the BNO055 address strap is low, including when sharing the bus with a color sensor at 0x29.

During wait_button(), press the rear sensor board button (MCP3421) once to calibrate B0 through B7. Release the button after the beeps begin. Tap GP3 and release for front calibration. Holding GP3 for at least one second and releasing also selects the rear row. Hold GP2 for three seconds for the center pair. Move the selected sensors over black and white during the five-second acquisition window. Calibration uses a separate 86-byte record at 0x0300 on I2C EEPROM 0x50. A short GP2 press starts the mission.

MCP3008 raw readings are 0..1023. The example discards one conversion, averages two and applies an exponential filter with divisor four. readADC_F(0..7) and readADC_B(0..7) use calibration to return black 0 through white 1000, or ADC_VALUE_INVALID. readADC_CL() and readADC_CR() normalize the two directly wired analog inputs. readADC_F() without a channel reads the optional ADS1115 AIN3; a missing device returns ADC_VALUE_INVALID.

Physical servo angles are direct. arm.ino mirrors the right gripper once. Lift down/up are 120/35 degrees. Studio uses the 16Pro chassis geometry as a visual reference until actual 8Pro dimensions are measured.

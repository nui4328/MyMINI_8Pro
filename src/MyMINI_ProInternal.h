#pragma once

#include "MyMINIGyro.h"
#include "MotionHeading.h"

#include "CalibrationManager.h"
#include "DiagnosticsConsole.h"
#include "DualMcp3008Sensors.h"
#include "I2CDevices.h"
#include "TB6612Driver.h"

extern DualMcp3008Sensors sensorArrays;
extern I2CDevices i2cDevices;
extern MyMINIGyro imu;
extern bool imuReady;
extern bool headingReferenceReady;
extern TB6612Driver motorDriver;
extern DiagnosticsConsole diagnostics;
extern CalibrationManager calibrationManager;

#include "DualMcp3008Sensors.h"

using namespace MyMINIConfig;

void DualMcp3008Sensors::begin() {
  for (uint8_t channel = 0; channel < SENSOR_COUNT; ++channel) {
    filteredInitialized_[channel] = false;
  }
  pinMode(FRONT_CS, OUTPUT);
  digitalWrite(FRONT_CS, HIGH);
  pinMode(REAR_CS, OUTPUT);
  digitalWrite(REAR_CS, HIGH);
  pinMode(MCP_CLOCK, OUTPUT);
  digitalWrite(MCP_CLOCK, LOW);
  pinMode(MCP_MOSI, OUTPUT);
  pinMode(MCP_MISO, INPUT);
  pinMode(CENTER_LEFT_PIN, INPUT);
  pinMode(CENTER_RIGHT_PIN, INPUT);
  analogReadResolution(ADC_BITS);
  channel_ = 0;
  selectedAtUs_ = micros();
  state_ = ScanState::WaitForSettling;
}

bool DualMcp3008Sensors::configureRead(uint16_t settleUs, uint8_t discardReads,
                                   uint8_t averageReads,
                                   uint8_t smoothingDivisor) {
  if (settleUs < 4u || settleUs > 100u || discardReads < 1u ||
      discardReads > 4u || averageReads < 1u || averageReads > 8u ||
      (smoothingDivisor != 1u && smoothingDivisor != 2u &&
       smoothingDivisor != 4u && smoothingDivisor != 8u)) {
    return false;
  }
  settleUs_ = settleUs;
  discardReads_ = discardReads;
  averageReads_ = averageReads;
  smoothingDivisor_ = smoothingDivisor;
  // Start a new smoother from the most recent raw sample, without altering
  // calibration samples or waiting for several frames to reach the signal.
  for (uint8_t channel = 0; channel < SENSOR_COUNT; ++channel) {
    filteredInitialized_[channel] = frameSequence_ != 0;
    frontSmoothQ8_[channel] = static_cast<int32_t>(frontRaw_[channel]) << 8;
    rearSmoothQ8_[channel] = static_cast<int32_t>(rearRaw_[channel]) << 8;
    frontFiltered_[channel] = frontRaw_[channel];
    rearFiltered_[channel] = rearRaw_[channel];
  }
  return true;
}

bool DualMcp3008Sensors::update(uint32_t nowUs) {
  if (state_ == ScanState::SelectChannel) {
    selectedAtUs_ = nowUs;
    state_ = ScanState::WaitForSettling;
    return false;
  }

  if (static_cast<uint32_t>(nowUs - selectedAtUs_) < settleUs_) {
    return false;
  }

  frontRaw_[channel_] = readAveraged_(FRONT_CS);
  rearRaw_[channel_] = readAveraged_(REAR_CS);
  updateFiltered_(channel_);

  ++channel_;
  if (channel_ >= SENSOR_COUNT) {
    channel_ = 0;
    ++frameSequence_;
    lastFrameMicros_ = micros();
    state_ = ScanState::SelectChannel;
    return true;
  }

  state_ = ScanState::SelectChannel;
  return false;
}

uint16_t DualMcp3008Sensors::readMcp_(uint8_t chipSelect) const {
  // Start + single-ended mode + 3 address bits, null bit, then 10 data bits.
  const uint16_t command = static_cast<uint16_t>(0x18u | channel_) << 11;
  uint16_t value = 0;
  digitalWrite(chipSelect, LOW);
  for (uint16_t mask = 0x8000u; mask != 0; mask >>= 1) {
    digitalWrite(MCP_MOSI, (command & mask) ? HIGH : LOW);
    digitalWrite(MCP_CLOCK, HIGH);
    value = static_cast<uint16_t>((value << 1) | digitalRead(MCP_MISO));
    digitalWrite(MCP_CLOCK, LOW);
  }
  digitalWrite(chipSelect, HIGH);
  return value & 0x03ffu;
}

uint16_t DualMcp3008Sensors::readAveraged_(uint8_t pin) const {
  for (uint8_t discard = 0; discard < discardReads_; ++discard) {
    (void)readMcp_(pin); // Discard after ADC input/channel switching.
  }
  uint32_t sum = 0;
  for (uint8_t sample = 0; sample < averageReads_; ++sample) {
    sum += static_cast<uint16_t>(readMcp_(pin));
  }
  return static_cast<uint16_t>(sum / averageReads_);
}

void DualMcp3008Sensors::updateFiltered_(uint8_t channel) {
  const int32_t frontTarget = static_cast<int32_t>(frontRaw_[channel]) << 8;
  const int32_t rearTarget = static_cast<int32_t>(rearRaw_[channel]) << 8;
  if (!filteredInitialized_[channel]) {
    frontSmoothQ8_[channel] = frontTarget;
    rearSmoothQ8_[channel] = rearTarget;
    filteredInitialized_[channel] = true;
  } else {
    frontSmoothQ8_[channel] +=
        (frontTarget - frontSmoothQ8_[channel]) / smoothingDivisor_;
    rearSmoothQ8_[channel] +=
        (rearTarget - rearSmoothQ8_[channel]) / smoothingDivisor_;
  }
  frontFiltered_[channel] =
      static_cast<uint16_t>((frontSmoothQ8_[channel] + 128) >> 8);
  rearFiltered_[channel] =
      static_cast<uint16_t>((rearSmoothQ8_[channel] + 128) >> 8);
}

void DualMcp3008Sensors::printFrame(Print& output) const {
  output.print(F("frame="));
  output.println(frameSequence_);

  output.print(F("front:"));
  for (uint8_t i = 0; i < SENSOR_COUNT; ++i) {
    output.print(' ');
    output.print(frontRaw_[i]);
  }
  output.println();

  output.print(F("rear :"));
  for (uint8_t i = 0; i < SENSOR_COUNT; ++i) {
    output.print(' ');
    output.print(rearRaw_[i]);
  }
  output.println();
}

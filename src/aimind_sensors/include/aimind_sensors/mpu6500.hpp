#pragma once

#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <stdexcept>

namespace aimind_sensors
{

struct Vector3
{
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
};

struct IMUData
{
  Vector3 accel;  // m/s^2
  Vector3 gyro;   // rad/s
};

class MPU6500
{
public:
  explicit MPU6500(const std::string & device, uint8_t address = 0x68);
  ~MPU6500();

  MPU6500(const MPU6500 &) = delete;
  MPU6500 & operator=(const MPU6500 &) = delete;

  bool wakeSensor();
  bool readData(IMUData &data);
  void closeSensor();

private:
  bool writeRegister(uint8_t reg, uint8_t value);
  bool readRegisters(uint8_t target, uint8_t * data, size_t length);
  static int16_t toInt16(uint8_t high, uint8_t low);

  static constexpr uint8_t REG_PWR_MGMT_1 = 0x6B;
  static constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;

  static constexpr double ACCEL_LSB_PER_G = 16384.0;  // ±2g
  static constexpr double GYRO_LSB_PER_DPS = 131.0;   // ±250°/s
  static constexpr double GRAVITY = 9.80665;          // m/s^2
  static constexpr double DEG_TO_RAD = 3.14159265358979323846 / 180.0;

  std::string device_;
  uint8_t address_;
  int fd_ = -1;
  uint8_t raw_data_[14];
};

}

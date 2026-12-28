#include "aimind_sensors/mpu6500.hpp"

namespace aimind_sensors
{
  MPU6500::MPU6500(const std::string & device, uint8_t address) : device_(device), address_(address)
  {
    fd_ = open(device_.c_str(), O_RDWR); // get fd of sensor

    if (fd_ < 0) // fd error
      throw std::runtime_error("failed to open " + device_);

    if (ioctl(fd_, I2C_SLAVE, address_) < 0) // try connect sensor and connect error check
    {
      closeSensor();  
      throw std::runtime_error("failed to ioctl " + device_);
    }
  }

  MPU6500::~MPU6500()
  {
    if (fd_ >= 0)
      closeSensor();
  }

  bool MPU6500::wakeSensor()
  {
    return writeRegister(REG_PWR_MGMT_1, 0b00000000);
  }

  bool MPU6500::readData(IMUData &data)
  {
    if (!readRegisters(REG_ACCEL_XOUT_H, raw_data_, 14))
      return false;

    data.accel.x = toInt16(raw_data_[0], raw_data_[1]) / ACCEL_LSB_PER_G * GRAVITY;
    data.accel.y = toInt16(raw_data_[2], raw_data_[3]) / ACCEL_LSB_PER_G * GRAVITY;
    data.accel.z = toInt16(raw_data_[4], raw_data_[5]) / ACCEL_LSB_PER_G * GRAVITY;

    data.gyro.x = toInt16(raw_data_[8], raw_data_[9]) / GYRO_LSB_PER_DPS * DEG_TO_RAD;
    data.gyro.y = toInt16(raw_data_[10], raw_data_[11]) / GYRO_LSB_PER_DPS * DEG_TO_RAD;
    data.gyro.z = toInt16(raw_data_[12], raw_data_[13]) / GYRO_LSB_PER_DPS * DEG_TO_RAD;

    return true;
  }

  void MPU6500::closeSensor()
  {
    close(fd_);
    fd_ = -1;
  }

  bool MPU6500::writeRegister(uint8_t reg, uint8_t value)
  {
    uint8_t buf[2] = {reg, value};
    return write(fd_, &buf, 2) == 2;
  }

  bool MPU6500::readRegisters(uint8_t target, uint8_t *data, size_t length)
  {
    if (write(fd_, &target, 1) != 1)
      return false;

    if (read(fd_, data, length) != static_cast<ssize_t>(length))
      return false;

    return true;
  }

  int16_t MPU6500::toInt16(uint8_t high, uint8_t low)
  {
      return static_cast<int16_t>(high) << 8 | static_cast<int16_t>(low);
  }
}

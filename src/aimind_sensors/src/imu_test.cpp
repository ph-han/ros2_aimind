#include <cstdio>
#include <exception>

#include "aimind_sensors/mpu6500.hpp"

int main(int argc, char ** argv)
{
  const char * device = argc > 1 ? argv[1] : "/dev/i2c-1";

  try {
    aimind_sensors::MPU6500 imu(device);
    if (!imu.wakeSensor()) { printf("wake failed\n"); return 1; }
    usleep(100000);

    aimind_sensors::IMUData data;
    while (true) {
      if (!imu.readData(data)) { printf("read failed\n"); return 1; }
      printf("accel [m/s^2] %7.3f %7.3f %7.3f | gyro [rad/s] %7.4f %7.4f %7.4f\n",
        data.accel.x, data.accel.y, data.accel.z,
        data.gyro.x, data.gyro.y, data.gyro.z);
      usleep(100000);
    }
  } catch (const std::exception & e) {
    printf("%s\n", e.what());
    return 1;
  }
}

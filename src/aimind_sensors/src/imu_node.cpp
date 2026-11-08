#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"

#include "aimind_sensors/mpu6500.hpp"

class ImuNode : public rclcpp::Node
{
    private:
        void publishImu()
        {
            aimind_sensors::IMUData data;
            if (!imu_->readData(data)) {
                RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000, "failed to read sensor");
                return;
            }

            sensor_msgs::msg::Imu msg;
            msg.header.stamp = now();
            msg.header.frame_id = frame_id_;
            msg.orientation_covariance[0] = -1.0;  // orientation 없음
            msg.linear_acceleration.x = data.accel.x;
            msg.linear_acceleration.y = data.accel.y;
            msg.linear_acceleration.z = data.accel.z;
            msg.angular_velocity.x = data.gyro.x;
            msg.angular_velocity.y = data.gyro.y;
            msg.angular_velocity.z = data.gyro.z;
            publisher_->publish(msg);
        }

        std::unique_ptr<aimind_sensors::MPU6500> imu_;
        rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer_;
        std::string frame_id_;

    public:
        ImuNode() : Node("imu_node")
        {
            const auto device = declare_parameter<std::string>("device", "/dev/i2c-1");
            frame_id_ = declare_parameter<std::string>("frame_id", "imu_link");
            const auto rate_hz = declare_parameter<int>("rate_hz", 100);
            if (rate_hz <= 0) {
                throw std::runtime_error("rate_hz must be positive");
            }

            imu_ = std::make_unique<aimind_sensors::MPU6500>(device);
            if (!imu_->wakeSensor()) {
                throw std::runtime_error("failed to wake sensor on " + device);
            }

            publisher_ = create_publisher<sensor_msgs::msg::Imu>("imu/data_raw", 10);
            timer_ = create_wall_timer(std::chrono::milliseconds(1000 / rate_hz), 
                                        [this]() {publishImu();});
        }
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  int code = 0;
  try {
    rclcpp::spin(std::make_shared<ImuNode>());
  } catch (const std::exception & e) {
    RCLCPP_FATAL(rclcpp::get_logger("imu_node"), "%s", e.what());
    code = 1;
  }
  rclcpp::shutdown();
  return code;
}

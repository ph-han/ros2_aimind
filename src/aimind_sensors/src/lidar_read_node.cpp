#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

class LidarReadNode: public rclcpp::Node{
    private:
        rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr subscription_;
    public:
        LidarReadNode() : Node("lidar_read_node") { 
            auto topic_callback = [this](sensor_msgs::msg::LaserScan::UniquePtr msg) -> void {
                float angle_increment = msg->angle_increment;
                int range_idx = static_cast<int>((msg->angle_max - msg->angle_min) / 4 / angle_increment);
                float front_distance = msg->ranges[range_idx];
                RCLCPP_INFO(this->get_logger(), "Distance: %.2fm", front_distance);
            };
            subscription_ = this->create_subscription<sensor_msgs::msg::LaserScan>("scan", 10, topic_callback);
        }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<LidarReadNode>());
    rclcpp::shutdown();
    return 0;
}
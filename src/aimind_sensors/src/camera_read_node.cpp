#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

class CameraReadNode: public rclcpp::Node{
    private:
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;
    public:
        CameraReadNode() : Node("camera_read_node") { 
            auto topic_callback = [this](sensor_msgs::msg::Image::UniquePtr msg) -> void {
                RCLCPP_INFO(this->get_logger(), 
                "[%ds] Image size => (width: %u, height: %u) | encoding : %s", 
                    msg->header.stamp.sec, msg->width, msg->height, msg->encoding.c_str());
            };
            subscription_ = this->create_subscription<sensor_msgs::msg::Image>("image_raw", 10, topic_callback);
        }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CameraReadNode>());
    rclcpp::shutdown();
    return 0;
}
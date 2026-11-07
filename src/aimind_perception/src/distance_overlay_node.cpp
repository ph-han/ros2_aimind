#include <cmath>
#include <limits>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "cv_bridge/cv_bridge.hpp"
#include "opencv2/imgproc.hpp"

class DistanceOverlayNode: public rclcpp::Node 
{
    private:
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr camera_subscription_;
        rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr lidar_subscription_;
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;

        float front_distance_;
    public:
        DistanceOverlayNode(): Node("distance_overlay_node")
        {
            auto camera_callback = [this](sensor_msgs::msg::Image::UniquePtr msg) -> void {
                RCLCPP_INFO(this->get_logger(), "Image Read!");
                auto cv_ptr = cv_bridge::toCvCopy(*msg, "bgr8");
                cv::Point position = cv::Point(320, 100);
                cv::Scalar color = cv::Scalar(0.0, 0.0, 255.0, 0.0);
                cv::String distance_str;
                if (std::isnan(front_distance_))
                    distance_str = "NO SCAN";
                else if (std::isinf(front_distance_))
                    distance_str = "NO OBSTACLES";
                else
                    distance_str = cv::format("%.2f m", front_distance_);
                RCLCPP_INFO(this->get_logger(), "lidar info: %s", distance_str.c_str());
                cv::putText(cv_ptr->image, distance_str, position, cv::FONT_HERSHEY_SIMPLEX, 1, color);
                this->publisher_->publish(*cv_ptr->toImageMsg());
            };

            auto lidar_callback = [this](sensor_msgs::msg::LaserScan::UniquePtr msg) -> void {
                RCLCPP_INFO(this->get_logger(), "Lidar Run!");
                size_t distance_idx = static_cast<size_t>((M_PI - msg->angle_min) / msg->angle_increment);
                size_t range_size = msg->ranges.size();
                if (distance_idx >= range_size) {
                    RCLCPP_WARN(this->get_logger(), "distance index out of range. (idx: %u / size: %u)", 
                        distance_idx, range_size);
                    return ;
                }

                front_distance_ = msg->ranges[distance_idx];
            };

            publisher_ = this->create_publisher<sensor_msgs::msg::Image>("image_overlay", 10);
            camera_subscription_ = this->create_subscription<sensor_msgs::msg::Image>("image_raw", 10, camera_callback);
            lidar_subscription_ = this->create_subscription<sensor_msgs::msg::LaserScan>("scan", 10, lidar_callback);
        }

};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DistanceOverlayNode>());
    rclcpp::shutdown();
    return 0;
}
#include "rclcpp/rclcpp.hpp"
#include <rclcpp/clock.hpp>
// #include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_ros/static_transform_broadcaster.h>
#include <csignal>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2_ros/transform_listener.h>  
#include <tf2_ros/buffer.h>  
class Listen : public rclcpp::Node
{
public:
    Listen()
        : Node("Listen")
    {
        //RCLCPP_INFO(this->get_logger(), "Hello World");
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(1000), std::bind(&Listen::task1, this));
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());  
        transform_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);  
    }
private:
    void task1()
    {
        RCLCPP_INFO(this->get_logger(), "Hello World");
        geometry_msgs::msg::TransformStamped transformStamped = tf_buffer_->lookupTransform(  
        "base_link", "camera_link", tf2::TimePointZero); 
        RCLCPP_INFO(this->get_logger(), "Translation: x=%f, y=%f, z=%f",
                    transformStamped.transform.translation.x,
                    transformStamped.transform.translation.y,
                    transformStamped.transform.translation.z);
        RCLCPP_INFO(this->get_logger(), "Rotation: x=%f, y=%f, z=%f, w=%f",
                    transformStamped.transform.rotation.x, 
                    transformStamped.transform.rotation.y,
                    transformStamped.transform.rotation.z,
                    transformStamped.transform.rotation.w);

    }
    rclcpp::TimerBase::SharedPtr timer_;
    std::shared_ptr<tf2_ros::TransformListener> transform_listener_;  
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_; 

};


int main(int argc, char *argv[])
{
    //std::signal(SIGINT, signal_handler);
    rclcpp::init(argc, argv);
    // You MUST use the MultiThreadedExecutor to use, well, multiple threads
    rclcpp::executors::MultiThreadedExecutor executor;
    auto node = std::make_shared<Listen>();
    executor.add_node(node);
    executor.spin();
    rclcpp::shutdown();
    return 0;
}

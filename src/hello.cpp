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
class Init : public rclcpp::Node
{
public:
    Init()
        : Node("Init")
    {
        //RCLCPP_INFO(this->get_logger(), "Hello World");
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(1000), std::bind(&Init::task1, this));
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(*this);
        static_broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(*this);
    }
private:
    void task1()
    {
        RCLCPP_INFO(this->get_logger(), "Hello World");
        geometry_msgs::msg::TransformStamped trans;//动态tf
        trans.header.frame_id = "base_link";
        trans.child_frame_id = "camera_link";
        trans.header.stamp = this->get_clock()->now();
        trans.transform.translation.x = 0;
        trans.transform.translation.y = 0;
        trans.transform.translation.z = 1;
        trans.transform.rotation.w = 1;
        trans.transform.rotation.x = 0;
        trans.transform.rotation.y = 0;
        trans.transform.rotation.z = 0;
        tf_broadcaster_->sendTransform(trans);

        geometry_msgs::msg::TransformStamped static_trans;//静态tf
        static_trans.header.frame_id = "world_link";
        static_trans.child_frame_id = "base_link";
        static_trans.header.stamp = this->get_clock()->now();
        static_trans.transform.translation.x = 1;
        static_trans.transform.translation.y = 0;
        static_trans.transform.translation.z = 0;
        static_trans.transform.rotation.w = 1;
        static_trans.transform.rotation.x = 0;
        static_trans.transform.rotation.y = 0;
        static_trans.transform.rotation.z = 0;
        static_broadcaster_->sendTransform(static_trans);

    }
    rclcpp::TimerBase::SharedPtr timer_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> static_broadcaster_;

};


int main(int argc, char *argv[])
{
    //std::signal(SIGINT, signal_handler);
    rclcpp::init(argc, argv);
    // You MUST use the MultiThreadedExecutor to use, well, multiple threads
    rclcpp::executors::MultiThreadedExecutor executor;
    auto node = std::make_shared<Init>();
    executor.add_node(node);
    executor.spin();
    rclcpp::shutdown();
    return 0;
}

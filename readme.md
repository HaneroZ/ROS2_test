题目：
test 02

    新建功能包，编写第一个ROS节点实现TF发布功能：发布/world_link到/base_link的静态TF（可自定义）以及/base_link到/camera_link的动态TF（可自定义）
    编写第二个ROS节点实现TF监听功能：监听/camera_link到/base_link的动态TF并在终端打印输出
    启动rviz查看TF的实时变化

第一个ROS节点
```cpp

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

```
第二个ROS节点
```cpp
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
```
rviz效果
![img](./doc/rviz2.png)
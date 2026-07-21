#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>

int main (int argc , char *argv[]){ 
rclcpp::init(argc,argv);
auto node = std::make_shared<rclcpp::Node>("joint_listener") ;
RCLCPP_INFO(
    node->get_logger(),
    "joint listener started"
);


auto publisher = node -> create_publisher<sensor_msgs::msg::JointState>(
    "/joint_states",10
);

sensor_msgs::msg::JointState msg;
msg.name.push_back("motor_housing_shaft_joint");
msg.position.push_back(0.0);


auto timer = node -> create_wall_timer(
    std::chrono::milliseconds(100),
    [&publisher, &msg , &node](){
    msg.header.stamp = node-> now();
        msg.position[0] += 0.1;
    publisher-> publish(msg);
    }
);
rclcpp::spin(node);

rclcpp::shutdown();
return 0;
}
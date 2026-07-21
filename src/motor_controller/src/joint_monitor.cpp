#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
using namespace std;
int main ( int argc , char *argv[] ){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("joint_monitor");

    auto subscription = node -> create_subscription<sensor_msgs::msg::JointState>(
   "/joint_states",
    10,
    [&node](sensor_msgs::msg::JointState::SharedPtr msg){
        
       
      RCLCPP_INFO(
        node->get_logger(),
        "Joint: %s Position: %f",
        msg ->name[0].c_str(),
        msg -> position[0] 
);
    }
    );



    rclcpp::spin(node);
    rclcpp::shutdown();  
    return 0;
}
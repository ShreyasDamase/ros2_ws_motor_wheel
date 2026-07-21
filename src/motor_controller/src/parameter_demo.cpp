#include <rclcpp/rclcpp.hpp>

int main(int argc, char *argv[])
{
    // Start ROS2
    rclcpp::init(argc, argv);

    // Create node
    auto node = std::make_shared<rclcpp::Node>("parameter_demo");

    // Create a parameter named wheel_radius.
    // Default value = 0.05 meter.
    node->declare_parameter("wheel_radius", 0.05);

    // Read parameter.
    double wheel_radius =
        node->get_parameter("wheel_radius").as_double();

    // Print parameter.
    RCLCPP_INFO(
        node->get_logger(),
        "Wheel Radius = %.2f",
        wheel_radius);

    rclcpp::shutdown();
    return 0;
}
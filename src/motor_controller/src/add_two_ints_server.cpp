#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/srv/add_two_ints.hpp>
int main(int argc, char *argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<rclcpp::Node>("add_two_ints_server");
  auto service =
      node->create_service<example_interfaces::srv::AddTwoInts>(
          "add_two_ints",
          [node](
              example_interfaces::srv::AddTwoInts::Request::SharedPtr req,
              example_interfaces::srv::AddTwoInts::Response::SharedPtr res)
          {
            res->sum = req->a + req->b;
            RCLCPP_INFO(
                node->get_logger(),
                "Recieved: %ld + %ld = %ld",
                req->a,
                req->b,
                res->sum);
          });

  RCLCPP_INFO(
      node->get_logger(),
      "AddTwoInts service ready");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
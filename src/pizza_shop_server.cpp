#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"  // We'll reuse this service type
#include <memory>

void handle_order(
  const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
  std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response)
{
  // In this analogy:
  // 'a' = number of pizzas
  // 'b' = price per pizza
  response->sum = request->a * request->b;  // total cost

  RCLCPP_INFO(
    rclcpp::get_logger("rclcpp"),
    "🍕 New Order: %ld pizzas at %ld each", request->a, request->b);

  RCLCPP_INFO(
    rclcpp::get_logger("rclcpp"),
    "💰 Total price to customer: %ld", response->sum);
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);

  auto node = rclcpp::Node::make_shared("pizza_shop_server");
  auto service = node->create_service<example_interfaces::srv::AddTwoInts>(
    "order_pizza", &handle_order);

  RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "🏪 Pizza Shop is open! Waiting for customers...");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"
#include <chrono>
#include <cstdlib>
#include <memory>

using namespace std::chrono_literals;

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);

  if (argc != 3) {
    RCLCPP_INFO(
      rclcpp::get_logger("rclcpp"),
      "Usage: pizza_customer_client <number_of_pizzas> <price_each>");
    return 1;
  }

  auto node = rclcpp::Node::make_shared("pizza_customer_client");
  auto client =
    node->create_client<example_interfaces::srv::AddTwoInts>("order_pizza");

  auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
  request->a = atoll(argv[1]);  // number of pizzas
  request->b = atoll(argv[2]);  // price per pizza

  RCLCPP_INFO(
    rclcpp::get_logger("rclcpp"),
    "👤 Customer: I'd like %ld pizzas at %ld each!", request->a, request->b);

  while (!client->wait_for_service(1s)) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "⛔ Interrupted while waiting for the pizza shop.");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "📞 Waiting for the pizza shop to open...");
  }

  auto result = client->async_send_request(request);

  if (rclcpp::spin_until_future_complete(node, result) ==
      rclcpp::FutureReturnCode::SUCCESS)
  {
    RCLCPP_INFO(
      rclcpp::get_logger("rclcpp"),
      "💵 Customer: The pizza shop says the total cost is %ld", result.get()->sum);
  } else {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "❌ Failed to get a response from the pizza shop");
  }

  rclcpp::shutdown();
  return 0;
}

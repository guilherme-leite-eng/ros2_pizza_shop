cmake_minimum_required(VERSION 3.8)
project(cpp_pizza_shop)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)

add_executable(pizza_shop_server src/pizza_shop_server.cpp)
ament_target_dependencies(pizza_shop_server rclcpp example_interfaces)

add_executable(pizza_customer_client src/pizza_customer_client.cpp)
ament_target_dependencies(pizza_customer_client rclcpp example_interfaces)

install(TARGETS
  pizza_shop_server
  pizza_customer_client
  DESTINATION lib/${PROJECT_NAME})

ament_package()

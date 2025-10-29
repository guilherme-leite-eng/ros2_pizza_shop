# 🍕 ROS 2 Pizza Shop (C++) – Service and Client Example

A fun example of ROS 2 Jazzy C++ services using a **Pizza Shop** analogy.

## 📖 Description
This package demonstrates a request-response pattern between two nodes:
- **`pizza_shop_server`** – acts as a pizza shop that waits for orders.
- **`pizza_customer_client`** – acts as a customer placing an order.

Instead of adding numbers, the server calculates the total cost of pizzas.

## 🧩 ROS 2 Concepts Used
- **Services (rclcpp)**: two-way communication between nodes
- **example_interfaces/srv/AddTwoInts**: reused service definition
- **colcon build** and **ament_cmake**

## 🧱 Package Structure
cpp_pizza_shop/
├── CMakeLists.txt
├── package.xml
└── src/
├── pizza_shop_server.cpp
└── pizza_customer_client.cpp


## 🚀 How to Run
```bash
# Terminal 1
ros2 run cpp_pizza_shop pizza_shop_server

# Terminal 2
ros2 run cpp_pizza_shop pizza_customer_client 3 10

# Output
👤 Customer: I'd like 3 pizzas at 10 each!
💵 Customer: The pizza shop says the total cost is 30

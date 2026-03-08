cmake_minimum_required(VERSION 3.16)
project(serial_diff_drive_hw_cpp)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(controller_interface REQUIRED)
find_package(pluginlib REQUIRED)

# Include headers
include_directories(
  include
)

# Build library
add_library(${PROJECT_NAME} SHARED
  src/serial_diff_drive_hw_cpp.cpp
)

ament_target_dependencies(${PROJECT_NAME}
  rclcpp
  hardware_interface
  controller_interface
  pluginlib
)

# Export plugin
pluginlib_export_plugin_description_file(
  hardware_interface
  "serial_diff_drive_hw_cpp_plugin.xml"
)

# Install library
install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION lib
)

# Install headers
install(DIRECTORY include/
  DESTINATION include/
)

# Export package
ament_package()

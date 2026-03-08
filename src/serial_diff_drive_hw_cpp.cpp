#include "serial_diff_drive_hw_cpp/serial_diff_drive_hw_cpp.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace serial_diff_drive_hw_cpp
{

hardware_interface::CallbackReturn SerialDiffDriveHW::on_init(
  const hardware_interface::HardwareInfo & info)
{
  RCLCPP_INFO(logger_, "Initializing SerialDiffDriveHW...");

  if (hardware_interface::SystemInterface::on_init(info) !=
      hardware_interface::CallbackReturn::SUCCESS)
  {
    RCLCPP_ERROR(logger_, "Failed to initialize base SystemInterface");
    return hardware_interface::CallbackReturn::ERROR;
  }

  if (info.joints.size() != 2) {
    RCLCPP_ERROR(logger_, "Expected 2 joints, got %zu", info.joints.size());
    return hardware_interface::CallbackReturn::ERROR;
  }

  return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> SerialDiffDriveHW::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> state_interfaces;
  state_interfaces.emplace_back(
    info_.joints[0].name, hardware_interface::HW_IF_POSITION, &left_wheel_pos_);
  state_interfaces.emplace_back(
    info_.joints[0].name, hardware_interface::HW_IF_VELOCITY, &left_wheel_vel_state_);
  state_interfaces.emplace_back(
    info_.joints[1].name, hardware_interface::HW_IF_POSITION, &right_wheel_pos_);
  state_interfaces.emplace_back(
    info_.joints[1].name, hardware_interface::HW_IF_VELOCITY, &right_wheel_vel_state_);
  return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> SerialDiffDriveHW::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> command_interfaces;
  command_interfaces.emplace_back(
    info_.joints[0].name, hardware_interface::HW_IF_VELOCITY, &left_wheel_vel_cmd_);
  command_interfaces.emplace_back(
    info_.joints[1].name, hardware_interface::HW_IF_VELOCITY, &right_wheel_vel_cmd_);
  return command_interfaces;
}

hardware_interface::CallbackReturn SerialDiffDriveHW::on_activate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(logger_, "Activating SerialDiffDriveHW...");
  left_wheel_vel_cmd_ = 0.0;
  right_wheel_vel_cmd_ = 0.0;
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn SerialDiffDriveHW::on_deactivate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(logger_, "Deactivating SerialDiffDriveHW...");
  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::return_type SerialDiffDriveHW::read(const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // TODO: Read encoders from Arduino / motor driver into left_wheel_pos_ / right_wheel_pos_
  left_wheel_vel_state_ = left_wheel_vel_cmd_;
  right_wheel_vel_state_ = right_wheel_vel_cmd_;
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type SerialDiffDriveHW::write(const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // TODO: Send left_wheel_vel_cmd_ and right_wheel_vel_cmd_ to motor driver.
  return hardware_interface::return_type::OK;
}

}  // namespace serial_diff_drive_hw_cpp

PLUGINLIB_EXPORT_CLASS(
  serial_diff_drive_hw_cpp::SerialDiffDriveHW,
  hardware_interface::SystemInterface)

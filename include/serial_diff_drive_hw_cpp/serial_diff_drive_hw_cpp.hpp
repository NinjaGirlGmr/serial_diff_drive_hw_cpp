#pragma once

#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/state.hpp"

namespace serial_diff_drive_hw_cpp
{

class SerialDiffDriveHW : public hardware_interface::SystemInterface
{
public:
  hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info) override;

  std::vector<hardware_interface::StateInterface> export_state_interfaces() override;
  std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

  hardware_interface::CallbackReturn on_activate(
    const rclcpp_lifecycle::State & previous_state) override;
  hardware_interface::CallbackReturn on_deactivate(
    const rclcpp_lifecycle::State & previous_state) override;

  hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period) override;
  hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
  double left_wheel_pos_{0.0};
  double right_wheel_pos_{0.0};
  double left_wheel_vel_state_{0.0};
  double right_wheel_vel_state_{0.0};
  double left_wheel_vel_cmd_{0.0};
  double right_wheel_vel_cmd_{0.0};

  rclcpp::Logger logger_ = rclcpp::get_logger("SerialDiffDriveHW");
};

}  // namespace serial_diff_drive_hw_cpp

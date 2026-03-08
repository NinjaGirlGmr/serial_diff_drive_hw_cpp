# serial_diff_drive_hw_cpp

ROS 2 hardware interface package for the serial-diff-drive C++ controller hardware layer.

## Overview

`serial_diff_drive_hw_cpp` provides a `hardware_interface`-based plugin for serial communication to a differential drive base controller.

It is consumed by the Bluebot stack via:

- `serial_diff_drive_hw` launch configuration
- `controller_manager` / ros2_control loading this hardware interface through pluginlib

## Contents

- `CMakeLists.txt` — build configuration for CMake/ament
- `package.xml` — ROS package metadata and dependencies
- `serial_diff_drive_hw_cpp_plugin.xml` — hardware interface plugin registration
- `include/serial_diff_drive_hw_cpp/serial_diff_drive_hw_cpp.hpp` — public class declarations
- `src/serial_diff_drive_hw_cpp.cpp` — plugin implementation

## Build

From the workspace root:

```bash
cd /ssd/ros2_ws
colcon build --packages-select serial_diff_drive_hw_cpp
```

## Plugin usage

This package exposes a plugin defined in:

```text
serial_diff_drive_hw_cpp_plugin.xml
```

`pluginlib` discovers it at runtime from the installed package resources.

## Runtime assumptions

- Serial transport and controller parameters are provided by launch YAML and URDF/controller config outside this package.
- The package expects configuration to reference `serial_diff_drive_hw_cpp` as the ROS2 control hardware plugin.

## Repository location

This package is maintained as a dedicated repository:

`git@github.com:NinjaGirlGmr/serial_diff_drive_hw_cpp.git`


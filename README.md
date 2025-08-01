# LFCD LIDAR Library

A C++ library for reading data from HLS LFCD LDS LIDAR sensors (e.g. LDS-01) with a complete example application.
This is based on the [ROBOTIS ROS2 driver](https://github.com/ROBOTIS-GIT/hls_lfcd_lds_driver/blob/5bf13c1fb4f18514e14dcb9337d08411e70c9f7d/src/hlds_laser_publisher.cpp).

## Features

- **Static Library**: Clean, reusable C++ library for LIDAR integration
- **Example Application**: Full-featured demonstration with visualization
- **CMake Integration**: Easy integration into other CMake projects
- **Cross-Platform**: Works on Linux, macOS, and Windows

## Dependencies

- C++17 compatible compiler (GCC 7+, Clang 5+)
- CMake 3.12+
- Boost.System library
- pthread

### Ubuntu/Debian
```bash
sudo apt update
sudo apt install build-essential cmake libboost-system-dev
```

## Running without sudo
In order to read from the serial port as non-root user, add user to the dialout group.
```bash
usermod -a -G dialout $USER
```

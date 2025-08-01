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

## Advanced Usage Example
For more sophisticated applications, you can access the full 360° data:
```cpp
#include "lfcd_lidar/lfcd_laser.hpp"
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
lfcd_lidar::LFCDLaser laser("/dev/ttyUSB0", 230400);

    if (laser.poll()) {
        // Get all range data
        const auto& ranges = laser.getRanges();
        const auto& intensities = laser.getIntensities();
        
        // Find closest obstacle
        auto min_it = std::min_element(ranges.begin(), ranges.end());
        int closest_angle = std::distance(ranges.begin(), min_it);
        float closest_distance = *min_it;
        
        std::cout << "Closest obstacle: " << closest_distance 
                  << "m at " << closest_angle << "°" << std::endl;
        
        // Find free space (longest range)
        auto max_it = std::max_element(ranges.begin(), ranges.end());
        int freest_angle = std::distance(ranges.begin(), max_it);
        float freest_distance = *max_it;
        
        std::cout << "Most free space: " << freest_distance 
                  << "m at " << freest_angle << "°" << std::endl;
        
        // Analyze front sector (±30° from forward)
        float min_front_range = laser.getRangeMax();
        for (int angle = 330; angle <= 360; angle++) {  // -30° to 0°
            min_front_range = std::min(min_front_range, ranges[angle % 360]);
        }
        for (int angle = 0; angle <= 30; angle++) {     // 0° to +30°
            min_front_range = std::min(min_front_range, ranges[angle]);
        }
        
        std::cout << "Minimum range in front sector (±30°): " 
                  << min_front_range << "m" << std::endl;
    }
    
    return 0;
}
```
### As a Standalone Application
```bash
# Build and run example
./examples/lidar_reader
```

Custom port and baud rate
```
./examples/lidar_reader /dev/ttyUSB1 115200
```

## As a Library in Another CMake Project
Method 1: `find_package()` (after installation)
```cmake
find_package(lfcd_lidar REQUIRED)

add_executable(my_robot src/main.cpp)
target_link_libraries(my_robot PRIVATE lfcd_lidar::lfcd_lidar)
````
Method 2: `add_subdirectory()`
```cmake
add_subdirectory(third_party/lfcd_lidar)

add_executable(my_robot src/main.cpp)
target_link_libraries(my_robot PRIVATE lfcd_lidar::lfcd_lidar)
```

Method 3: `FetchContent` (CMake 3.14+)
```cmake
include(FetchContent)
FetchContent_Declare(
lfcd_lidar
GIT_REPOSITORY https://github.com/your-repo/lfcd_lidar.git
GIT_TAG main
)
FetchContent_MakeAvailable(lfcd_lidar)

target_link_libraries(my_robot PRIVATE lfcd_lidar::lfcd_lidar)
```
### Library API Example
```cpp
#include "lfcd_lidar/lfcd_laser.hpp"

int main() {
lfcd_lidar::LFCDLaser laser("/dev/ttyUSB0", 230400);

    while (true) {
        if (laser.poll()) {
            float front_distance = laser.getRangeAtAngle(0);
            uint32_t motor_rpm = laser.getRPMs();
            std::cout << "Front: " << front_distance << "m, RPM: " << motor_rpm << std::endl;
        }
    }

    return 0;
}
```

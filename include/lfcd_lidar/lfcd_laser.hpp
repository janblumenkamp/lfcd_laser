/* SPDX-License-Identifier: BSD-3-Clause
 * Original: Copyright (c) 2016-2017, Hitachi-LG Data Storage, ROBOTIS
 * Modified: Copyright (c) 2025, Jan Blumenkamp
 */

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <chrono>
#include <thread>
#include <array>
#include <boost/asio.hpp>

namespace lfcd_lidar {

    class LFCDLaser {
    private:
        // IO service must be declared before serial port
        boost::asio::io_service io_service_;
        boost::asio::serial_port serial_;
        std::string port_;
        uint32_t baud_rate_;
        bool shutting_down_;

        // Laser scan data
        std::vector<float> ranges_;
        std::vector<float> intensities_;
        double angle_increment_;
        double angle_min_;
        double angle_max_;
        double range_min_;
        double range_max_;
        uint32_t rpms_;

    public:
        /**
         * @brief Constructor for LFCD LIDAR driver
         * @param port Serial port path (default: "/dev/ttyUSB0")
         * @param baud_rate Serial baud rate (default: 230400)
         */
        LFCDLaser(const std::string& port = "/dev/ttyUSB0", uint32_t baud_rate = 230400);

        /**
         * @brief Destructor - ensures proper cleanup
         */
        ~LFCDLaser();

        /**
         * @brief Poll for new LIDAR data (reads complete 360° frame)
         * @return true if new complete scan data was received, false otherwise
         */
        bool poll();

        /**
         * @brief Close connection and shutdown LIDAR
         */
        void close();

        /**
         * @brief Request shutdown (thread-safe)
         */
        void shutdown();

        /**
         * @brief Check if shutdown has been requested
         * @return true if shutting down
         */
        bool isShuttingDown() const;

        // Getters for accessing scan data
        const std::vector<float>& getRanges() const { return ranges_; }
        const std::vector<float>& getIntensities() const { return intensities_; }
        double getAngleIncrement() const { return angle_increment_; }
        double getAngleMin() const { return angle_min_; }
        double getAngleMax() const { return angle_max_; }
        double getRangeMin() const { return range_min_; }
        double getRangeMax() const { return range_max_; }
        uint32_t getRPMs() const { return rpms_; }

        /**
         * @brief Get range measurement at specific angle
         * @param angle_degrees Angle in degrees (0-359)
         * @return Range in meters, or -1 if invalid angle
         */
        float getRangeAtAngle(int angle_degrees) const;

        /**
         * @brief Get intensity measurement at specific angle
         * @param angle_degrees Angle in degrees (0-359)
         * @return Intensity value, or -1 if invalid angle
         */
        float getIntensityAtAngle(int angle_degrees) const;
    };

} // namespace lfcd_lidar

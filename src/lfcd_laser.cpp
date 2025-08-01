/* SPDX-License-Identifier: BSD-3-Clause
 * Original: Copyright (c) 2016-2017, Hitachi-LG Data Storage, ROBOTIS
 * Modified: Copyright (c) 2025, Jan Blumenkamp
 */

#include "lfcd_lidar/lfcd_laser.hpp"

namespace lfcd_lidar {

    LFCDLaser::LFCDLaser(const std::string& port, uint32_t baud_rate)
            : io_service_(),
              serial_(io_service_),
              port_(port),
              baud_rate_(baud_rate),
              shutting_down_(false),
              rpms_(0)
    {
        // Initialize laser parameters
        angle_increment_ = (2.0 * M_PI / 360.0);
        angle_min_ = 0.0;
        angle_max_ = 2.0 * M_PI - angle_increment_;
        range_min_ = 0.12;
        range_max_ = 3.5;
        ranges_.resize(360);
        intensities_.resize(360);

        try {
            // Open and configure serial port
            serial_.open(port_);
            serial_.set_option(boost::asio::serial_port_base::baud_rate(baud_rate_));

            std::cout << "Connected to LIDAR on port: " << port_ << std::endl;
            std::cout << "Baud rate: " << baud_rate_ << std::endl;

            // Start motor
            boost::asio::write(serial_, boost::asio::buffer("b", 1));
            std::cout << "Started LIDAR motor" << std::endl;

        } catch (const std::exception& e) {
            std::cerr << "Error initializing LIDAR: " << e.what() << std::endl;
            throw;
        }
    }

    LFCDLaser::~LFCDLaser() {
        if (!shutting_down_) {
            close();
        }
    }

    bool LFCDLaser::poll() {
        uint8_t start_count = 0;
        bool got_scan = false;
        std::array<uint8_t, 2520> raw_bytes;
        uint8_t good_sets = 0;
        uint32_t motor_speed = 0;
        rpms_ = 0;
        int index;

        try {
            while (!shutting_down_ && !got_scan) {
                // Wait until first data sync of frame: 0xFA, 0xA0
                boost::asio::read(serial_, boost::asio::buffer(&raw_bytes[start_count], 1));

                if (start_count == 0) {
                    if (raw_bytes[start_count] == 0xFA) {
                        start_count = 1;
                    }
                } else if (start_count == 1) {
                    if (raw_bytes[start_count] == 0xA0) {
                        start_count = 0;

                        // Now that entire start sequence has been found, read in the rest of the message
                        got_scan = true;

                        boost::asio::read(serial_, boost::asio::buffer(&raw_bytes[2], 2518));

                        // Process the complete frame
                        for (uint16_t i = 0; i < raw_bytes.size(); i = i + 42) {
                            if (raw_bytes[i] == 0xFA && raw_bytes[i + 1] == (0xA0 + i / 42)) {
                                good_sets++;
                                motor_speed += (raw_bytes[i + 3] << 8) + raw_bytes[i + 2];

                                for (uint16_t j = i + 4; j < i + 40; j = j + 6) {
                                    index = 6 * (i / 42) + (j - 4 - i) / 6;

                                    // Four bytes per reading
                                    uint8_t byte0 = raw_bytes[j];
                                    uint8_t byte1 = raw_bytes[j + 1];
                                    uint8_t byte2 = raw_bytes[j + 2];
                                    uint8_t byte3 = raw_bytes[j + 3];

                                    uint16_t intensity = (byte1 << 8) + byte0;
                                    uint16_t range = (byte3 << 8) + byte2;

                                    ranges_[359 - index] = range / 1000.0;
                                    intensities_[359 - index] = intensity;
                                }
                            }
                        }

                        rpms_ = motor_speed / good_sets / 10;
                        return true; // Successfully got a complete frame

                    } else {
                        start_count = 0;
                    }
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "Error reading from LIDAR: " << e.what() << std::endl;
            return false;
        }

        return false;
    }

    void LFCDLaser::close() {
        std::cout << "Shutting down LIDAR..." << std::endl;
        shutting_down_ = true;
        try {
            // Stop motor
            boost::asio::write(serial_, boost::asio::buffer("e", 1));
            serial_.close();
            std::cout << "LIDAR shutdown complete." << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error during shutdown: " << e.what() << std::endl;
        }
    }

    bool LFCDLaser::isShuttingDown() const {
        return shutting_down_;
    }

    void LFCDLaser::shutdown() {
        shutting_down_ = true;
    }

    float LFCDLaser::getRangeAtAngle(int angle_degrees) const {
        if (angle_degrees < 0 || angle_degrees >= 360) {
            return -1.0f;
        }
        return ranges_[angle_degrees];
    }

    float LFCDLaser::getIntensityAtAngle(int angle_degrees) const {
        if (angle_degrees < 0 || angle_degrees >= 360) {
            return -1.0f;
        }
        return intensities_[angle_degrees];
    }

} // namespace lfcd_lidar

/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2025, Jan Blumenkamp
 */

#include "lfcd_lidar/lfcd_laser.hpp"

// Utility functions for visualization and output
void printScanData(const lfcd_lidar::LFCDLaser& laser) {
    std::cout << "\n=== LIDAR Scan Data ===" << std::endl;
    std::cout << "Timestamp: " << std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count() << " ms" << std::endl;
    std::cout << "Motor RPM: " << laser.getRPMs() << std::endl;

    // Print some key angles (every 30 degrees)
    for (int angle = 0; angle < 360; angle += 30) {
        double range = laser.getRangeAtAngle(angle);
        double intensity = laser.getIntensityAtAngle(angle);
        std::cout << "Angle " << angle << "°: Range=" << range << "m, Intensity=" << intensity << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

void printFullScan(const lfcd_lidar::LFCDLaser& laser) {
    std::cout << "\n=== Full 360° Scan ===" << std::endl;
    for (int angle = 0; angle < 360; angle++) {
        double range = laser.getRangeAtAngle(angle);
        double intensity = laser.getIntensityAtAngle(angle);
        std::cout << angle << "°: " << range << "m (" << intensity << ")" << std::endl;
    }
    std::cout << "=====================\n" << std::endl;
}

void printPolarPlot(const lfcd_lidar::LFCDLaser& laser) {
    std::cout << "\n=== Simple Polar Visualization ===" << std::endl;
    std::cout << "Legend: . = close (0-1m), o = medium (1-2m), O = far (2m+)" << std::endl;

    const int plot_size = 21;
    const int center = plot_size / 2;
    std::vector<std::string> plot(plot_size, std::string(plot_size, ' '));

    // Draw center
    plot[center][center] = '+';

    // Plot LIDAR points
    for (int angle = 0; angle < 360; angle += 5) { // Sample every 5 degrees
        double range = laser.getRangeAtAngle(angle);
        if (range > 0.1 && range < 3.5) {
            double rad = angle * M_PI / 180.0;
            int x = center + (int)(range * center * 0.8 * cos(rad) / 3.5);
            int y = center - (int)(range * center * 0.8 * sin(rad) / 3.5);

            if (x >= 0 && x < plot_size && y >= 0 && y < plot_size) {
                char symbol;
                if (range < 1.0) symbol = '.';
                else if (range < 2.0) symbol = 'o';
                else symbol = 'O';
                plot[y][x] = symbol;
            }
        }
    }

    for (const auto& row : plot) {
        std::cout << row << std::endl;
    }
    std::cout << "===================================\n" << std::endl;
}

int main(int argc, char* argv[]) {
    std::string port = "/dev/ttyUSB0";
    uint32_t baud_rate = 230400;

    // Parse command line arguments
    if (argc >= 2) {
        port = argv[1];
    }
    if (argc >= 3) {
        baud_rate = std::atoi(argv[2]);
    }

    std::cout << "LIDAR Reader - Example Application" << std::endl;
    std::cout << "Usage: " << argv[0] << " [port] [baud_rate]" << std::endl;
    std::cout << "Default: " << argv[0] << " /dev/ttyUSB0 230400" << std::endl;
    std::cout << "Press Ctrl+C to exit\n" << std::endl;

    try {
        boost::asio::io_service io;
        lfcd_lidar::LFCDLaser laser(port, baud_rate);

        int scan_count = 0;
        while (true) {
            if (laser.poll()) {
                scan_count++;

                // Print different types of output based on scan count
                if (scan_count % 60 == 1) {
                    // Every 60th scan, show a polar plot
                    printPolarPlot(laser);
                } else if (scan_count % 10 == 1) {
                    // Every 10th scan, show key angles
                    printScanData(laser);
                } else {
                    // Just show a simple progress indicator
                    std::cout << "Scan #" << scan_count << " (RPM: " << laser.getRPMs()
                              << ") - Range at 0°: " << laser.getRangeAtAngle(0) << "m" << std::endl;
                }

                // Small delay to make output readable
                std::this_thread::sleep_for(std::chrono::milliseconds(100));

                if (laser.isShuttingDown()) {
                    break;
                }
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Application error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

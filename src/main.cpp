/**
 * Vehicle Maintenance Reminder System
 *
 * A comprehensive C++ application for tracking vehicle maintenance schedules,
 * service history, and generating maintenance reminders.
 *
 * Features:
 * - Multi-vehicle management
 * - Maintenance scheduling (time-based and mileage-based)
 * - Automated reminder notifications
 * - Complete service history tracking
 * - Cost analysis and reporting
 * - Data persistence and backup
 *
 * Author: Vehicle Maintenance System Team
 * Version: 1.0
 * Date: January 2026
 */

#include "Application.h"
#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    try {
        // Create and run the application
        Application app;

        // Optional: Configure custom directories from command line
        if (argc > 1) {
            app.setDataDirectory(argv[1]);
        }
        if (argc > 2) {
            app.setBackupDirectory(argv[2]);
        }

        // Initialize and run
        if (app.initialize()) {
            app.run();
        } else {
            std::cerr << "Failed to initialize application." << std::endl;
            return 1;
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred." << std::endl;
        return 1;
    }

    return 0;
}

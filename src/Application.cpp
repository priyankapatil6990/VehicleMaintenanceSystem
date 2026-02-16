#include "Application.h"
#include "FileManager.h"
#include "UIManager.h"
#include <iostream>

// Constructor and destructor
Application::Application()
    : menu(nullptr),
      dataDirectory("data"),
      backupDirectory("backups"),
      initialized(false) {}

Application::~Application() {
    shutdown();
}

// Lifecycle
bool Application::initialize() {
    if (initialized) {
        return true;
    }

    // Display welcome message
    UIManager::clearScreen();
    UIManager::displayHeader("VEHICLE MAINTENANCE REMINDER SYSTEM");
    UIManager::displayInfo("Initializing...");

    // Initialize directories
    if (!initializeDirectories()) {
        UIManager::displayError("Failed to initialize data directories.");
        return false;
    }

    // Configure FileManager
    FileManager* fm = FileManager::getInstance();
    fm->setDataDirectory(dataDirectory);
    fm->setBackupDirectory(backupDirectory);

    // Load data
    if (!loadData()) {
        UIManager::displayWarning("No existing data found. Starting fresh.");
        initializeDefaultData();
    }

    // Create menu
    menu = new Menu(vehicleManager, maintenanceManager, reminderManager);

    initialized = true;
    UIManager::displaySuccess("System initialized successfully.");

    return true;
}

void Application::run() {
    if (!initialized) {
        if (!initialize()) {
            UIManager::displayError("Failed to initialize application.");
            return;
        }
    }

    // Run the main menu
    menu->run();
}

void Application::shutdown() {
    if (initialized) {
        // Save data
        saveAllData();

        // Clean up
        if (menu != nullptr) {
            delete menu;
            menu = nullptr;
        }

        // Destroy FileManager singleton
        FileManager::destroyInstance();

        initialized = false;
    }
}

// Configuration
void Application::setDataDirectory(const std::string& dir) {
    dataDirectory = dir;
}

void Application::setBackupDirectory(const std::string& dir) {
    backupDirectory = dir;
}

// Data management
bool Application::saveAllData() {
    FileManager* fm = FileManager::getInstance();

    return fm->saveAllData(
        vehicleManager.getAllVehicles(),
        maintenanceManager.getAllMaintenanceTypes(),
        maintenanceManager.getAllSchedules(),
        maintenanceManager.getAllServiceRecords()
    );
}

bool Application::loadAllData() {
    return loadData();
}

void Application::handleLoadErrors() {
    UIManager::displayWarning("Some data files could not be loaded.");
    UIManager::displayInfo("The system will continue with available data.");

    // Initialize defaults for missing data
    if (maintenanceManager.getAllMaintenanceTypes().empty()) {
        maintenanceManager.loadDefaultMaintenanceTypes();
    }
}

// Getters for managers
VehicleManager& Application::getVehicleManager() {
    return vehicleManager;
}

MaintenanceManager& Application::getMaintenanceManager() {
    return maintenanceManager;
}

ReminderManager& Application::getReminderManager() {
    return reminderManager;
}

// Private methods
bool Application::initializeDirectories() {
    FileManager* fm = FileManager::getInstance();
    fm->setDataDirectory(dataDirectory);
    fm->setBackupDirectory(backupDirectory);

    bool success = true;
    success = fm->ensureDataDirectory() && success;
    success = fm->ensureBackupDirectory() && success;

    return success;
}

bool Application::loadData() {
    FileManager* fm = FileManager::getInstance();

    std::vector<Vehicle> vehicles;
    std::vector<MaintenanceType> types;
    std::vector<MaintenanceSchedule> schedules;
    std::vector<ServiceRecord> records;

    bool success = fm->loadAllData(vehicles, types, schedules, records);

    if (success) {
        vehicleManager.setVehicles(vehicles);
        maintenanceManager.setMaintenanceTypes(types);
        maintenanceManager.setSchedules(schedules);
        maintenanceManager.setServiceHistory(records);
    }

    return success && (!vehicles.empty() || !types.empty());
}

void Application::initializeDefaultData() {
    // Load default maintenance types
    maintenanceManager.loadDefaultMaintenanceTypes();

    // Save the default data
    saveAllData();
}

void Application::checkStartupReminders() {
    reminderManager.checkAllReminders(maintenanceManager, vehicleManager);

    int overdueCount = reminderManager.getOverdueCount();
    int upcomingCount = reminderManager.getUpcomingCount();

    if (overdueCount > 0) {
        UIManager::displayWarning("You have " + std::to_string(overdueCount) +
                                  " OVERDUE maintenance item(s)!");
    }

    if (upcomingCount > 0) {
        UIManager::displayInfo("You have " + std::to_string(upcomingCount) +
                               " upcoming maintenance item(s).");
    }
}

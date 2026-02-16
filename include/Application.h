#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include "VehicleManager.h"
#include "MaintenanceManager.h"
#include "ReminderManager.h"
#include "Menu.h"

class Application {
private:
    VehicleManager vehicleManager;
    MaintenanceManager maintenanceManager;
    ReminderManager reminderManager;
    Menu* menu;

    std::string dataDirectory;
    std::string backupDirectory;
    bool initialized;

    // Initialization helpers
    bool initializeDirectories();
    bool loadData();
    void initializeDefaultData();
    void checkStartupReminders();

public:
    // Constructor and destructor
    Application();
    ~Application();

    // Lifecycle
    bool initialize();
    void run();
    void shutdown();

    // Configuration
    void setDataDirectory(const std::string& dir);
    void setBackupDirectory(const std::string& dir);

    // Data management
    bool saveAllData();
    bool loadAllData();
    void handleLoadErrors();

    // Getters for managers (for testing)
    VehicleManager& getVehicleManager();
    MaintenanceManager& getMaintenanceManager();
    ReminderManager& getReminderManager();
};

#endif // APPLICATION_H

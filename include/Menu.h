#ifndef MENU_H
#define MENU_H

#include <vector>
#include <string>
#include <stack>
#include "VehicleManager.h"
#include "MaintenanceManager.h"
#include "ReminderManager.h"
#include "ReportGenerator.h"

class Menu {
private:
    VehicleManager& vehicleManager;
    MaintenanceManager& maintenanceManager;
    ReminderManager& reminderManager;
    ReportGenerator reportGenerator;

    std::stack<std::string> navigationStack;
    bool running;

    // Menu handlers
    void handleMainMenu();
    void handleVehicleMenu();
    void handleMaintenanceMenu();
    void handleReminderMenu();
    void handleHistoryMenu();
    void handleReportMenu();
    void handleSettingsMenu();
    void handleBackupMenu();

    // Vehicle operations
    void handleAddVehicle();
    void handleUpdateVehicle();
    void handleDeleteVehicle();
    void handleListVehicles();
    void handleUpdateMileage();
    void handleViewVehicleDetails();

    // Maintenance operations
    void handleAddMaintenanceType();
    void handleScheduleMaintenance();
    void handleCompleteMaintenance();
    void handleRescheduleMaintenance();
    void handleViewSchedules();
    void handleViewMaintenanceTypes();

    // Reminder operations
    void handleViewAllReminders();
    void handleViewOverdueReminders();
    void handleViewUpcomingReminders();

    // History operations
    void handleViewVehicleHistory();
    void handleFilterHistory();
    void handleExportHistory();

    // Report operations
    void handleServiceSummaryReport();
    void handleCostAnalysisReport();
    void handleMaintenanceFrequencyReport();

    // Settings operations
    void handleBackupData();
    void handleRestoreData();
    void handleExportData();

    // Navigation
    void pushMenu(const std::string& menuName);
    void popMenu();
    std::string getCurrentMenu() const;

    // Helper methods
    int getMenuChoice(int min, int max);
    void saveData();
    void loadData();

public:
    // Constructor
    Menu(VehicleManager& vm, MaintenanceManager& mm, ReminderManager& rm);

    // Main entry points
    void run();
    void displayMainMenu();
    void displayVehicleMenu();
    void displayMaintenanceMenu();
    void displayReminderView();
    void displayHistoryMenu();
    void displayReportMenu();
    void displaySettingsMenu();
    void displayBackupMenu();

    // Navigation
    void navigateToVehicleMenu();
    void navigateToMaintenanceMenu();
    void navigateToReminderView();
    void navigateToHistoryMenu();
    void navigateToReportMenu();
    void navigateToSettings();
    void returnToMainMenu();
    void exitApplication();

    // Startup
    void displayStartupReminders();
    void initialize();
};

#endif // MENU_H

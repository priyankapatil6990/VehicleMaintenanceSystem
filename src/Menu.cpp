#include "Menu.h"
#include "UIManager.h"
#include "InputValidator.h"
#include "FileManager.h"
#include <iostream>
#include <limits>

// Constructor
Menu::Menu(VehicleManager& vm, MaintenanceManager& mm, ReminderManager& rm)
    : vehicleManager(vm), maintenanceManager(mm), reminderManager(rm),
      running(true) {}

// Main entry points
void Menu::run() {
    initialize();

    while (running) {
        handleMainMenu();
    }

    // Save data before exit
    saveData();
}

void Menu::initialize() {
    loadData();

    // Initialize default maintenance types if none exist
    if (maintenanceManager.getAllMaintenanceTypes().empty()) {
        maintenanceManager.loadDefaultMaintenanceTypes();
    }

    // Check for reminders on startup
    displayStartupReminders();
}

void Menu::displayStartupReminders() {
    reminderManager.checkAllReminders(maintenanceManager, vehicleManager);

    int overdueCount = reminderManager.getOverdueCount();
    int upcomingCount = reminderManager.getUpcomingCount();

    if (overdueCount > 0 || upcomingCount > 0) {
        UIManager::displayHeader("MAINTENANCE ALERTS");

        if (overdueCount > 0) {
            UIManager::displayWarning("You have " + std::to_string(overdueCount) + " OVERDUE maintenance item(s)!");
            auto overdueReminders = reminderManager.getOverdueReminders();
            for (const auto& r : overdueReminders) {
                std::cout << "    - " << r.getDisplayInfo() << "\n";
            }
        }

        if (upcomingCount > 0) {
            UIManager::displayInfo("You have " + std::to_string(upcomingCount) + " upcoming maintenance item(s).");
        }

        UIManager::pauseScreen();
    }
}

// Main Menu
void Menu::displayMainMenu() {
    UIManager::displayMenuHeader("VEHICLE MAINTENANCE REMINDER SYSTEM");

    std::vector<std::string> options = {
        "Vehicle Management",
        "Maintenance Scheduling",
        "View Reminders",
        "Service History",
        "Reports",
        "Settings & Backup",
        "Exit"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleMainMenu() {
    displayMainMenu();
    int choice = getMenuChoice(1, 7);

    switch (choice) {
        case 1: handleVehicleMenu(); break;
        case 2: handleMaintenanceMenu(); break;
        case 3: handleReminderMenu(); break;
        case 4: handleHistoryMenu(); break;
        case 5: handleReportMenu(); break;
        case 6: handleSettingsMenu(); break;
        case 7: exitApplication(); break;
        default: break;
    }
}

// Vehicle Menu
void Menu::displayVehicleMenu() {
    UIManager::displayMenuHeader("VEHICLE MANAGEMENT");

    std::vector<std::string> options = {
        "Add New Vehicle",
        "Update Vehicle",
        "Delete Vehicle",
        "View All Vehicles",
        "Update Mileage",
        "View Vehicle Details",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleVehicleMenu() {
    bool inMenu = true;
    while (inMenu) {
        displayVehicleMenu();
        int choice = getMenuChoice(1, 7);

        switch (choice) {
            case 1: handleAddVehicle(); break;
            case 2: handleUpdateVehicle(); break;
            case 3: handleDeleteVehicle(); break;
            case 4: handleListVehicles(); break;
            case 5: handleUpdateMileage(); break;
            case 6: handleViewVehicleDetails(); break;
            case 7: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleAddVehicle() {
    UIManager::displayHeader("ADD NEW VEHICLE");
    UIManager::promptVehicleDetails();

    std::string make = InputValidator::getValidatedString("  Make: ", 1, 50);
    std::string model = InputValidator::getValidatedString("  Model: ", 1, 50);
    int year = InputValidator::getValidatedInteger("  Year: ", 1900, 2030);

    std::string vin;
    while (true) {
        vin = InputValidator::getValidatedString("  VIN (17 characters): ", 17, 17);
        if (InputValidator::validateVIN(vin)) break;
        UIManager::displayValidationError("VIN", "Must be 17 alphanumeric characters (no I, O, Q)");
    }

    Date purchaseDate = InputValidator::getValidatedDate("  Purchase Date");
    int mileage = InputValidator::getValidatedInteger("  Current Mileage: ", 0, 999999);

    Vehicle vehicle(make, model, year, vin);
    vehicle.setPurchaseDate(purchaseDate);
    vehicle.setCurrentMileage(mileage);

    if (vehicleManager.addVehicle(vehicle)) {
        UIManager::displaySuccess("Vehicle added successfully! ID: " + std::to_string(vehicle.getVehicleId()));
        saveData();
    } else {
        UIManager::displayError("Failed to add vehicle. VIN may already exist.");
    }

    UIManager::pauseScreen();
}

void Menu::handleUpdateVehicle() {
    UIManager::displayHeader("UPDATE VEHICLE");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles to update.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Enter Vehicle ID to update (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    Vehicle* vehicle = vehicleManager.getVehicle(id);
    if (vehicle == nullptr) {
        UIManager::displayError("Vehicle not found.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayInfo("Leave blank to keep current value.");

    std::cout << "  Current Make: " << vehicle->getMake() << "\n";
    std::cout << "  New Make (or Enter to skip): ";
    std::string make;
    std::getline(std::cin, make);
    if (!make.empty()) vehicle->setMake(make);

    std::cout << "  Current Model: " << vehicle->getModel() << "\n";
    std::cout << "  New Model (or Enter to skip): ";
    std::string model;
    std::getline(std::cin, model);
    if (!model.empty()) vehicle->setModel(model);

    UIManager::displaySuccess("Vehicle updated successfully!");
    saveData();
    UIManager::pauseScreen();
}

void Menu::handleDeleteVehicle() {
    UIManager::displayHeader("DELETE VEHICLE");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles to delete.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Enter Vehicle ID to delete (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    if (!vehicleManager.vehicleExists(id)) {
        UIManager::displayError("Vehicle not found.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayWarning("This will also delete all associated schedules and history!");

    if (UIManager::confirmDeletion("vehicle")) {
        // Create backup first
        FileManager::getInstance()->backupData();

        // Delete associated data
        maintenanceManager.deleteVehicleSchedules(id);
        maintenanceManager.deleteVehicleHistory(id);

        if (vehicleManager.deleteVehicle(id)) {
            UIManager::displaySuccess("Vehicle deleted successfully.");
            saveData();
        } else {
            UIManager::displayError("Failed to delete vehicle.");
        }
    }

    UIManager::pauseScreen();
}

void Menu::handleListVehicles() {
    UIManager::displayHeader("ALL VEHICLES");
    UIManager::displayVehicleTable(vehicleManager.getAllVehicles());
    UIManager::pauseScreen();
}

void Menu::handleUpdateMileage() {
    UIManager::displayHeader("UPDATE MILEAGE");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Enter Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    Vehicle* vehicle = vehicleManager.getVehicle(id);
    if (vehicle == nullptr) {
        UIManager::displayError("Vehicle not found.");
        UIManager::pauseScreen();
        return;
    }

    std::cout << "\n  Current Mileage: " << vehicle->getCurrentMileage() << " miles\n";
    int newMileage = InputValidator::getValidatedInteger("  New Mileage: ",
                                                         vehicle->getCurrentMileage(), 999999);

    if (vehicleManager.updateMileage(id, newMileage)) {
        UIManager::displaySuccess("Mileage updated successfully.");
        saveData();

        // Check for new reminders
        reminderManager.checkAllReminders(maintenanceManager, vehicleManager);
        int newReminders = reminderManager.getReminderCount();
        if (newReminders > 0) {
            UIManager::displayWarning("You have " + std::to_string(newReminders) + " active reminder(s).");
        }
    } else {
        UIManager::displayError("Failed to update mileage.");
    }

    UIManager::pauseScreen();
}

void Menu::handleViewVehicleDetails() {
    UIManager::displayHeader("VEHICLE DETAILS");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Enter Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    const Vehicle* vehicle = vehicleManager.getVehicle(id);
    if (vehicle == nullptr) {
        UIManager::displayError("Vehicle not found.");
    } else {
        UIManager::displayVehicleDetails(*vehicle);
    }

    UIManager::pauseScreen();
}

// Maintenance Menu
void Menu::displayMaintenanceMenu() {
    UIManager::displayMenuHeader("MAINTENANCE SCHEDULING");

    std::vector<std::string> options = {
        "Schedule New Maintenance",
        "Complete Maintenance",
        "Reschedule Maintenance",
        "View All Schedules",
        "Add Custom Maintenance Type",
        "View Maintenance Types",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleMaintenanceMenu() {
    bool inMenu = true;
    while (inMenu) {
        displayMaintenanceMenu();
        int choice = getMenuChoice(1, 7);

        switch (choice) {
            case 1: handleScheduleMaintenance(); break;
            case 2: handleCompleteMaintenance(); break;
            case 3: handleRescheduleMaintenance(); break;
            case 4: handleViewSchedules(); break;
            case 5: handleAddMaintenanceType(); break;
            case 6: handleViewMaintenanceTypes(); break;
            case 7: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleScheduleMaintenance() {
    UIManager::displayHeader("SCHEDULE MAINTENANCE");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered. Add a vehicle first.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int vehicleId = InputValidator::getValidatedInteger("\n  Select Vehicle ID (0 to cancel): ", 0, 9999);

    if (vehicleId == 0) return;

    if (!vehicleManager.vehicleExists(vehicleId)) {
        UIManager::displayError("Vehicle not found.");
        UIManager::pauseScreen();
        return;
    }

    auto types = maintenanceManager.getAllMaintenanceTypes();
    UIManager::displayMaintenanceTypeSelection(types);
    int typeId = InputValidator::getValidatedInteger("\n  Select Maintenance Type (0 to cancel): ", 0, 99);

    if (typeId == 0) return;

    if (maintenanceManager.scheduleMaintenance(vehicleId, typeId, vehicleManager)) {
        auto schedules = maintenanceManager.getVehicleSchedules(vehicleId);
        if (!schedules.empty()) {
            UIManager::displayScheduleConfirmation(schedules.back());
        }
        saveData();
    } else {
        UIManager::displayError("Failed to schedule maintenance.");
    }

    UIManager::pauseScreen();
}

void Menu::handleCompleteMaintenance() {
    UIManager::displayHeader("COMPLETE MAINTENANCE");

    auto pending = maintenanceManager.getPendingSchedules();
    if (pending.empty()) {
        UIManager::displayInfo("No pending maintenance to complete.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayScheduleList(pending);
    int scheduleId = InputValidator::getValidatedInteger("\n  Select Schedule ID to complete (0 to cancel): ", 0, 9999);

    if (scheduleId == 0) return;

    MaintenanceSchedule* schedule = maintenanceManager.getSchedule(scheduleId);
    if (schedule == nullptr) {
        UIManager::displayError("Schedule not found.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::promptServiceDetails();

    Date serviceDate = InputValidator::getValidatedDate("  Service Date");
    int serviceMileage = InputValidator::getValidatedInteger("  Mileage at Service: ", 0, 999999);
    std::string provider = InputValidator::getValidatedString("  Service Provider: ", 1, 100);
    float cost = InputValidator::getValidatedFloat("  Actual Cost: $", 0, 99999);

    std::cout << "  Notes (optional): ";
    std::string notes;
    std::getline(std::cin, notes);

    ServiceRecord record;
    record.setServiceDate(serviceDate);
    record.setServiceMileage(serviceMileage);
    record.setServiceProvider(provider);
    record.setActualCost(cost);
    record.setNotes(notes);

    if (maintenanceManager.completeMaintenance(scheduleId, record)) {
        UIManager::displaySuccess("Maintenance completed and recorded!");

        // Update vehicle mileage if service mileage is higher
        Vehicle* vehicle = vehicleManager.getVehicle(schedule->getVehicleId());
        if (vehicle && serviceMileage > vehicle->getCurrentMileage()) {
            vehicleManager.updateMileage(schedule->getVehicleId(), serviceMileage);
        }

        // Schedule next occurrence
        maintenanceManager.scheduleNextOccurrence(
            schedule->getVehicleId(),
            schedule->getMaintenanceTypeId(),
            serviceDate,
            serviceMileage,
            vehicleManager
        );

        saveData();
    } else {
        UIManager::displayError("Failed to complete maintenance.");
    }

    UIManager::pauseScreen();
}

void Menu::handleRescheduleMaintenance() {
    UIManager::displayHeader("RESCHEDULE MAINTENANCE");

    auto pending = maintenanceManager.getPendingSchedules();
    if (pending.empty()) {
        UIManager::displayInfo("No pending maintenance to reschedule.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayScheduleList(pending);
    int scheduleId = InputValidator::getValidatedInteger("\n  Select Schedule ID (0 to cancel): ", 0, 9999);

    if (scheduleId == 0) return;

    std::cout << "\n  Reschedule by:\n";
    std::cout << "  1. New Date\n";
    std::cout << "  2. New Mileage\n";
    int choice = InputValidator::getValidatedInteger("  Choice: ", 1, 2);

    if (choice == 1) {
        Date newDate = InputValidator::getValidatedDate("  New Due Date");
        if (maintenanceManager.rescheduleMaintenance(scheduleId, newDate)) {
            UIManager::displaySuccess("Maintenance rescheduled.");
            saveData();
        } else {
            UIManager::displayError("Failed to reschedule.");
        }
    } else {
        int newMileage = InputValidator::getValidatedInteger("  New Due Mileage: ", 0, 999999);
        if (maintenanceManager.rescheduleMaintenance(scheduleId, newMileage)) {
            UIManager::displaySuccess("Maintenance rescheduled.");
            saveData();
        } else {
            UIManager::displayError("Failed to reschedule.");
        }
    }

    UIManager::pauseScreen();
}

void Menu::handleViewSchedules() {
    UIManager::displayHeader("ALL SCHEDULES");
    UIManager::displayScheduleList(maintenanceManager.getAllSchedules());
    UIManager::pauseScreen();
}

void Menu::handleAddMaintenanceType() {
    UIManager::displayHeader("ADD CUSTOM MAINTENANCE TYPE");
    UIManager::promptMaintenanceTypeDetails();

    std::string name = InputValidator::getValidatedString("  Name: ", 1, 50);
    std::string description = InputValidator::getValidatedString("  Description: ", 1, 200);
    int mileageInterval = InputValidator::getValidatedInteger("  Mileage Interval: ", 100, 100000);
    int timeInterval = InputValidator::getValidatedInteger("  Time Interval (days): ", 1, 730);
    float cost = InputValidator::getValidatedFloat("  Estimated Cost: $", 0, 9999);

    MaintenanceType type;
    type.setName(name);
    type.setDescription(description);
    type.setMileageInterval(mileageInterval);
    type.setTimeInterval(timeInterval);
    type.setEstimatedCost(cost);

    if (maintenanceManager.addMaintenanceType(type)) {
        UIManager::displaySuccess("Maintenance type added! ID: " + std::to_string(type.getTypeId()));
        saveData();
    } else {
        UIManager::displayError("Failed to add. Type name may already exist.");
    }

    UIManager::pauseScreen();
}

void Menu::handleViewMaintenanceTypes() {
    UIManager::displayHeader("MAINTENANCE TYPES");
    UIManager::displayMaintenanceTypeList(maintenanceManager.getAllMaintenanceTypes());
    UIManager::pauseScreen();
}

// Reminder Menu
void Menu::displayReminderView() {
    UIManager::displayMenuHeader("MAINTENANCE REMINDERS");

    std::vector<std::string> options = {
        "View All Reminders",
        "View Overdue Only",
        "View Upcoming Only",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleReminderMenu() {
    bool inMenu = true;
    while (inMenu) {
        displayReminderView();
        int choice = getMenuChoice(1, 4);

        switch (choice) {
            case 1: handleViewAllReminders(); break;
            case 2: handleViewOverdueReminders(); break;
            case 3: handleViewUpcomingReminders(); break;
            case 4: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleViewAllReminders() {
    reminderManager.checkAllReminders(maintenanceManager, vehicleManager);
    UIManager::displayHeader("ALL REMINDERS");
    UIManager::displayReminders(reminderManager.getAllReminders());
    UIManager::pauseScreen();
}

void Menu::handleViewOverdueReminders() {
    reminderManager.checkAllReminders(maintenanceManager, vehicleManager);
    UIManager::displayOverdueReminders(reminderManager.getAllReminders());
    UIManager::pauseScreen();
}

void Menu::handleViewUpcomingReminders() {
    reminderManager.checkAllReminders(maintenanceManager, vehicleManager);
    UIManager::displayUpcomingReminders(reminderManager.getAllReminders());
    UIManager::pauseScreen();
}

// History Menu
void Menu::displayHistoryMenu() {
    UIManager::displayMenuHeader("SERVICE HISTORY");

    std::vector<std::string> options = {
        "View Vehicle History",
        "View All History",
        "Filter History",
        "Export to CSV",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleHistoryMenu() {
    bool inMenu = true;
    while (inMenu) {
        displayHistoryMenu();
        int choice = getMenuChoice(1, 5);

        switch (choice) {
            case 1: handleViewVehicleHistory(); break;
            case 2:
                UIManager::displayHeader("ALL SERVICE HISTORY");
                UIManager::displayServiceHistory(maintenanceManager.getAllServiceRecords());
                UIManager::pauseScreen();
                break;
            case 3: handleFilterHistory(); break;
            case 4: handleExportHistory(); break;
            case 5: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleViewVehicleHistory() {
    UIManager::displayHeader("VEHICLE SERVICE HISTORY");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Select Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    auto history = maintenanceManager.getVehicleHistory(id);
    history = maintenanceManager.sortHistoryByDate(history, false);  // Most recent first

    const Vehicle* vehicle = vehicleManager.getVehicle(id);
    if (vehicle) {
        UIManager::displayHeader("History for " + vehicle->getDisplayInfo());
    }

    UIManager::displayServiceHistory(history);
    UIManager::pauseScreen();
}

void Menu::handleFilterHistory() {
    UIManager::displayHeader("FILTER SERVICE HISTORY");

    std::cout << "  Filter by:\n";
    std::cout << "  1. Date Range\n";
    std::cout << "  2. Maintenance Type\n";
    std::cout << "  3. Cost Range\n";
    int choice = InputValidator::getValidatedInteger("  Choice (0 to cancel): ", 0, 3);

    if (choice == 0) return;

    auto history = maintenanceManager.getAllServiceRecords();

    if (choice == 1) {
        UIManager::promptDateRange();
        Date startDate = InputValidator::getValidatedDate("  Start Date");
        Date endDate = InputValidator::getValidatedDate("  End Date");
        history = maintenanceManager.filterByDateRange(history, startDate, endDate);
    } else if (choice == 2) {
        UIManager::displayMaintenanceTypeSelection(maintenanceManager.getAllMaintenanceTypes());
        int typeId = InputValidator::getValidatedInteger("  Select Type: ", 1, 99);
        history = maintenanceManager.filterByMaintenanceType(history, typeId);
    } else {
        UIManager::promptCostRange();
        float minCost = InputValidator::getValidatedFloat("  Minimum Cost: $", 0, 99999);
        float maxCost = InputValidator::getValidatedFloat("  Maximum Cost: $", minCost, 99999);
        history = maintenanceManager.filterByCostRange(history, minCost, maxCost);
    }

    UIManager::displayHeader("FILTERED RESULTS");
    UIManager::displayServiceHistory(history);
    UIManager::pauseScreen();
}

void Menu::handleExportHistory() {
    UIManager::displayHeader("EXPORT TO CSV");
    UIManager::promptExportFilename();

    std::string filename;
    std::getline(std::cin, filename);

    if (filename.empty()) {
        filename = "service_history.csv";
    }

    if (FileManager::getInstance()->exportToCSV(maintenanceManager.getAllServiceRecords(), filename)) {
        UIManager::displaySuccess("Data exported to " + filename);
    } else {
        UIManager::displayError("Failed to export data.");
    }

    UIManager::pauseScreen();
}

// Report Menu
void Menu::displayReportMenu() {
    UIManager::displayMenuHeader("REPORTS");

    std::vector<std::string> options = {
        "Service Summary Report",
        "Cost Analysis Report",
        "Maintenance Frequency Report",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleReportMenu() {
    bool inMenu = true;
    while (inMenu) {
        displayReportMenu();
        int choice = getMenuChoice(1, 4);

        switch (choice) {
            case 1: handleServiceSummaryReport(); break;
            case 2: handleCostAnalysisReport(); break;
            case 3: handleMaintenanceFrequencyReport(); break;
            case 4: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleServiceSummaryReport() {
    UIManager::displayHeader("SERVICE SUMMARY REPORT");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Select Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    ReportData report = reportGenerator.generateServiceSummary(id, maintenanceManager, vehicleManager);
    UIManager::displayReport(report);
    UIManager::pauseScreen();
}

void Menu::handleCostAnalysisReport() {
    UIManager::displayHeader("COST ANALYSIS REPORT");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Select Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    UIManager::promptDateRange();
    Date startDate = InputValidator::getValidatedDate("  Start Date");
    Date endDate = InputValidator::getValidatedDate("  End Date");

    ReportData report = reportGenerator.generateCostAnalysis(id, startDate, endDate,
                                                              maintenanceManager, vehicleManager);
    UIManager::displayReport(report);
    UIManager::pauseScreen();
}

void Menu::handleMaintenanceFrequencyReport() {
    UIManager::displayHeader("MAINTENANCE FREQUENCY REPORT");

    auto vehicles = vehicleManager.getAllVehicles();
    if (vehicles.empty()) {
        UIManager::displayInfo("No vehicles registered.");
        UIManager::pauseScreen();
        return;
    }

    UIManager::displayVehicleList(vehicles);
    int id = InputValidator::getValidatedInteger("\n  Select Vehicle ID (0 to cancel): ", 0, 9999);

    if (id == 0) return;

    std::string report = reportGenerator.generateMaintenanceFrequency(id, maintenanceManager, vehicleManager);
    std::cout << "\n" << report << "\n";
    UIManager::pauseScreen();
}

// Settings Menu
void Menu::displaySettingsMenu() {
    UIManager::displayMenuHeader("SETTINGS & BACKUP");

    std::vector<std::string> options = {
        "Create Backup",
        "Restore from Backup",
        "Export All Data to CSV",
        "Back to Main Menu"
    };

    UIManager::displayMenuOptions(options);
}

void Menu::handleSettingsMenu() {
    bool inMenu = true;
    while (inMenu) {
        displaySettingsMenu();
        int choice = getMenuChoice(1, 4);

        switch (choice) {
            case 1: handleBackupData(); break;
            case 2: handleRestoreData(); break;
            case 3: handleExportData(); break;
            case 4: inMenu = false; break;
            default: break;
        }
    }
}

void Menu::handleBackupData() {
    UIManager::displayHeader("CREATE BACKUP");

    if (FileManager::getInstance()->backupData()) {
        UIManager::displaySuccess("Backup created successfully.");
    } else {
        UIManager::displayError("Failed to create backup.");
    }

    UIManager::pauseScreen();
}

void Menu::handleRestoreData() {
    UIManager::displayHeader("RESTORE FROM BACKUP");
    UIManager::displayWarning("This feature requires manual backup selection.");
    UIManager::displayInfo("Backups are stored in the 'backups' directory.");
    UIManager::pauseScreen();
}

void Menu::handleExportData() {
    UIManager::displayHeader("EXPORT ALL DATA");

    FileManager* fm = FileManager::getInstance();

    if (fm->exportVehiclesToCSV(vehicleManager.getAllVehicles(), "vehicles_export.csv") &&
        fm->exportSchedulesToCSV(maintenanceManager.getAllSchedules(), "schedules_export.csv") &&
        fm->exportToCSV(maintenanceManager.getAllServiceRecords(), "history_export.csv")) {
        UIManager::displaySuccess("All data exported to CSV files.");
    } else {
        UIManager::displayError("Failed to export some data.");
    }

    UIManager::pauseScreen();
}

// Navigation
void Menu::navigateToVehicleMenu() { handleVehicleMenu(); }
void Menu::navigateToMaintenanceMenu() { handleMaintenanceMenu(); }
void Menu::navigateToReminderView() { handleReminderMenu(); }
void Menu::navigateToHistoryMenu() { handleHistoryMenu(); }
void Menu::navigateToReportMenu() { handleReportMenu(); }
void Menu::navigateToSettings() { handleSettingsMenu(); }

void Menu::returnToMainMenu() {
    while (!navigationStack.empty()) {
        navigationStack.pop();
    }
}

void Menu::exitApplication() {
    if (UIManager::confirmAction("exit the application")) {
        running = false;
        UIManager::displayInfo("Saving data...");
        saveData();
        UIManager::displaySuccess("Goodbye!");
    }
}

void Menu::pushMenu(const std::string& menuName) {
    navigationStack.push(menuName);
}

void Menu::popMenu() {
    if (!navigationStack.empty()) {
        navigationStack.pop();
    }
}

std::string Menu::getCurrentMenu() const {
    if (navigationStack.empty()) {
        return "Main";
    }
    return navigationStack.top();
}

// Helper methods
int Menu::getMenuChoice(int min, int max) {
    return InputValidator::getValidatedInteger("\n  Enter choice: ", min, max);
}

void Menu::saveData() {
    FileManager* fm = FileManager::getInstance();
    fm->saveAllData(
        vehicleManager.getAllVehicles(),
        maintenanceManager.getAllMaintenanceTypes(),
        maintenanceManager.getAllSchedules(),
        maintenanceManager.getAllServiceRecords()
    );
}

void Menu::loadData() {
    FileManager* fm = FileManager::getInstance();

    std::vector<Vehicle> vehicles;
    std::vector<MaintenanceType> types;
    std::vector<MaintenanceSchedule> schedules;
    std::vector<ServiceRecord> records;

    fm->loadAllData(vehicles, types, schedules, records);

    vehicleManager.setVehicles(vehicles);
    maintenanceManager.setMaintenanceTypes(types);
    maintenanceManager.setSchedules(schedules);
    maintenanceManager.setServiceHistory(records);
}

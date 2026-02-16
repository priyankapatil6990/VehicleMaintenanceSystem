#include "UIManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>

#ifdef _WIN32
#include <cstdlib>
#define CLEAR_COMMAND "cls"
#else
#define CLEAR_COMMAND "clear"
#endif

// Screen utilities
void UIManager::clearScreen() {
    system(CLEAR_COMMAND);
}

void UIManager::pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void UIManager::displayHeader(const std::string& title) {
    std::cout << "\n";
    displayLine('=', SCREEN_WIDTH);
    displayCenteredText(title);
    displayLine('=', SCREEN_WIDTH);
    std::cout << "\n";
}

void UIManager::displayFooter() {
    displayLine('-', SCREEN_WIDTH);
}

void UIManager::displayLine(char character, int length) {
    std::cout << std::string(length, character) << "\n";
}

void UIManager::displayCenteredText(const std::string& text) {
    int padding = (SCREEN_WIDTH - static_cast<int>(text.length())) / 2;
    if (padding > 0) {
        std::cout << std::string(padding, ' ');
    }
    std::cout << text << "\n";
}

// Menu display
void UIManager::displayMenuHeader(const std::string& menuName) {
    clearScreen();
    displayHeader(menuName);
}

void UIManager::displayMenuOptions(const std::vector<std::string>& options) {
    for (size_t i = 0; i < options.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << options[i] << "\n";
    }
    std::cout << "\n";
}

void UIManager::displayMenuFooter() {
    displayLine('-', SCREEN_WIDTH);
}

void UIManager::displayBreadcrumb(const std::vector<std::string>& path) {
    std::cout << "  ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " > ";
        }
    }
    std::cout << "\n\n";
}

void UIManager::displayBackOption() {
    std::cout << "  0. Back to previous menu\n";
}

// Prompts and instructions
void UIManager::displayPrompt(const std::string& message) {
    std::cout << message;
}

void UIManager::displayInstruction(const std::string& instruction) {
    std::cout << "  [INFO] " << instruction << "\n";
}

void UIManager::displayHelp(const std::string& topic) {
    displayHeader("Help: " + topic);
    if (topic == "vehicle") {
        std::cout << "Vehicle Management Help:\n";
        std::cout << "- Add Vehicle: Enter vehicle details to register a new vehicle\n";
        std::cout << "- Update Vehicle: Modify existing vehicle information\n";
        std::cout << "- Delete Vehicle: Remove a vehicle and its associated data\n";
        std::cout << "- Update Mileage: Update the current odometer reading\n";
    } else if (topic == "maintenance") {
        std::cout << "Maintenance Scheduling Help:\n";
        std::cout << "- Schedule Maintenance: Set up a new maintenance reminder\n";
        std::cout << "- Complete Maintenance: Record that maintenance was performed\n";
        std::cout << "- Reschedule: Change the due date/mileage of scheduled maintenance\n";
    }
    pauseScreen();
}

void UIManager::displayFieldDescription(const std::string& field) {
    std::cout << "  [" << field << "]: ";
}

void UIManager::displayExamples(const std::string& inputType) {
    if (inputType == "date") {
        std::cout << "  Example: 01/15/2024 (MM/DD/YYYY)\n";
    } else if (inputType == "vin") {
        std::cout << "  Example: 1HGBH41JXMN109186 (17 characters)\n";
    } else if (inputType == "mileage") {
        std::cout << "  Example: 45000 (positive number)\n";
    }
}

void UIManager::displayNavigationHelp() {
    std::cout << "\n  Navigation: Enter the number of your choice.\n";
    std::cout << "  Enter 0 to go back, or 'q' to quit.\n";
}

// Messages
void UIManager::displaySuccess(const std::string& message) {
    std::cout << "\n  [SUCCESS] " << message << "\n";
}

void UIManager::displayError(const std::string& message) {
    std::cout << "\n  [ERROR] " << message << "\n";
}

void UIManager::displayWarning(const std::string& message) {
    std::cout << "\n  [WARNING] " << message << "\n";
}

void UIManager::displayInfo(const std::string& message) {
    std::cout << "\n  [INFO] " << message << "\n";
}

void UIManager::displayConfirmation(const std::string& message) {
    std::cout << "\n  " << message << "\n";
}

void UIManager::displayValidationError(const std::string& field, const std::string& reason) {
    std::cout << "\n  [INVALID] " << field << ": " << reason << "\n";
}

void UIManager::displayOperationError(const std::string& operation, const std::string& reason) {
    std::cout << "\n  [FAILED] " << operation << " failed: " << reason << "\n";
}

void UIManager::displayErrorWithSuggestion(const std::string& error, const std::string& suggestion) {
    std::cout << "\n  [ERROR] " << error << "\n";
    std::cout << "  [TIP] " << suggestion << "\n";
}

// Vehicle display
void UIManager::displayVehicle(const Vehicle& vehicle) {
    std::cout << vehicle.toString() << "\n";
}

void UIManager::displayVehicleList(const std::vector<Vehicle>& vehicles) {
    if (vehicles.empty()) {
        displayInfo("No vehicles registered.");
        return;
    }

    std::cout << "\n  Registered Vehicles:\n";
    displayLine('-', 60);

    for (size_t i = 0; i < vehicles.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << vehicles[i].getShortInfo()
                  << " (" << formatMileage(vehicles[i].getCurrentMileage()) << ")\n";
    }

    displayLine('-', 60);
    std::cout << "  Total: " << vehicles.size() << " vehicle(s)\n";
}

void UIManager::displayVehicleTable(const std::vector<Vehicle>& vehicles) {
    if (vehicles.empty()) {
        displayInfo("No vehicles registered.");
        return;
    }

    std::cout << "\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(15) << "Make"
              << std::setw(15) << "Model"
              << std::setw(8) << "Year"
              << std::setw(20) << "VIN"
              << std::setw(12) << "Mileage" << "\n";
    displayLine('-', SCREEN_WIDTH);

    for (const auto& v : vehicles) {
        displayVehicleRow(v, 0);
    }
}

void UIManager::displayVehicleRow(const Vehicle& vehicle, int index) {
    std::cout << std::left
              << std::setw(6) << vehicle.getVehicleId()
              << std::setw(15) << truncateString(vehicle.getMake(), 14)
              << std::setw(15) << truncateString(vehicle.getModel(), 14)
              << std::setw(8) << vehicle.getYear()
              << std::setw(20) << vehicle.getVIN()
              << std::setw(12) << formatMileage(vehicle.getCurrentMileage()) << "\n";
}

void UIManager::displayVehicleDetails(const Vehicle& vehicle) {
    displayHeader("Vehicle Details");
    std::cout << vehicle.toString() << "\n";
}

// Maintenance type display
void UIManager::displayMaintenanceType(const MaintenanceType& type) {
    std::cout << type.toString() << "\n";
}

void UIManager::displayMaintenanceTypeList(const std::vector<MaintenanceType>& types) {
    if (types.empty()) {
        displayInfo("No maintenance types available.");
        return;
    }

    std::cout << "\n  Maintenance Types:\n";
    displayLine('-', 60);

    for (const auto& type : types) {
        std::cout << "  " << type.getTypeId() << ". " << type.getDisplayInfo() << "\n";
    }
}

void UIManager::displayMaintenanceTypeSelection(const std::vector<MaintenanceType>& types) {
    displayMaintenanceTypeList(types);
    std::cout << "\n";
}

// Schedule display
void UIManager::displaySchedule(const MaintenanceSchedule& schedule) {
    std::cout << schedule.toString() << "\n";
}

void UIManager::displayScheduleList(const std::vector<MaintenanceSchedule>& schedules) {
    if (schedules.empty()) {
        displayInfo("No scheduled maintenance.");
        return;
    }

    std::cout << "\n  Scheduled Maintenance:\n";
    displayLine('-', 70);

    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(12) << "Vehicle"
              << std::setw(15) << "Due Date"
              << std::setw(12) << "Due Miles"
              << std::setw(12) << "Status"
              << std::setw(10) << "Est. Cost" << "\n";
    displayLine('-', 70);

    for (const auto& s : schedules) {
        std::cout << std::left
                  << std::setw(8) << s.getScheduleId()
                  << std::setw(12) << s.getVehicleId()
                  << std::setw(15) << s.getDueDate().toString()
                  << std::setw(12) << s.getDueMileage()
                  << std::setw(12) << statusToString(s.getStatus())
                  << std::setw(10) << formatCurrency(s.getEstimatedCost()) << "\n";
    }
}

void UIManager::displayPendingMaintenance(const std::vector<MaintenanceSchedule>& schedules) {
    std::vector<MaintenanceSchedule> pending;
    for (const auto& s : schedules) {
        if (s.getStatus() == Status::PENDING) {
            pending.push_back(s);
        }
    }
    displayScheduleList(pending);
}

void UIManager::displayScheduleConfirmation(const MaintenanceSchedule& schedule) {
    displaySuccess("Maintenance scheduled successfully!");
    std::cout << "\n  Schedule Details:\n";
    std::cout << "  - Schedule ID: " << schedule.getScheduleId() << "\n";
    std::cout << "  - Due Date: " << schedule.getDueDate().toString() << "\n";
    std::cout << "  - Due Mileage: " << formatMileage(schedule.getDueMileage()) << "\n";
    std::cout << "  - Estimated Cost: " << formatCurrency(schedule.getEstimatedCost()) << "\n";
}

// Service history display
void UIManager::displayServiceRecord(const ServiceRecord& record) {
    std::cout << record.toString() << "\n";
}

void UIManager::displayServiceHistory(const std::vector<ServiceRecord>& records) {
    if (records.empty()) {
        displayInfo("No service history available.");
        return;
    }

    displayHistoryTable(records);
}

void UIManager::displayHistoryTable(const std::vector<ServiceRecord>& records) {
    std::cout << "\n  Service History:\n";
    displayLine('-', 75);

    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(15) << "Date"
              << std::setw(12) << "Mileage"
              << std::setw(12) << "Cost"
              << std::setw(25) << "Provider" << "\n";
    displayLine('-', 75);

    for (const auto& r : records) {
        displayHistoryRow(r);
    }
}

void UIManager::displayHistoryRow(const ServiceRecord& record) {
    std::cout << std::left
              << std::setw(8) << record.getRecordId()
              << std::setw(15) << record.getServiceDate().toString()
              << std::setw(12) << formatMileage(record.getServiceMileage())
              << std::setw(12) << formatCurrency(record.getActualCost())
              << std::setw(25) << truncateString(record.getServiceProvider(), 24) << "\n";
}

// Reminder display
void UIManager::displayReminder(const Reminder& reminder) {
    std::cout << reminder.getDisplayInfo() << "\n";
}

void UIManager::displayReminders(const std::vector<Reminder>& reminders) {
    if (reminders.empty()) {
        displayInfo("No reminders at this time.");
        return;
    }

    displayReminderTable(reminders);
}

void UIManager::displayOverdueReminders(const std::vector<Reminder>& reminders) {
    std::vector<Reminder> overdue;
    for (const auto& r : reminders) {
        if (r.isOverdue()) {
            overdue.push_back(r);
        }
    }

    if (overdue.empty()) {
        displayInfo("No overdue maintenance.");
        return;
    }

    displayHeader("OVERDUE MAINTENANCE");
    displayReminderTable(overdue);
}

void UIManager::displayUpcomingReminders(const std::vector<Reminder>& reminders) {
    std::vector<Reminder> upcoming;
    for (const auto& r : reminders) {
        if (!r.isOverdue()) {
            upcoming.push_back(r);
        }
    }

    if (upcoming.empty()) {
        displayInfo("No upcoming maintenance.");
        return;
    }

    displayHeader("UPCOMING MAINTENANCE");
    displayReminderTable(upcoming);
}

void UIManager::displayReminderTable(const std::vector<Reminder>& reminders) {
    std::cout << "\n";
    std::cout << std::left
              << std::setw(10) << "Priority"
              << std::setw(25) << "Vehicle"
              << std::setw(20) << "Service"
              << std::setw(15) << "Due Date"
              << std::setw(10) << "Days" << "\n";
    displayLine('-', SCREEN_WIDTH);

    for (const auto& r : reminders) {
        std::cout << std::left
                  << std::setw(10) << formatPriority(r.getPriority())
                  << std::setw(25) << truncateString(r.getVehicleIdentification(), 24)
                  << std::setw(20) << truncateString(r.getMaintenanceTypeName(), 19)
                  << std::setw(15) << r.getDueDate().toString()
                  << std::setw(10) << r.getDaysUntilDue() << "\n";
    }
}

std::string UIManager::formatPriority(Priority priority) {
    switch (priority) {
        case Priority::CRITICAL: return "[!!!]";
        case Priority::HIGH:     return "[!!]";
        case Priority::MEDIUM:   return "[!]";
        case Priority::LOW:      return "[ ]";
        default:                 return "[?]";
    }
}

// Report display
void UIManager::displayReport(const ReportData& data) {
    std::cout << "\n";
    displayHeader("SERVICE SUMMARY REPORT");
    std::cout << "  Vehicle: " << data.vehicleInfo << "\n";
    std::cout << "  Generated: " << data.reportGeneratedDate.toString() << "\n";
    displayLine('-', 50);
    std::cout << "\n  OVERVIEW:\n";
    std::cout << "  - Total Services: " << data.totalServices << "\n";
    std::cout << "  - Total Cost: " << formatCurrency(data.totalCost) << "\n";
    std::cout << "  - Average Cost: " << formatCurrency(data.averageCost) << "\n";
    std::cout << "  - Most Common: " << data.mostCommonService << "\n";

    if (!data.costByType.empty()) {
        std::cout << "\n";
        displayCostBreakdown(data.costByType);
    }

    if (!data.countByType.empty()) {
        std::cout << "\n";
        displayServiceFrequency(data.countByType);
    }
}

void UIManager::displayCostBreakdown(const std::map<std::string, float>& costByType) {
    std::cout << "  COST BY SERVICE TYPE:\n";
    displayLine('-', 40);
    for (const auto& item : costByType) {
        std::cout << "  " << std::left << std::setw(25) << item.first
                  << std::right << std::setw(12) << formatCurrency(item.second) << "\n";
    }
}

void UIManager::displayServiceFrequency(const std::map<std::string, int>& countByType) {
    std::cout << "  SERVICE FREQUENCY:\n";
    displayLine('-', 40);
    for (const auto& item : countByType) {
        std::cout << "  " << std::left << std::setw(25) << item.first
                  << std::right << std::setw(10) << item.second << "\n";
    }
}

// Input prompts
void UIManager::promptVehicleDetails() {
    std::cout << "\n  Enter Vehicle Details:\n";
    displayLine('-', 40);
}

void UIManager::promptMaintenanceTypeDetails() {
    std::cout << "\n  Enter Maintenance Type Details:\n";
    displayLine('-', 40);
}

void UIManager::promptServiceDetails() {
    std::cout << "\n  Enter Service Details:\n";
    displayLine('-', 40);
}

void UIManager::promptMileageUpdate() {
    std::cout << "\n  Update Vehicle Mileage:\n";
    displayLine('-', 40);
}

void UIManager::promptDateRange() {
    std::cout << "\n  Enter Date Range:\n";
    displayLine('-', 40);
}

void UIManager::promptCostRange() {
    std::cout << "\n  Enter Cost Range:\n";
    displayLine('-', 40);
}

void UIManager::promptExportFilename() {
    std::cout << "\n  Enter export filename (e.g., report.csv): ";
}

// Confirmation prompts
bool UIManager::confirmAction(const std::string& action) {
    std::cout << "\n  Are you sure you want to " << action << "? (y/n): ";
    std::string input;
    std::getline(std::cin, input);
    return !input.empty() && (input[0] == 'y' || input[0] == 'Y');
}

bool UIManager::confirmDeletion(const std::string& itemType) {
    return confirmAction("delete this " + itemType);
}

bool UIManager::confirmRestoreBackup() {
    displayWarning("This will overwrite current data!");
    return confirmAction("restore from backup");
}

// Selection prompts
int UIManager::selectVehicle(const std::vector<Vehicle>& vehicles) {
    displayVehicleList(vehicles);
    std::cout << "\n  Select vehicle (0 to cancel): ";
    std::string input;
    std::getline(std::cin, input);
    try {
        return std::stoi(input);
    } catch (...) {
        return 0;
    }
}

int UIManager::selectMaintenanceType(const std::vector<MaintenanceType>& types) {
    displayMaintenanceTypeSelection(types);
    std::cout << "\n  Select maintenance type (0 to cancel): ";
    std::string input;
    std::getline(std::cin, input);
    try {
        return std::stoi(input);
    } catch (...) {
        return 0;
    }
}

int UIManager::selectSchedule(const std::vector<MaintenanceSchedule>& schedules) {
    displayScheduleList(schedules);
    std::cout << "\n  Select schedule (0 to cancel): ";
    std::string input;
    std::getline(std::cin, input);
    try {
        return std::stoi(input);
    } catch (...) {
        return 0;
    }
}

// Utility
std::string UIManager::formatCurrency(float amount) {
    std::ostringstream oss;
    oss << "$" << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

std::string UIManager::formatMileage(int mileage) {
    std::ostringstream oss;
    oss << mileage << " mi";
    return oss.str();
}

std::string UIManager::truncateString(const std::string& str, int maxLength) {
    if (static_cast<int>(str.length()) <= maxLength) {
        return str;
    }
    return str.substr(0, maxLength - 3) + "...";
}

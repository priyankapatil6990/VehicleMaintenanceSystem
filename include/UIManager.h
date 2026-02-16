#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <vector>
#include <string>
#include "Vehicle.h"
#include "MaintenanceType.h"
#include "MaintenanceSchedule.h"
#include "ServiceRecord.h"
#include "Reminder.h"
#include "ReportGenerator.h"

class UIManager {
private:
    static const int SCREEN_WIDTH = 80;
    static const char HORIZONTAL_LINE = '-';
    static const char VERTICAL_LINE = '|';

public:
    // Screen utilities
    static void clearScreen();
    static void pauseScreen();
    static void displayHeader(const std::string& title);
    static void displayFooter();
    static void displayLine(char character = '-', int length = SCREEN_WIDTH);
    static void displayCenteredText(const std::string& text);

    // Menu display
    static void displayMenuHeader(const std::string& menuName);
    static void displayMenuOptions(const std::vector<std::string>& options);
    static void displayMenuFooter();
    static void displayBreadcrumb(const std::vector<std::string>& path);
    static void displayBackOption();

    // Prompts and instructions
    static void displayPrompt(const std::string& message);
    static void displayInstruction(const std::string& instruction);
    static void displayHelp(const std::string& topic);
    static void displayFieldDescription(const std::string& field);
    static void displayExamples(const std::string& inputType);
    static void displayNavigationHelp();

    // Messages
    static void displaySuccess(const std::string& message);
    static void displayError(const std::string& message);
    static void displayWarning(const std::string& message);
    static void displayInfo(const std::string& message);
    static void displayConfirmation(const std::string& message);
    static void displayValidationError(const std::string& field, const std::string& reason);
    static void displayOperationError(const std::string& operation, const std::string& reason);
    static void displayErrorWithSuggestion(const std::string& error, const std::string& suggestion);

    // Vehicle display
    static void displayVehicle(const Vehicle& vehicle);
    static void displayVehicleList(const std::vector<Vehicle>& vehicles);
    static void displayVehicleTable(const std::vector<Vehicle>& vehicles);
    static void displayVehicleRow(const Vehicle& vehicle, int index);
    static void displayVehicleDetails(const Vehicle& vehicle);

    // Maintenance type display
    static void displayMaintenanceType(const MaintenanceType& type);
    static void displayMaintenanceTypeList(const std::vector<MaintenanceType>& types);
    static void displayMaintenanceTypeSelection(const std::vector<MaintenanceType>& types);

    // Schedule display
    static void displaySchedule(const MaintenanceSchedule& schedule);
    static void displayScheduleList(const std::vector<MaintenanceSchedule>& schedules);
    static void displayPendingMaintenance(const std::vector<MaintenanceSchedule>& schedules);
    static void displayScheduleConfirmation(const MaintenanceSchedule& schedule);

    // Service history display
    static void displayServiceRecord(const ServiceRecord& record);
    static void displayServiceHistory(const std::vector<ServiceRecord>& records);
    static void displayHistoryTable(const std::vector<ServiceRecord>& records);
    static void displayHistoryRow(const ServiceRecord& record);

    // Reminder display
    static void displayReminder(const Reminder& reminder);
    static void displayReminders(const std::vector<Reminder>& reminders);
    static void displayOverdueReminders(const std::vector<Reminder>& reminders);
    static void displayUpcomingReminders(const std::vector<Reminder>& reminders);
    static void displayReminderTable(const std::vector<Reminder>& reminders);
    static std::string formatPriority(Priority priority);

    // Report display
    static void displayReport(const ReportData& data);
    static void displayCostBreakdown(const std::map<std::string, float>& costByType);
    static void displayServiceFrequency(const std::map<std::string, int>& countByType);

    // Input prompts
    static void promptVehicleDetails();
    static void promptMaintenanceTypeDetails();
    static void promptServiceDetails();
    static void promptMileageUpdate();
    static void promptDateRange();
    static void promptCostRange();
    static void promptExportFilename();

    // Confirmation prompts
    static bool confirmAction(const std::string& action);
    static bool confirmDeletion(const std::string& itemType);
    static bool confirmRestoreBackup();

    // Selection prompts
    static int selectVehicle(const std::vector<Vehicle>& vehicles);
    static int selectMaintenanceType(const std::vector<MaintenanceType>& types);
    static int selectSchedule(const std::vector<MaintenanceSchedule>& schedules);

    // Utility
    static std::string formatCurrency(float amount);
    static std::string formatMileage(int mileage);
    static std::string truncateString(const std::string& str, int maxLength);
};

#endif // UIMANAGER_H

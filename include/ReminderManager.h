#ifndef REMINDERMANAGER_H
#define REMINDERMANAGER_H

#include <vector>
#include "Reminder.h"
#include "MaintenanceManager.h"
#include "VehicleManager.h"

class ReminderManager {
private:
    std::vector<Reminder> reminders;

    static const int DEFAULT_DAYS_THRESHOLD = 7;
    static const int DEFAULT_MILES_THRESHOLD = 500;

public:
    // Constructor
    ReminderManager();

    // Main operations
    void checkAllReminders(MaintenanceManager& maintenanceManager,
                           VehicleManager& vehicleManager);

    std::vector<Reminder> generateReminders(const std::vector<MaintenanceSchedule>& schedules,
                                            VehicleManager& vehicleManager,
                                            MaintenanceManager& maintenanceManager);

    // Filtering
    std::vector<Reminder> checkUpcoming(const Date& currentDate, int daysThreshold = DEFAULT_DAYS_THRESHOLD);
    std::vector<Reminder> checkUpcomingByMileage(int milesThreshold = DEFAULT_MILES_THRESHOLD);
    std::vector<Reminder> checkOverdue(const Date& currentDate);
    std::vector<Reminder> checkOverdueByMileage();
    std::vector<Reminder> categorizeReminders() const;

    // Retrieval
    std::vector<Reminder> getAllReminders() const;
    std::vector<Reminder> getOverdueReminders() const;
    std::vector<Reminder> getUpcomingReminders() const;
    std::vector<Reminder> getRemindersByVehicle(int vehicleId) const;
    std::vector<Reminder> getRemindersByPriority(Priority priority) const;
    int getReminderCount() const;
    int getOverdueCount() const;
    int getUpcomingCount() const;

    // Priority
    void prioritizeReminders();
    static Priority calculatePriority(int daysUntilDue, int milesUntilDue);

    // Sorting
    std::vector<Reminder> sortByPriority(std::vector<Reminder> reminderList) const;
    std::vector<Reminder> sortByDueDate(std::vector<Reminder> reminderList) const;

    // Clear
    void clear();
};

#endif // REMINDERMANAGER_H

#include "ReminderManager.h"
#include "DateCalculator.h"
#include <algorithm>

// Constructor
ReminderManager::ReminderManager() {}

// Main operations
void ReminderManager::checkAllReminders(MaintenanceManager& maintenanceManager,
                                         VehicleManager& vehicleManager) {
    reminders.clear();

    std::vector<MaintenanceSchedule> pendingSchedules = maintenanceManager.getPendingSchedules();
    reminders = generateReminders(pendingSchedules, vehicleManager, maintenanceManager);

    prioritizeReminders();
}

std::vector<Reminder> ReminderManager::generateReminders(
    const std::vector<MaintenanceSchedule>& schedules,
    VehicleManager& vehicleManager,
    MaintenanceManager& maintenanceManager) {

    std::vector<Reminder> result;
    Date currentDate = Date::getCurrentDate();

    for (const auto& schedule : schedules) {
        if (schedule.getStatus() == Status::COMPLETED) continue;

        const Vehicle* vehicle = vehicleManager.getVehicle(schedule.getVehicleId());
        const MaintenanceType* type = maintenanceManager.getMaintenanceType(schedule.getMaintenanceTypeId());

        if (vehicle == nullptr || type == nullptr) continue;

        int currentMileage = vehicle->getCurrentMileage();

        // Check if overdue or upcoming
        bool isOverdue = schedule.isOverdue(currentDate, currentMileage);
        bool isUpcoming = schedule.isUpcoming(currentDate, currentMileage,
                                              DEFAULT_DAYS_THRESHOLD, DEFAULT_MILES_THRESHOLD);

        if (isOverdue || isUpcoming) {
            Reminder reminder(schedule, *vehicle, *type, currentDate, currentMileage);
            result.push_back(reminder);
        }
    }

    return result;
}

// Filtering
std::vector<Reminder> ReminderManager::checkUpcoming(const Date& currentDate, int daysThreshold) {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        int days = reminder.getDaysUntilDue();
        if (days >= 0 && days <= daysThreshold) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::checkUpcomingByMileage(int milesThreshold) {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        int miles = reminder.getMilesUntilDue();
        if (miles >= 0 && miles <= milesThreshold) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::checkOverdue(const Date& currentDate) {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (reminder.getDaysUntilDue() < 0) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::checkOverdueByMileage() {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (reminder.getMilesUntilDue() < 0) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::categorizeReminders() const {
    return reminders;  // Already categorized with priority
}

// Retrieval
std::vector<Reminder> ReminderManager::getAllReminders() const {
    return reminders;
}

std::vector<Reminder> ReminderManager::getOverdueReminders() const {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (reminder.isOverdue()) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::getUpcomingReminders() const {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (!reminder.isOverdue()) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::getRemindersByVehicle(int vehicleId) const {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (reminder.getVehicleId() == vehicleId) {
            result.push_back(reminder);
        }
    }
    return result;
}

std::vector<Reminder> ReminderManager::getRemindersByPriority(Priority priority) const {
    std::vector<Reminder> result;
    for (const auto& reminder : reminders) {
        if (reminder.getPriority() == priority) {
            result.push_back(reminder);
        }
    }
    return result;
}

int ReminderManager::getReminderCount() const {
    return static_cast<int>(reminders.size());
}

int ReminderManager::getOverdueCount() const {
    int count = 0;
    for (const auto& reminder : reminders) {
        if (reminder.isOverdue()) {
            count++;
        }
    }
    return count;
}

int ReminderManager::getUpcomingCount() const {
    int count = 0;
    for (const auto& reminder : reminders) {
        if (!reminder.isOverdue()) {
            count++;
        }
    }
    return count;
}

// Priority
void ReminderManager::prioritizeReminders() {
    // Sort by priority (CRITICAL first)
    std::sort(reminders.begin(), reminders.end(),
        [](const Reminder& a, const Reminder& b) {
            return static_cast<int>(a.getPriority()) < static_cast<int>(b.getPriority());
        });
}

Priority ReminderManager::calculatePriority(int daysUntilDue, int milesUntilDue) {
    // CRITICAL: Overdue by >30 days OR >1000 miles
    if (daysUntilDue < -30 || milesUntilDue < -1000) {
        return Priority::CRITICAL;
    }

    // HIGH: Overdue
    if (daysUntilDue < 0 || milesUntilDue < 0) {
        return Priority::HIGH;
    }

    // MEDIUM: Due within 3 days OR 200 miles
    if (daysUntilDue <= 3 || milesUntilDue <= 200) {
        return Priority::MEDIUM;
    }

    // LOW: Due within 7 days OR 500 miles
    return Priority::LOW;
}

// Sorting
std::vector<Reminder> ReminderManager::sortByPriority(std::vector<Reminder> reminderList) const {
    std::sort(reminderList.begin(), reminderList.end(),
        [](const Reminder& a, const Reminder& b) {
            return static_cast<int>(a.getPriority()) < static_cast<int>(b.getPriority());
        });
    return reminderList;
}

std::vector<Reminder> ReminderManager::sortByDueDate(std::vector<Reminder> reminderList) const {
    std::sort(reminderList.begin(), reminderList.end(),
        [](const Reminder& a, const Reminder& b) {
            return a.getDueDate() < b.getDueDate();
        });
    return reminderList;
}

// Clear
void ReminderManager::clear() {
    reminders.clear();
}

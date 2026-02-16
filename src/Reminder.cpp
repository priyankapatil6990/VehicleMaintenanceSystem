#include "Reminder.h"
#include <sstream>
#include <iomanip>
#include <cmath>

// Constructors
Reminder::Reminder()
    : scheduleId(0), vehicleId(0), vehicleInfo(""),
      maintenanceTypeId(0), maintenanceTypeName(""),
      dueDate(), dueMileage(0), daysUntilDue(0),
      milesUntilDue(0), priority(Priority::LOW) {}

Reminder::Reminder(const MaintenanceSchedule& schedule, const Vehicle& vehicle,
                   const MaintenanceType& type, const Date& currentDate,
                   int currentMileage)
    : scheduleId(schedule.getScheduleId()),
      vehicleId(vehicle.getVehicleId()),
      vehicleInfo(vehicle.getDisplayInfo()),
      maintenanceTypeId(type.getTypeId()),
      maintenanceTypeName(type.getName()),
      dueDate(schedule.getDueDate()),
      dueMileage(schedule.getDueMileage()) {

    // Calculate days until due (negative if overdue)
    daysUntilDue = currentDate.daysBetween(dueDate);

    // Calculate miles until due (negative if overdue)
    milesUntilDue = dueMileage - currentMileage;

    // Calculate priority based on urgency
    calculatePriority();
}

// Getters
int Reminder::getScheduleId() const { return scheduleId; }
int Reminder::getVehicleId() const { return vehicleId; }
std::string Reminder::getVehicleIdentification() const { return vehicleInfo; }
int Reminder::getMaintenanceTypeId() const { return maintenanceTypeId; }
std::string Reminder::getMaintenanceTypeName() const { return maintenanceTypeName; }
Date Reminder::getDueDate() const { return dueDate; }
int Reminder::getDueMileage() const { return dueMileage; }
int Reminder::getDaysUntilDue() const { return daysUntilDue; }
int Reminder::getMilesUntilDue() const { return milesUntilDue; }
Priority Reminder::getPriority() const { return priority; }

// Operations
bool Reminder::isOverdue() const {
    return daysUntilDue < 0 || milesUntilDue < 0;
}

void Reminder::calculatePriority() {
    // CRITICAL: Overdue by >30 days OR >1000 miles
    if (daysUntilDue < -30 || milesUntilDue < -1000) {
        priority = Priority::CRITICAL;
        return;
    }

    // HIGH: Overdue by 1-30 days OR 1-1000 miles
    if (daysUntilDue < 0 || milesUntilDue < 0) {
        priority = Priority::HIGH;
        return;
    }

    // MEDIUM: Due within 3 days OR 200 miles
    if (daysUntilDue <= 3 || milesUntilDue <= 200) {
        priority = Priority::MEDIUM;
        return;
    }

    // LOW: Due within 7 days OR 500 miles
    priority = Priority::LOW;
}

// Display
std::string Reminder::toString() const {
    std::ostringstream oss;
    oss << "Schedule ID: " << scheduleId << "\n"
        << "Vehicle: " << vehicleInfo << "\n"
        << "Service: " << maintenanceTypeName << "\n"
        << "Due Date: " << dueDate.toString() << "\n"
        << "Due Mileage: " << dueMileage << " miles\n"
        << "Days Until Due: " << daysUntilDue << "\n"
        << "Miles Until Due: " << milesUntilDue << "\n"
        << "Priority: " << priorityToString(priority);
    return oss.str();
}

std::string Reminder::getDisplayInfo() const {
    std::ostringstream oss;
    oss << vehicleInfo << " - " << maintenanceTypeName << " ["
        << priorityToString(priority) << "]";

    if (isOverdue()) {
        oss << " OVERDUE by ";
        if (daysUntilDue < 0) {
            oss << std::abs(daysUntilDue) << " days";
        }
        if (daysUntilDue < 0 && milesUntilDue < 0) {
            oss << " / ";
        }
        if (milesUntilDue < 0) {
            oss << std::abs(milesUntilDue) << " miles";
        }
    } else {
        oss << " Due in " << daysUntilDue << " days / " << milesUntilDue << " miles";
    }

    return oss.str();
}

std::string Reminder::getPriorityDisplay() const {
    switch (priority) {
        case Priority::CRITICAL:
            return "[!!!] CRITICAL";
        case Priority::HIGH:
            return "[!!] HIGH";
        case Priority::MEDIUM:
            return "[!] MEDIUM";
        case Priority::LOW:
            return "[ ] LOW";
        default:
            return "[ ] UNKNOWN";
    }
}

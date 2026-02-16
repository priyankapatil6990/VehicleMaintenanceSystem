#ifndef REMINDER_H
#define REMINDER_H

#include <string>
#include "Enums.h"
#include "MaintenanceSchedule.h"
#include "Vehicle.h"
#include "MaintenanceType.h"

class Reminder {
private:
    int scheduleId;
    int vehicleId;
    std::string vehicleInfo;
    int maintenanceTypeId;
    std::string maintenanceTypeName;
    Date dueDate;
    int dueMileage;
    int daysUntilDue;       // Negative if overdue
    int milesUntilDue;      // Negative if overdue
    Priority priority;

public:
    // Constructors
    Reminder();
    Reminder(const MaintenanceSchedule& schedule, const Vehicle& vehicle,
             const MaintenanceType& type, const Date& currentDate, int currentMileage);

    // Getters
    int getScheduleId() const;
    int getVehicleId() const;
    std::string getVehicleIdentification() const;
    int getMaintenanceTypeId() const;
    std::string getMaintenanceTypeName() const;
    Date getDueDate() const;
    int getDueMileage() const;
    int getDaysUntilDue() const;
    int getMilesUntilDue() const;
    Priority getPriority() const;

    // Operations
    bool isOverdue() const;
    void calculatePriority();

    // Display
    std::string toString() const;
    std::string getDisplayInfo() const;
    std::string getPriorityDisplay() const;
};

#endif // REMINDER_H

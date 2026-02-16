#ifndef MAINTENANCESCHEDULE_H
#define MAINTENANCESCHEDULE_H

#include <string>
#include "Date.h"
#include "Enums.h"

class MaintenanceSchedule {
private:
    int scheduleId;
    int vehicleId;
    int maintenanceTypeId;
    Date dueDate;
    int dueMileage;
    Status status;
    float estimatedCost;

public:
    // Constructors
    MaintenanceSchedule();
    MaintenanceSchedule(int scheduleId, int vehicleId, int maintenanceTypeId,
                        const Date& dueDate, int dueMileage, float estimatedCost);

    // Getters
    int getScheduleId() const;
    int getVehicleId() const;
    int getMaintenanceTypeId() const;
    Date getDueDate() const;
    int getDueMileage() const;
    Status getStatus() const;
    float getEstimatedCost() const;

    // Setters
    void setScheduleId(int id);
    void setVehicleId(int id);
    void setMaintenanceTypeId(int id);
    void setDueDate(const Date& date);
    void setDueMileage(int mileage);
    void setStatus(Status status);
    void setEstimatedCost(float cost);

    // Operations
    void updateStatus(Status newStatus);
    bool isOverdue(const Date& currentDate, int currentMileage) const;
    bool isUpcoming(const Date& currentDate, int currentMileage, int daysThreshold, int milesThreshold) const;

    // Validation
    bool isValid() const;

    // Display
    std::string toString() const;
    std::string getDisplayInfo() const;

    // Serialization
    std::string toFileString() const;
    static MaintenanceSchedule fromFileString(const std::string& data);
};

#endif // MAINTENANCESCHEDULE_H

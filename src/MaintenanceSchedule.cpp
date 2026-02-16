#include "MaintenanceSchedule.h"
#include <sstream>
#include <iomanip>

// Constructors
MaintenanceSchedule::MaintenanceSchedule()
    : scheduleId(0), vehicleId(0), maintenanceTypeId(0),
      dueDate(), dueMileage(0), status(Status::PENDING), estimatedCost(0.0f) {}

MaintenanceSchedule::MaintenanceSchedule(int scheduleId, int vehicleId,
                                         int maintenanceTypeId,
                                         const Date& dueDate, int dueMileage,
                                         float estimatedCost)
    : scheduleId(scheduleId), vehicleId(vehicleId),
      maintenanceTypeId(maintenanceTypeId), dueDate(dueDate),
      dueMileage(dueMileage), status(Status::PENDING),
      estimatedCost(estimatedCost) {}

// Getters
int MaintenanceSchedule::getScheduleId() const { return scheduleId; }
int MaintenanceSchedule::getVehicleId() const { return vehicleId; }
int MaintenanceSchedule::getMaintenanceTypeId() const { return maintenanceTypeId; }
Date MaintenanceSchedule::getDueDate() const { return dueDate; }
int MaintenanceSchedule::getDueMileage() const { return dueMileage; }
Status MaintenanceSchedule::getStatus() const { return status; }
float MaintenanceSchedule::getEstimatedCost() const { return estimatedCost; }

// Setters
void MaintenanceSchedule::setScheduleId(int id) { scheduleId = id; }
void MaintenanceSchedule::setVehicleId(int id) { vehicleId = id; }
void MaintenanceSchedule::setMaintenanceTypeId(int id) { maintenanceTypeId = id; }
void MaintenanceSchedule::setDueDate(const Date& date) { dueDate = date; }
void MaintenanceSchedule::setDueMileage(int mileage) { dueMileage = mileage; }
void MaintenanceSchedule::setStatus(Status s) { status = s; }
void MaintenanceSchedule::setEstimatedCost(float cost) { estimatedCost = cost; }

// Operations
void MaintenanceSchedule::updateStatus(Status newStatus) {
    status = newStatus;
}

bool MaintenanceSchedule::isOverdue(const Date& currentDate, int currentMileage) const {
    if (status == Status::COMPLETED) return false;
    return currentDate > dueDate || currentMileage > dueMileage;
}

bool MaintenanceSchedule::isUpcoming(const Date& currentDate, int currentMileage,
                                     int daysThreshold, int milesThreshold) const {
    if (status == Status::COMPLETED) return false;
    if (isOverdue(currentDate, currentMileage)) return false;

    int daysUntilDue = currentDate.daysBetween(dueDate);
    int milesUntilDue = dueMileage - currentMileage;

    return (daysUntilDue <= daysThreshold && daysUntilDue >= 0) ||
           (milesUntilDue <= milesThreshold && milesUntilDue >= 0);
}

// Validation
bool MaintenanceSchedule::isValid() const {
    if (vehicleId <= 0) return false;
    if (maintenanceTypeId <= 0) return false;
    if (!dueDate.isValid()) return false;
    if (dueMileage < 0) return false;
    return true;
}

// Display
std::string MaintenanceSchedule::toString() const {
    std::ostringstream oss;
    oss << "Schedule ID: " << scheduleId << "\n"
        << "Vehicle ID: " << vehicleId << "\n"
        << "Maintenance Type ID: " << maintenanceTypeId << "\n"
        << "Due Date: " << dueDate.toString() << "\n"
        << "Due Mileage: " << dueMileage << " miles\n"
        << "Status: " << statusToString(status) << "\n"
        << "Estimated Cost: $" << std::fixed << std::setprecision(2) << estimatedCost;
    return oss.str();
}

std::string MaintenanceSchedule::getDisplayInfo() const {
    std::ostringstream oss;
    oss << "[" << scheduleId << "] Due: " << dueDate.toString()
        << " / " << dueMileage << " mi - " << statusToString(status);
    return oss.str();
}

// Serialization
std::string MaintenanceSchedule::toFileString() const {
    std::ostringstream oss;
    oss << scheduleId << "|"
        << vehicleId << "|"
        << maintenanceTypeId << "|"
        << dueDate.toFileString() << "|"
        << dueMileage << "|"
        << statusToString(status) << "|"
        << std::fixed << std::setprecision(2) << estimatedCost;
    return oss.str();
}

MaintenanceSchedule MaintenanceSchedule::fromFileString(const std::string& data) {
    MaintenanceSchedule schedule;
    std::istringstream iss(data);
    std::string token;

    if (std::getline(iss, token, '|')) {
        schedule.scheduleId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        schedule.vehicleId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        schedule.maintenanceTypeId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        int y = std::stoi(token.substr(0, 4));
        int m = std::stoi(token.substr(5, 2));
        int d = std::stoi(token.substr(8, 2));
        schedule.dueDate = Date(d, m, y);
    }
    if (std::getline(iss, token, '|')) {
        schedule.dueMileage = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        schedule.status = stringToStatus(token);
    }
    if (std::getline(iss, token, '|')) {
        schedule.estimatedCost = std::stof(token);
    }

    return schedule;
}

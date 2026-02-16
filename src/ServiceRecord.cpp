#include "ServiceRecord.h"
#include <sstream>
#include <iomanip>

// Constructors
ServiceRecord::ServiceRecord()
    : recordId(0), vehicleId(0), maintenanceTypeId(0),
      serviceDate(), serviceMileage(0), serviceProvider(""),
      actualCost(0.0f), notes("") {}

ServiceRecord::ServiceRecord(int recordId, int vehicleId, int maintenanceTypeId,
                             const Date& serviceDate, int serviceMileage,
                             const std::string& serviceProvider, float actualCost,
                             const std::string& notes)
    : recordId(recordId), vehicleId(vehicleId), maintenanceTypeId(maintenanceTypeId),
      serviceDate(serviceDate), serviceMileage(serviceMileage),
      serviceProvider(serviceProvider), actualCost(actualCost), notes(notes) {}

// Getters
int ServiceRecord::getRecordId() const { return recordId; }
int ServiceRecord::getVehicleId() const { return vehicleId; }
int ServiceRecord::getMaintenanceTypeId() const { return maintenanceTypeId; }
Date ServiceRecord::getServiceDate() const { return serviceDate; }
int ServiceRecord::getServiceMileage() const { return serviceMileage; }
std::string ServiceRecord::getServiceProvider() const { return serviceProvider; }
float ServiceRecord::getActualCost() const { return actualCost; }
std::string ServiceRecord::getNotes() const { return notes; }

// Setters
void ServiceRecord::setRecordId(int id) { recordId = id; }
void ServiceRecord::setVehicleId(int id) { vehicleId = id; }
void ServiceRecord::setMaintenanceTypeId(int id) { maintenanceTypeId = id; }
void ServiceRecord::setServiceDate(const Date& date) { serviceDate = date; }
void ServiceRecord::setServiceMileage(int mileage) { serviceMileage = mileage; }
void ServiceRecord::setServiceProvider(const std::string& provider) { serviceProvider = provider; }
void ServiceRecord::setActualCost(float cost) { actualCost = cost; }
void ServiceRecord::setNotes(const std::string& n) { notes = n; }

// Validation
bool ServiceRecord::isValid() const {
    if (vehicleId <= 0) return false;
    if (maintenanceTypeId <= 0) return false;
    if (!serviceDate.isValid()) return false;
    if (serviceMileage < 0) return false;
    if (actualCost < 0) return false;
    return true;
}

// Display
std::string ServiceRecord::toString() const {
    std::ostringstream oss;
    oss << "Record ID: " << recordId << "\n"
        << "Vehicle ID: " << vehicleId << "\n"
        << "Maintenance Type ID: " << maintenanceTypeId << "\n"
        << "Service Date: " << serviceDate.toString() << "\n"
        << "Service Mileage: " << serviceMileage << " miles\n"
        << "Service Provider: " << serviceProvider << "\n"
        << "Actual Cost: $" << std::fixed << std::setprecision(2) << actualCost << "\n"
        << "Notes: " << notes;
    return oss.str();
}

std::string ServiceRecord::getFormattedRecord() const {
    std::ostringstream oss;
    oss << serviceDate.toString() << " | "
        << std::setw(10) << serviceMileage << " mi | "
        << "$" << std::fixed << std::setprecision(2) << std::setw(8) << actualCost << " | "
        << serviceProvider;
    return oss.str();
}

std::string ServiceRecord::getDisplayInfo() const {
    std::ostringstream oss;
    oss << "[" << recordId << "] " << serviceDate.toString()
        << " at " << serviceMileage << " mi - $"
        << std::fixed << std::setprecision(2) << actualCost;
    return oss.str();
}

// Serialization
std::string ServiceRecord::toFileString() const {
    std::ostringstream oss;
    // Replace | in notes with a safe character
    std::string safeNotes = notes;
    for (char& c : safeNotes) {
        if (c == '|') c = ';';
        if (c == '\n') c = ' ';
    }

    oss << recordId << "|"
        << vehicleId << "|"
        << maintenanceTypeId << "|"
        << serviceDate.toFileString() << "|"
        << serviceMileage << "|"
        << serviceProvider << "|"
        << std::fixed << std::setprecision(2) << actualCost << "|"
        << safeNotes;
    return oss.str();
}

ServiceRecord ServiceRecord::fromFileString(const std::string& data) {
    ServiceRecord record;
    std::istringstream iss(data);
    std::string token;

    if (std::getline(iss, token, '|')) {
        record.recordId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        record.vehicleId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        record.maintenanceTypeId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        int y = std::stoi(token.substr(0, 4));
        int m = std::stoi(token.substr(5, 2));
        int d = std::stoi(token.substr(8, 2));
        record.serviceDate = Date(d, m, y);
    }
    if (std::getline(iss, token, '|')) {
        record.serviceMileage = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        record.serviceProvider = token;
    }
    if (std::getline(iss, token, '|')) {
        record.actualCost = std::stof(token);
    }
    if (std::getline(iss, token, '|')) {
        record.notes = token;
    }

    return record;
}

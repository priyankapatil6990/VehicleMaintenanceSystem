#include "MaintenanceType.h"
#include <sstream>
#include <iomanip>

// Constructors
MaintenanceType::MaintenanceType()
    : typeId(0), name(""), description(""), mileageInterval(0),
      timeInterval(0), estimatedCost(0.0f) {}

MaintenanceType::MaintenanceType(int id, const std::string& name,
                                 const std::string& description,
                                 int mileageInterval, int timeInterval,
                                 float estimatedCost)
    : typeId(id), name(name), description(description),
      mileageInterval(mileageInterval), timeInterval(timeInterval),
      estimatedCost(estimatedCost) {}

// Static factory methods for predefined types
MaintenanceType MaintenanceType::createOilChange() {
    return MaintenanceType(1, "Oil Change",
        "Replace engine oil and oil filter for optimal engine performance",
        5000, 90, 50.0f);
}

MaintenanceType MaintenanceType::createTireRotation() {
    return MaintenanceType(2, "Tire Rotation",
        "Rotate tires to ensure even wear and extend tire life",
        7500, 180, 30.0f);
}

MaintenanceType MaintenanceType::createBrakeInspection() {
    return MaintenanceType(3, "Brake Inspection",
        "Inspect brake pads, rotors, and brake fluid levels",
        15000, 365, 75.0f);
}

MaintenanceType MaintenanceType::createBatteryCheck() {
    return MaintenanceType(4, "Battery Check",
        "Test battery voltage and clean terminals",
        20000, 180, 25.0f);
}

MaintenanceType MaintenanceType::createAirFilterReplacement() {
    return MaintenanceType(5, "Air Filter Replacement",
        "Replace engine air filter for better fuel efficiency",
        15000, 365, 35.0f);
}

MaintenanceType MaintenanceType::createTransmissionService() {
    return MaintenanceType(6, "Transmission Service",
        "Change transmission fluid and filter",
        30000, 730, 150.0f);
}

MaintenanceType MaintenanceType::createCoolantFlush() {
    return MaintenanceType(7, "Coolant Flush",
        "Flush and replace engine coolant",
        30000, 730, 100.0f);
}

MaintenanceType MaintenanceType::createGeneralInspection() {
    return MaintenanceType(8, "General Inspection",
        "Comprehensive vehicle inspection including all major systems",
        10000, 365, 80.0f);
}

// Getters
int MaintenanceType::getTypeId() const { return typeId; }
std::string MaintenanceType::getName() const { return name; }
std::string MaintenanceType::getDescription() const { return description; }
int MaintenanceType::getMileageInterval() const { return mileageInterval; }
int MaintenanceType::getTimeInterval() const { return timeInterval; }
float MaintenanceType::getEstimatedCost() const { return estimatedCost; }

// Setters
void MaintenanceType::setTypeId(int id) { typeId = id; }
void MaintenanceType::setName(const std::string& n) { name = n; }
void MaintenanceType::setDescription(const std::string& d) { description = d; }
void MaintenanceType::setMileageInterval(int m) { mileageInterval = m; }
void MaintenanceType::setTimeInterval(int t) { timeInterval = t; }
void MaintenanceType::setEstimatedCost(float c) { estimatedCost = c; }

// Validation
bool MaintenanceType::isValid() const {
    if (name.empty()) return false;
    if (mileageInterval <= 0 && timeInterval <= 0) return false;
    if (estimatedCost < 0) return false;
    return true;
}

// Display
std::string MaintenanceType::toString() const {
    std::ostringstream oss;
    oss << "Type ID: " << typeId << "\n"
        << "Name: " << name << "\n"
        << "Description: " << description << "\n"
        << "Mileage Interval: " << mileageInterval << " miles\n"
        << "Time Interval: " << timeInterval << " days\n"
        << "Estimated Cost: $" << std::fixed << std::setprecision(2) << estimatedCost;
    return oss.str();
}

std::string MaintenanceType::getDisplayInfo() const {
    std::ostringstream oss;
    oss << name << " (Every " << mileageInterval << " mi / "
        << timeInterval << " days) - $" << std::fixed << std::setprecision(2) << estimatedCost;
    return oss.str();
}

// Serialization
std::string MaintenanceType::toFileString() const {
    std::ostringstream oss;
    oss << typeId << "|"
        << name << "|"
        << description << "|"
        << mileageInterval << "|"
        << timeInterval << "|"
        << std::fixed << std::setprecision(2) << estimatedCost;
    return oss.str();
}

MaintenanceType MaintenanceType::fromFileString(const std::string& data) {
    MaintenanceType type;
    std::istringstream iss(data);
    std::string token;

    if (std::getline(iss, token, '|')) {
        type.typeId = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        type.name = token;
    }
    if (std::getline(iss, token, '|')) {
        type.description = token;
    }
    if (std::getline(iss, token, '|')) {
        type.mileageInterval = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        type.timeInterval = std::stoi(token);
    }
    if (std::getline(iss, token, '|')) {
        type.estimatedCost = std::stof(token);
    }

    return type;
}

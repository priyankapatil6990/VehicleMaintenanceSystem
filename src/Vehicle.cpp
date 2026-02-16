#include "Vehicle.h"
#include <sstream>
#include <iomanip>

// Constructors
Vehicle::Vehicle()
    : vehicleId(0), make(""), model(""), year(0), vin(""),
      purchaseDate(), currentMileage(0) {}

Vehicle::Vehicle(const std::string& make, const std::string& model,
                 int year, const std::string& vin)
    : vehicleId(0), make(make), model(model), year(year), vin(vin),
      purchaseDate(), currentMileage(0) {}

Vehicle::Vehicle(int id, const std::string& make, const std::string& model,
                 int year, const std::string& vin, const Date& purchaseDate,
                 int mileage)
    : vehicleId(id), make(make), model(model), year(year), vin(vin),
      purchaseDate(purchaseDate), currentMileage(mileage) {}

// Getters
int Vehicle::getVehicleId() const { return vehicleId; }
std::string Vehicle::getMake() const { return make; }
std::string Vehicle::getModel() const { return model; }
int Vehicle::getYear() const { return year; }
std::string Vehicle::getVIN() const { return vin; }
Date Vehicle::getPurchaseDate() const { return purchaseDate; }
int Vehicle::getCurrentMileage() const { return currentMileage; }

// Setters
void Vehicle::setVehicleId(int id) { vehicleId = id; }
void Vehicle::setMake(const std::string& m) { make = m; }
void Vehicle::setModel(const std::string& m) { model = m; }
void Vehicle::setYear(int y) { year = y; }
void Vehicle::setVIN(const std::string& v) { vin = v; }
void Vehicle::setPurchaseDate(const Date& d) { purchaseDate = d; }
void Vehicle::setCurrentMileage(int m) { currentMileage = m; }

// Operations
void Vehicle::updateMileage(int newMileage) {
    if (newMileage >= currentMileage) {
        currentMileage = newMileage;
    }
}

std::string Vehicle::getDisplayInfo() const {
    std::ostringstream oss;
    oss << year << " " << make << " " << model;
    return oss.str();
}

std::string Vehicle::getShortInfo() const {
    std::ostringstream oss;
    oss << "[" << vehicleId << "] " << year << " " << make << " " << model;
    return oss.str();
}

// Validation
bool Vehicle::isValid() const {
    if (make.empty() || model.empty()) return false;
    if (year < 1900 || year > 2030) return false;
    if (vin.length() != 17) return false;
    if (currentMileage < 0) return false;
    return true;
}

// Serialization
std::string Vehicle::toString() const {
    std::ostringstream oss;
    oss << "Vehicle ID: " << vehicleId << "\n"
        << "Make: " << make << "\n"
        << "Model: " << model << "\n"
        << "Year: " << year << "\n"
        << "VIN: " << vin << "\n"
        << "Purchase Date: " << purchaseDate.toString() << "\n"
        << "Current Mileage: " << currentMileage << " miles";
    return oss.str();
}

std::string Vehicle::toFileString() const {
    std::ostringstream oss;
    oss << vehicleId << "|"
        << make << "|"
        << model << "|"
        << year << "|"
        << vin << "|"
        << purchaseDate.toFileString() << "|"
        << currentMileage;
    return oss.str();
}

Vehicle Vehicle::fromFileString(const std::string& data) {
    Vehicle v;
    std::istringstream iss(data);
    std::string token;

    // Parse vehicleId
    if (std::getline(iss, token, '|')) {
        v.vehicleId = std::stoi(token);
    }
    // Parse make
    if (std::getline(iss, token, '|')) {
        v.make = token;
    }
    // Parse model
    if (std::getline(iss, token, '|')) {
        v.model = token;
    }
    // Parse year
    if (std::getline(iss, token, '|')) {
        v.year = std::stoi(token);
    }
    // Parse vin
    if (std::getline(iss, token, '|')) {
        v.vin = token;
    }
    // Parse purchase date (YYYY-MM-DD format)
    if (std::getline(iss, token, '|')) {
        int y = std::stoi(token.substr(0, 4));
        int m = std::stoi(token.substr(5, 2));
        int d = std::stoi(token.substr(8, 2));
        v.purchaseDate = Date(d, m, y);
    }
    // Parse mileage
    if (std::getline(iss, token, '|')) {
        v.currentMileage = std::stoi(token);
    }

    return v;
}

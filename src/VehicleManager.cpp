#include "VehicleManager.h"
#include <algorithm>

// Constructor
VehicleManager::VehicleManager() : nextVehicleId(1) {}

// Helper method
void VehicleManager::rebuildIndexes() {
    vehicleIdToIndex.clear();
    vinIndex.clear();

    for (size_t i = 0; i < vehicles.size(); i++) {
        vehicleIdToIndex[vehicles[i].getVehicleId()] = static_cast<int>(i);
        vinIndex[vehicles[i].getVIN()] = vehicles[i].getVehicleId();

        // Update next ID if necessary
        if (vehicles[i].getVehicleId() >= nextVehicleId) {
            nextVehicleId = vehicles[i].getVehicleId() + 1;
        }
    }
}

// CRUD Operations
bool VehicleManager::addVehicle(Vehicle& vehicle) {
    // Check for duplicate VIN
    if (vinExists(vehicle.getVIN())) {
        return false;
    }

    // Generate ID if not set
    if (vehicle.getVehicleId() == 0) {
        vehicle.setVehicleId(generateVehicleId());
    }

    vehicles.push_back(vehicle);
    rebuildIndexes();
    return true;
}

bool VehicleManager::updateVehicle(int vehicleId, const Vehicle& vehicle) {
    auto it = vehicleIdToIndex.find(vehicleId);
    if (it == vehicleIdToIndex.end()) {
        return false;
    }

    int index = it->second;

    // If VIN is changing, check for duplicates
    if (vehicles[index].getVIN() != vehicle.getVIN()) {
        if (vinExists(vehicle.getVIN())) {
            return false;
        }
    }

    vehicles[index] = vehicle;
    vehicles[index].setVehicleId(vehicleId);  // Preserve original ID
    rebuildIndexes();
    return true;
}

bool VehicleManager::deleteVehicle(int vehicleId) {
    auto it = vehicleIdToIndex.find(vehicleId);
    if (it == vehicleIdToIndex.end()) {
        return false;
    }

    int index = it->second;
    vehicles.erase(vehicles.begin() + index);
    rebuildIndexes();
    return true;
}

// Retrieval
Vehicle* VehicleManager::getVehicle(int vehicleId) {
    auto it = vehicleIdToIndex.find(vehicleId);
    if (it == vehicleIdToIndex.end()) {
        return nullptr;
    }
    return &vehicles[it->second];
}

const Vehicle* VehicleManager::getVehicle(int vehicleId) const {
    auto it = vehicleIdToIndex.find(vehicleId);
    if (it == vehicleIdToIndex.end()) {
        return nullptr;
    }
    return &vehicles[it->second];
}

std::vector<Vehicle> VehicleManager::getAllVehicles() const {
    return vehicles;
}

int VehicleManager::getVehicleCount() const {
    return static_cast<int>(vehicles.size());
}

// Search
Vehicle* VehicleManager::findByVIN(const std::string& vin) {
    auto it = vinIndex.find(vin);
    if (it == vinIndex.end()) {
        return nullptr;
    }
    return getVehicle(it->second);
}

std::vector<Vehicle> VehicleManager::findByMakeModel(const std::string& make, const std::string& model) {
    std::vector<Vehicle> result;
    for (const auto& vehicle : vehicles) {
        bool makeMatch = make.empty() || vehicle.getMake() == make;
        bool modelMatch = model.empty() || vehicle.getModel() == model;
        if (makeMatch && modelMatch) {
            result.push_back(vehicle);
        }
    }
    return result;
}

std::vector<Vehicle> VehicleManager::findByYear(int year) {
    std::vector<Vehicle> result;
    for (const auto& vehicle : vehicles) {
        if (vehicle.getYear() == year) {
            result.push_back(vehicle);
        }
    }
    return result;
}

// Validation
bool VehicleManager::vehicleExists(int vehicleId) const {
    return vehicleIdToIndex.find(vehicleId) != vehicleIdToIndex.end();
}

bool VehicleManager::vinExists(const std::string& vin) const {
    return vinIndex.find(vin) != vinIndex.end();
}

// Mileage operations
bool VehicleManager::updateMileage(int vehicleId, int newMileage) {
    Vehicle* vehicle = getVehicle(vehicleId);
    if (vehicle == nullptr) {
        return false;
    }

    if (newMileage < vehicle->getCurrentMileage()) {
        return false;  // Mileage cannot decrease
    }

    vehicle->updateMileage(newMileage);
    return true;
}

// ID generation
int VehicleManager::generateVehicleId() {
    return nextVehicleId++;
}

// Data management
void VehicleManager::setVehicles(const std::vector<Vehicle>& vehicleList) {
    vehicles = vehicleList;
    rebuildIndexes();
}

void VehicleManager::clear() {
    vehicles.clear();
    vehicleIdToIndex.clear();
    vinIndex.clear();
    nextVehicleId = 1;
}

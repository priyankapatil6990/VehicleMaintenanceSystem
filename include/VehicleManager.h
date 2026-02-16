#ifndef VEHICLEMANAGER_H
#define VEHICLEMANAGER_H

#include <vector>
#include <map>
#include <string>
#include "Vehicle.h"

class VehicleManager {
private:
    std::vector<Vehicle> vehicles;
    std::map<int, int> vehicleIdToIndex;  // Maps vehicle ID to vector index
    std::map<std::string, int> vinIndex;  // Maps VIN to vehicle ID
    int nextVehicleId;

    void rebuildIndexes();

public:
    // Constructor
    VehicleManager();

    // CRUD Operations
    bool addVehicle(Vehicle& vehicle);
    bool updateVehicle(int vehicleId, const Vehicle& vehicle);
    bool deleteVehicle(int vehicleId);

    // Retrieval
    Vehicle* getVehicle(int vehicleId);
    const Vehicle* getVehicle(int vehicleId) const;
    std::vector<Vehicle> getAllVehicles() const;
    int getVehicleCount() const;

    // Search
    Vehicle* findByVIN(const std::string& vin);
    std::vector<Vehicle> findByMakeModel(const std::string& make, const std::string& model);
    std::vector<Vehicle> findByYear(int year);

    // Validation
    bool vehicleExists(int vehicleId) const;
    bool vinExists(const std::string& vin) const;

    // Mileage operations
    bool updateMileage(int vehicleId, int newMileage);

    // ID generation
    int generateVehicleId();

    // Data management
    void setVehicles(const std::vector<Vehicle>& vehicleList);
    void clear();
};

#endif // VEHICLEMANAGER_H

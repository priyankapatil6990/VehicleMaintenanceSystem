#ifndef MAINTENANCETYPE_H
#define MAINTENANCETYPE_H

#include <string>

class MaintenanceType {
private:
    int typeId;
    std::string name;
    std::string description;
    int mileageInterval;    // Miles between services
    int timeInterval;       // Days between services
    float estimatedCost;

public:
    // Constructors
    MaintenanceType();
    MaintenanceType(int id, const std::string& name, const std::string& description,
                    int mileageInterval, int timeInterval, float estimatedCost);

    // Static factory methods for predefined types
    static MaintenanceType createOilChange();
    static MaintenanceType createTireRotation();
    static MaintenanceType createBrakeInspection();
    static MaintenanceType createBatteryCheck();
    static MaintenanceType createAirFilterReplacement();
    static MaintenanceType createTransmissionService();
    static MaintenanceType createCoolantFlush();
    static MaintenanceType createGeneralInspection();

    // Getters
    int getTypeId() const;
    std::string getName() const;
    std::string getDescription() const;
    int getMileageInterval() const;
    int getTimeInterval() const;
    float getEstimatedCost() const;

    // Setters
    void setTypeId(int id);
    void setName(const std::string& name);
    void setDescription(const std::string& desc);
    void setMileageInterval(int miles);
    void setTimeInterval(int days);
    void setEstimatedCost(float cost);

    // Validation
    bool isValid() const;

    // Display
    std::string toString() const;
    std::string getDisplayInfo() const;

    // Serialization
    std::string toFileString() const;
    static MaintenanceType fromFileString(const std::string& data);
};

#endif // MAINTENANCETYPE_H

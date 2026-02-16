#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include "Date.h"

class Vehicle {
private:
    int vehicleId;
    std::string make;
    std::string model;
    int year;
    std::string vin;
    Date purchaseDate;
    int currentMileage;

public:
    // Constructors
    Vehicle();
    Vehicle(const std::string& make, const std::string& model, int year, const std::string& vin);
    Vehicle(int id, const std::string& make, const std::string& model, int year,
            const std::string& vin, const Date& purchaseDate, int mileage);

    // Getters
    int getVehicleId() const;
    std::string getMake() const;
    std::string getModel() const;
    int getYear() const;
    std::string getVIN() const;
    Date getPurchaseDate() const;
    int getCurrentMileage() const;

    // Setters
    void setVehicleId(int id);
    void setMake(const std::string& make);
    void setModel(const std::string& model);
    void setYear(int year);
    void setVIN(const std::string& vin);
    void setPurchaseDate(const Date& date);
    void setCurrentMileage(int mileage);

    // Operations
    void updateMileage(int newMileage);
    std::string getDisplayInfo() const;
    std::string getShortInfo() const;

    // Validation
    bool isValid() const;

    // Serialization
    std::string toString() const;
    std::string toFileString() const;
    static Vehicle fromFileString(const std::string& data);
};

#endif // VEHICLE_H

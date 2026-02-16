#ifndef SERVICERECORD_H
#define SERVICERECORD_H

#include <string>
#include "Date.h"

class ServiceRecord {
private:
    int recordId;
    int vehicleId;
    int maintenanceTypeId;
    Date serviceDate;
    int serviceMileage;
    std::string serviceProvider;
    float actualCost;
    std::string notes;

public:
    // Constructors
    ServiceRecord();
    ServiceRecord(int recordId, int vehicleId, int maintenanceTypeId,
                  const Date& serviceDate, int serviceMileage,
                  const std::string& serviceProvider, float actualCost,
                  const std::string& notes);

    // Getters
    int getRecordId() const;
    int getVehicleId() const;
    int getMaintenanceTypeId() const;
    Date getServiceDate() const;
    int getServiceMileage() const;
    std::string getServiceProvider() const;
    float getActualCost() const;
    std::string getNotes() const;

    // Setters
    void setRecordId(int id);
    void setVehicleId(int id);
    void setMaintenanceTypeId(int id);
    void setServiceDate(const Date& date);
    void setServiceMileage(int mileage);
    void setServiceProvider(const std::string& provider);
    void setActualCost(float cost);
    void setNotes(const std::string& notes);

    // Validation
    bool isValid() const;

    // Display
    std::string toString() const;
    std::string getFormattedRecord() const;
    std::string getDisplayInfo() const;

    // Serialization
    std::string toFileString() const;
    static ServiceRecord fromFileString(const std::string& data);
};

#endif // SERVICERECORD_H

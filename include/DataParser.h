#ifndef DATAPARSER_H
#define DATAPARSER_H

#include <vector>
#include <string>
#include "Vehicle.h"
#include "MaintenanceType.h"
#include "MaintenanceSchedule.h"
#include "ServiceRecord.h"

class DataParser {
public:
    // Delimiter
    static const char FIELD_DELIMITER;
    static const char RECORD_DELIMITER;

    // Vehicle parsing
    static std::string vehicleToString(const Vehicle& vehicle);
    static Vehicle stringToVehicle(const std::string& data);
    static std::vector<Vehicle> parseVehicles(const std::string& fileContent);
    static std::string serializeVehicles(const std::vector<Vehicle>& vehicles);

    // MaintenanceType parsing
    static std::string maintenanceTypeToString(const MaintenanceType& type);
    static MaintenanceType stringToMaintenanceType(const std::string& data);
    static std::vector<MaintenanceType> parseMaintenanceTypes(const std::string& fileContent);
    static std::string serializeMaintenanceTypes(const std::vector<MaintenanceType>& types);

    // MaintenanceSchedule parsing
    static std::string scheduleToString(const MaintenanceSchedule& schedule);
    static MaintenanceSchedule stringToSchedule(const std::string& data);
    static std::vector<MaintenanceSchedule> parseSchedules(const std::string& fileContent);
    static std::string serializeSchedules(const std::vector<MaintenanceSchedule>& schedules);

    // ServiceRecord parsing
    static std::string serviceRecordToString(const ServiceRecord& record);
    static ServiceRecord stringToServiceRecord(const std::string& data);
    static std::vector<ServiceRecord> parseServiceRecords(const std::string& fileContent);
    static std::string serializeServiceRecords(const std::vector<ServiceRecord>& records);

    // CSV conversion
    static std::string toCSVRow(const Vehicle& vehicle);
    static std::string toCSVRow(const MaintenanceSchedule& schedule);
    static std::string toCSVRow(const ServiceRecord& record);
    static std::string createVehicleCSVHeader();
    static std::string createScheduleCSVHeader();
    static std::string createServiceRecordCSVHeader();

    // Utility functions
    static std::string escapeCSVField(const std::string& field);
    static std::vector<std::string> split(const std::string& str, char delimiter);
    static std::string trim(const std::string& str);
};

#endif // DATAPARSER_H

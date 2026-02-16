#ifndef DATAVALIDATOR_H
#define DATAVALIDATOR_H

#include <vector>
#include <string>
#include "Vehicle.h"
#include "MaintenanceType.h"
#include "MaintenanceSchedule.h"
#include "ServiceRecord.h"

struct ValidationResult {
    bool isValid;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
    int invalidRecordCount;
    int repairedRecordCount;
};

class DataValidator {
public:
    // File format validation
    static bool validateFileFormat(const std::string& filename, const std::string& expectedFormat);

    // Data integrity checks
    static ValidationResult checkVehicleIntegrity(const std::vector<Vehicle>& vehicles);
    static ValidationResult checkMaintenanceTypeIntegrity(const std::vector<MaintenanceType>& types);
    static ValidationResult checkScheduleIntegrity(const std::vector<MaintenanceSchedule>& schedules,
                                                    const std::vector<Vehicle>& vehicles,
                                                    const std::vector<MaintenanceType>& types);
    static ValidationResult checkServiceRecordIntegrity(const std::vector<ServiceRecord>& records,
                                                         const std::vector<Vehicle>& vehicles,
                                                         const std::vector<MaintenanceType>& types);

    // Foreign key validation
    static bool validateVehicleForeignKey(int vehicleId, const std::vector<Vehicle>& vehicles);
    static bool validateTypeForeignKey(int typeId, const std::vector<MaintenanceType>& types);
    static ValidationResult validateForeignKeys(const std::vector<MaintenanceSchedule>& schedules,
                                                 const std::vector<ServiceRecord>& records,
                                                 const std::vector<Vehicle>& vehicles,
                                                 const std::vector<MaintenanceType>& types);

    // Duplicate checks
    template<typename T>
    static bool checkForDuplicateIds(const std::vector<T>& items);
    static bool checkForDuplicateVINs(const std::vector<Vehicle>& vehicles);

    // Data sanitization
    static std::string sanitizeFileData(const std::string& data);
    static Vehicle sanitizeVehicle(const Vehicle& vehicle);
    static MaintenanceType sanitizeMaintenanceType(const MaintenanceType& type);
    static ServiceRecord sanitizeServiceRecord(const ServiceRecord& record);

    // Data repair
    static std::vector<Vehicle> repairVehicles(const std::vector<Vehicle>& vehicles);
    static std::vector<MaintenanceSchedule> repairSchedules(const std::vector<MaintenanceSchedule>& schedules,
                                                             const std::vector<Vehicle>& vehicles);
    static std::vector<ServiceRecord> repairServiceRecords(const std::vector<ServiceRecord>& records,
                                                            const std::vector<Vehicle>& vehicles);

    // Individual record validation
    static bool isValidVehicle(const Vehicle& vehicle);
    static bool isValidMaintenanceType(const MaintenanceType& type);
    static bool isValidSchedule(const MaintenanceSchedule& schedule);
    static bool isValidServiceRecord(const ServiceRecord& record);

    // Report generation
    static std::string generateValidationReport(const ValidationResult& result);
};

#endif // DATAVALIDATOR_H

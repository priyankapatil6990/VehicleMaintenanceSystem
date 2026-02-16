#include "DataValidator.h"
#include "InputValidator.h"
#include <sstream>
#include <set>
#include <algorithm>

// File format validation
bool DataValidator::validateFileFormat(const std::string& filename, const std::string& expectedFormat) {
    // Check file extension
    size_t dotPos = filename.find_last_of('.');
    if (dotPos == std::string::npos) return false;

    std::string extension = filename.substr(dotPos + 1);
    return extension == expectedFormat;
}

// Data integrity checks
ValidationResult DataValidator::checkVehicleIntegrity(const std::vector<Vehicle>& vehicles) {
    ValidationResult result;
    result.isValid = true;
    result.invalidRecordCount = 0;
    result.repairedRecordCount = 0;

    std::set<int> ids;
    std::set<std::string> vins;

    for (size_t i = 0; i < vehicles.size(); i++) {
        const Vehicle& v = vehicles[i];

        // Check for duplicate IDs
        if (ids.find(v.getVehicleId()) != ids.end()) {
            result.errors.push_back("Duplicate vehicle ID: " + std::to_string(v.getVehicleId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
        ids.insert(v.getVehicleId());

        // Check for duplicate VINs
        if (vins.find(v.getVIN()) != vins.end()) {
            result.errors.push_back("Duplicate VIN: " + v.getVIN());
            result.isValid = false;
            result.invalidRecordCount++;
        }
        vins.insert(v.getVIN());

        // Validate individual vehicle
        if (!isValidVehicle(v)) {
            result.warnings.push_back("Invalid vehicle data at index " + std::to_string(i));
            result.invalidRecordCount++;
        }
    }

    return result;
}

ValidationResult DataValidator::checkMaintenanceTypeIntegrity(const std::vector<MaintenanceType>& types) {
    ValidationResult result;
    result.isValid = true;
    result.invalidRecordCount = 0;
    result.repairedRecordCount = 0;

    std::set<int> ids;
    std::set<std::string> names;

    for (size_t i = 0; i < types.size(); i++) {
        const MaintenanceType& t = types[i];

        // Check for duplicate IDs
        if (ids.find(t.getTypeId()) != ids.end()) {
            result.errors.push_back("Duplicate type ID: " + std::to_string(t.getTypeId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
        ids.insert(t.getTypeId());

        // Check for duplicate names
        if (names.find(t.getName()) != names.end()) {
            result.warnings.push_back("Duplicate type name: " + t.getName());
        }
        names.insert(t.getName());

        // Validate individual type
        if (!isValidMaintenanceType(t)) {
            result.warnings.push_back("Invalid maintenance type data at index " + std::to_string(i));
            result.invalidRecordCount++;
        }
    }

    return result;
}

ValidationResult DataValidator::checkScheduleIntegrity(
    const std::vector<MaintenanceSchedule>& schedules,
    const std::vector<Vehicle>& vehicles,
    const std::vector<MaintenanceType>& types) {

    ValidationResult result;
    result.isValid = true;
    result.invalidRecordCount = 0;
    result.repairedRecordCount = 0;

    std::set<int> ids;

    for (size_t i = 0; i < schedules.size(); i++) {
        const MaintenanceSchedule& s = schedules[i];

        // Check for duplicate IDs
        if (ids.find(s.getScheduleId()) != ids.end()) {
            result.errors.push_back("Duplicate schedule ID: " + std::to_string(s.getScheduleId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
        ids.insert(s.getScheduleId());

        // Validate foreign keys
        if (!validateVehicleForeignKey(s.getVehicleId(), vehicles)) {
            result.errors.push_back("Schedule " + std::to_string(s.getScheduleId()) +
                                   " references non-existent vehicle: " + std::to_string(s.getVehicleId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }

        if (!validateTypeForeignKey(s.getMaintenanceTypeId(), types)) {
            result.errors.push_back("Schedule " + std::to_string(s.getScheduleId()) +
                                   " references non-existent type: " + std::to_string(s.getMaintenanceTypeId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }

        // Validate individual schedule
        if (!isValidSchedule(s)) {
            result.warnings.push_back("Invalid schedule data at index " + std::to_string(i));
            result.invalidRecordCount++;
        }
    }

    return result;
}

ValidationResult DataValidator::checkServiceRecordIntegrity(
    const std::vector<ServiceRecord>& records,
    const std::vector<Vehicle>& vehicles,
    const std::vector<MaintenanceType>& types) {

    ValidationResult result;
    result.isValid = true;
    result.invalidRecordCount = 0;
    result.repairedRecordCount = 0;

    std::set<int> ids;

    for (size_t i = 0; i < records.size(); i++) {
        const ServiceRecord& r = records[i];

        // Check for duplicate IDs
        if (ids.find(r.getRecordId()) != ids.end()) {
            result.errors.push_back("Duplicate record ID: " + std::to_string(r.getRecordId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
        ids.insert(r.getRecordId());

        // Validate foreign keys
        if (!validateVehicleForeignKey(r.getVehicleId(), vehicles)) {
            result.errors.push_back("Record " + std::to_string(r.getRecordId()) +
                                   " references non-existent vehicle: " + std::to_string(r.getVehicleId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }

        if (!validateTypeForeignKey(r.getMaintenanceTypeId(), types)) {
            result.errors.push_back("Record " + std::to_string(r.getRecordId()) +
                                   " references non-existent type: " + std::to_string(r.getMaintenanceTypeId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }

        // Validate individual record
        if (!isValidServiceRecord(r)) {
            result.warnings.push_back("Invalid service record data at index " + std::to_string(i));
            result.invalidRecordCount++;
        }
    }

    return result;
}

// Foreign key validation
bool DataValidator::validateVehicleForeignKey(int vehicleId, const std::vector<Vehicle>& vehicles) {
    for (const auto& v : vehicles) {
        if (v.getVehicleId() == vehicleId) {
            return true;
        }
    }
    return false;
}

bool DataValidator::validateTypeForeignKey(int typeId, const std::vector<MaintenanceType>& types) {
    for (const auto& t : types) {
        if (t.getTypeId() == typeId) {
            return true;
        }
    }
    return false;
}

ValidationResult DataValidator::validateForeignKeys(
    const std::vector<MaintenanceSchedule>& schedules,
    const std::vector<ServiceRecord>& records,
    const std::vector<Vehicle>& vehicles,
    const std::vector<MaintenanceType>& types) {

    ValidationResult result;
    result.isValid = true;
    result.invalidRecordCount = 0;

    // Check schedules
    for (const auto& s : schedules) {
        if (!validateVehicleForeignKey(s.getVehicleId(), vehicles)) {
            result.errors.push_back("Orphaned schedule: " + std::to_string(s.getScheduleId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
    }

    // Check records
    for (const auto& r : records) {
        if (!validateVehicleForeignKey(r.getVehicleId(), vehicles)) {
            result.errors.push_back("Orphaned service record: " + std::to_string(r.getRecordId()));
            result.isValid = false;
            result.invalidRecordCount++;
        }
    }

    return result;
}

// Duplicate checks
bool DataValidator::checkForDuplicateVINs(const std::vector<Vehicle>& vehicles) {
    std::set<std::string> vins;
    for (const auto& v : vehicles) {
        if (vins.find(v.getVIN()) != vins.end()) {
            return true;  // Duplicate found
        }
        vins.insert(v.getVIN());
    }
    return false;
}

// Data sanitization
std::string DataValidator::sanitizeFileData(const std::string& data) {
    std::string result;
    result.reserve(data.size());

    for (char c : data) {
        // Allow printable characters, newlines, and tabs
        if ((c >= 32 && c <= 126) || c == '\n' || c == '\r' || c == '\t') {
            result += c;
        }
    }

    return result;
}

Vehicle DataValidator::sanitizeVehicle(const Vehicle& vehicle) {
    Vehicle v = vehicle;
    v.setMake(InputValidator::sanitizeInput(v.getMake()));
    v.setModel(InputValidator::sanitizeInput(v.getModel()));
    v.setVIN(InputValidator::sanitizeInput(v.getVIN()));
    return v;
}

MaintenanceType DataValidator::sanitizeMaintenanceType(const MaintenanceType& type) {
    MaintenanceType t = type;
    t.setName(InputValidator::sanitizeInput(t.getName()));
    t.setDescription(InputValidator::sanitizeInput(t.getDescription()));
    return t;
}

ServiceRecord DataValidator::sanitizeServiceRecord(const ServiceRecord& record) {
    ServiceRecord r = record;
    r.setServiceProvider(InputValidator::sanitizeInput(r.getServiceProvider()));
    r.setNotes(InputValidator::sanitizeInput(r.getNotes()));
    return r;
}

// Data repair
std::vector<Vehicle> DataValidator::repairVehicles(const std::vector<Vehicle>& vehicles) {
    std::vector<Vehicle> repaired;
    std::set<int> usedIds;
    std::set<std::string> usedVins;
    int nextId = 1;

    for (auto v : vehicles) {
        // Fix duplicate or invalid IDs
        while (v.getVehicleId() <= 0 || usedIds.find(v.getVehicleId()) != usedIds.end()) {
            v.setVehicleId(nextId++);
        }
        usedIds.insert(v.getVehicleId());

        // Skip vehicles with duplicate VINs
        if (usedVins.find(v.getVIN()) != usedVins.end()) {
            continue;
        }
        usedVins.insert(v.getVIN());

        // Sanitize
        v = sanitizeVehicle(v);

        if (v.isValid()) {
            repaired.push_back(v);
        }
    }

    return repaired;
}

std::vector<MaintenanceSchedule> DataValidator::repairSchedules(
    const std::vector<MaintenanceSchedule>& schedules,
    const std::vector<Vehicle>& vehicles) {

    std::vector<MaintenanceSchedule> repaired;
    std::set<int> usedIds;
    int nextId = 1;

    for (auto s : schedules) {
        // Skip orphaned schedules
        if (!validateVehicleForeignKey(s.getVehicleId(), vehicles)) {
            continue;
        }

        // Fix duplicate IDs
        while (s.getScheduleId() <= 0 || usedIds.find(s.getScheduleId()) != usedIds.end()) {
            s.setScheduleId(nextId++);
        }
        usedIds.insert(s.getScheduleId());

        if (s.isValid()) {
            repaired.push_back(s);
        }
    }

    return repaired;
}

std::vector<ServiceRecord> DataValidator::repairServiceRecords(
    const std::vector<ServiceRecord>& records,
    const std::vector<Vehicle>& vehicles) {

    std::vector<ServiceRecord> repaired;
    std::set<int> usedIds;
    int nextId = 1;

    for (auto r : records) {
        // Skip orphaned records
        if (!validateVehicleForeignKey(r.getVehicleId(), vehicles)) {
            continue;
        }

        // Fix duplicate IDs
        while (r.getRecordId() <= 0 || usedIds.find(r.getRecordId()) != usedIds.end()) {
            r.setRecordId(nextId++);
        }
        usedIds.insert(r.getRecordId());

        // Sanitize
        r = sanitizeServiceRecord(r);

        if (r.isValid()) {
            repaired.push_back(r);
        }
    }

    return repaired;
}

// Individual record validation
bool DataValidator::isValidVehicle(const Vehicle& vehicle) {
    if (vehicle.getVehicleId() <= 0) return false;
    if (vehicle.getMake().empty()) return false;
    if (vehicle.getModel().empty()) return false;
    if (!InputValidator::validateYear(vehicle.getYear())) return false;
    if (!InputValidator::validateVIN(vehicle.getVIN())) return false;
    if (!InputValidator::validateMileage(vehicle.getCurrentMileage())) return false;
    return true;
}

bool DataValidator::isValidMaintenanceType(const MaintenanceType& type) {
    if (type.getTypeId() <= 0) return false;
    if (type.getName().empty()) return false;
    if (type.getMileageInterval() <= 0 && type.getTimeInterval() <= 0) return false;
    if (type.getEstimatedCost() < 0) return false;
    return true;
}

bool DataValidator::isValidSchedule(const MaintenanceSchedule& schedule) {
    if (schedule.getScheduleId() <= 0) return false;
    if (schedule.getVehicleId() <= 0) return false;
    if (schedule.getMaintenanceTypeId() <= 0) return false;
    if (!schedule.getDueDate().isValid()) return false;
    if (schedule.getDueMileage() < 0) return false;
    return true;
}

bool DataValidator::isValidServiceRecord(const ServiceRecord& record) {
    if (record.getRecordId() <= 0) return false;
    if (record.getVehicleId() <= 0) return false;
    if (record.getMaintenanceTypeId() <= 0) return false;
    if (!record.getServiceDate().isValid()) return false;
    if (record.getServiceMileage() < 0) return false;
    if (record.getActualCost() < 0) return false;
    return true;
}

// Report generation
std::string DataValidator::generateValidationReport(const ValidationResult& result) {
    std::ostringstream oss;

    oss << "=== Data Validation Report ===\n\n";
    oss << "Overall Status: " << (result.isValid ? "VALID" : "INVALID") << "\n";
    oss << "Invalid Records: " << result.invalidRecordCount << "\n";
    oss << "Repaired Records: " << result.repairedRecordCount << "\n\n";

    if (!result.errors.empty()) {
        oss << "ERRORS:\n";
        for (const auto& error : result.errors) {
            oss << "  - " << error << "\n";
        }
        oss << "\n";
    }

    if (!result.warnings.empty()) {
        oss << "WARNINGS:\n";
        for (const auto& warning : result.warnings) {
            oss << "  - " << warning << "\n";
        }
        oss << "\n";
    }

    return oss.str();
}

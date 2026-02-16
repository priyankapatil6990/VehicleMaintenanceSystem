#include "DataParser.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Constants
const char DataParser::FIELD_DELIMITER = '|';
const char DataParser::RECORD_DELIMITER = '\n';

// Vehicle parsing
std::string DataParser::vehicleToString(const Vehicle& vehicle) {
    return vehicle.toFileString();
}

Vehicle DataParser::stringToVehicle(const std::string& data) {
    return Vehicle::fromFileString(data);
}

std::vector<Vehicle> DataParser::parseVehicles(const std::string& fileContent) {
    std::vector<Vehicle> vehicles;
    std::istringstream stream(fileContent);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);
        if (!line.empty()) {
            try {
                vehicles.push_back(stringToVehicle(line));
            } catch (...) {
                // Skip invalid lines
            }
        }
    }

    return vehicles;
}

std::string DataParser::serializeVehicles(const std::vector<Vehicle>& vehicles) {
    std::ostringstream oss;
    for (const auto& vehicle : vehicles) {
        oss << vehicleToString(vehicle) << RECORD_DELIMITER;
    }
    return oss.str();
}

// MaintenanceType parsing
std::string DataParser::maintenanceTypeToString(const MaintenanceType& type) {
    return type.toFileString();
}

MaintenanceType DataParser::stringToMaintenanceType(const std::string& data) {
    return MaintenanceType::fromFileString(data);
}

std::vector<MaintenanceType> DataParser::parseMaintenanceTypes(const std::string& fileContent) {
    std::vector<MaintenanceType> types;
    std::istringstream stream(fileContent);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);
        if (!line.empty()) {
            try {
                types.push_back(stringToMaintenanceType(line));
            } catch (...) {
                // Skip invalid lines
            }
        }
    }

    return types;
}

std::string DataParser::serializeMaintenanceTypes(const std::vector<MaintenanceType>& types) {
    std::ostringstream oss;
    for (const auto& type : types) {
        oss << maintenanceTypeToString(type) << RECORD_DELIMITER;
    }
    return oss.str();
}

// MaintenanceSchedule parsing
std::string DataParser::scheduleToString(const MaintenanceSchedule& schedule) {
    return schedule.toFileString();
}

MaintenanceSchedule DataParser::stringToSchedule(const std::string& data) {
    return MaintenanceSchedule::fromFileString(data);
}

std::vector<MaintenanceSchedule> DataParser::parseSchedules(const std::string& fileContent) {
    std::vector<MaintenanceSchedule> schedules;
    std::istringstream stream(fileContent);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);
        if (!line.empty()) {
            try {
                schedules.push_back(stringToSchedule(line));
            } catch (...) {
                // Skip invalid lines
            }
        }
    }

    return schedules;
}

std::string DataParser::serializeSchedules(const std::vector<MaintenanceSchedule>& schedules) {
    std::ostringstream oss;
    for (const auto& schedule : schedules) {
        oss << scheduleToString(schedule) << RECORD_DELIMITER;
    }
    return oss.str();
}

// ServiceRecord parsing
std::string DataParser::serviceRecordToString(const ServiceRecord& record) {
    return record.toFileString();
}

ServiceRecord DataParser::stringToServiceRecord(const std::string& data) {
    return ServiceRecord::fromFileString(data);
}

std::vector<ServiceRecord> DataParser::parseServiceRecords(const std::string& fileContent) {
    std::vector<ServiceRecord> records;
    std::istringstream stream(fileContent);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);
        if (!line.empty()) {
            try {
                records.push_back(stringToServiceRecord(line));
            } catch (...) {
                // Skip invalid lines
            }
        }
    }

    return records;
}

std::string DataParser::serializeServiceRecords(const std::vector<ServiceRecord>& records) {
    std::ostringstream oss;
    for (const auto& record : records) {
        oss << serviceRecordToString(record) << RECORD_DELIMITER;
    }
    return oss.str();
}

// CSV conversion
std::string DataParser::toCSVRow(const Vehicle& vehicle) {
    std::ostringstream oss;
    oss << vehicle.getVehicleId() << ","
        << escapeCSVField(vehicle.getMake()) << ","
        << escapeCSVField(vehicle.getModel()) << ","
        << vehicle.getYear() << ","
        << escapeCSVField(vehicle.getVIN()) << ","
        << vehicle.getPurchaseDate().toString() << ","
        << vehicle.getCurrentMileage();
    return oss.str();
}

std::string DataParser::toCSVRow(const MaintenanceSchedule& schedule) {
    std::ostringstream oss;
    oss << schedule.getScheduleId() << ","
        << schedule.getVehicleId() << ","
        << schedule.getMaintenanceTypeId() << ","
        << schedule.getDueDate().toString() << ","
        << schedule.getDueMileage() << ","
        << statusToString(schedule.getStatus()) << ","
        << std::fixed << std::setprecision(2) << schedule.getEstimatedCost();
    return oss.str();
}

std::string DataParser::toCSVRow(const ServiceRecord& record) {
    std::ostringstream oss;
    oss << record.getRecordId() << ","
        << record.getVehicleId() << ","
        << record.getMaintenanceTypeId() << ","
        << record.getServiceDate().toString() << ","
        << record.getServiceMileage() << ","
        << escapeCSVField(record.getServiceProvider()) << ","
        << std::fixed << std::setprecision(2) << record.getActualCost() << ","
        << escapeCSVField(record.getNotes());
    return oss.str();
}

std::string DataParser::createVehicleCSVHeader() {
    return "VehicleID,Make,Model,Year,VIN,PurchaseDate,CurrentMileage";
}

std::string DataParser::createScheduleCSVHeader() {
    return "ScheduleID,VehicleID,MaintenanceTypeID,DueDate,DueMileage,Status,EstimatedCost";
}

std::string DataParser::createServiceRecordCSVHeader() {
    return "RecordID,VehicleID,MaintenanceTypeID,ServiceDate,ServiceMileage,ServiceProvider,ActualCost,Notes";
}

// Utility functions
std::string DataParser::escapeCSVField(const std::string& field) {
    // If field contains comma, quote, or newline, wrap in quotes and escape quotes
    bool needsQuotes = false;
    for (char c : field) {
        if (c == ',' || c == '"' || c == '\n' || c == '\r') {
            needsQuotes = true;
            break;
        }
    }

    if (!needsQuotes) {
        return field;
    }

    std::string escaped = "\"";
    for (char c : field) {
        if (c == '"') {
            escaped += "\"\"";  // Escape quotes by doubling
        } else {
            escaped += c;
        }
    }
    escaped += "\"";

    return escaped;
}

std::vector<std::string> DataParser::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::istringstream stream(str);
    std::string token;

    while (std::getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
}

std::string DataParser::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";

    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

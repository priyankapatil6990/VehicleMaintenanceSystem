#include "MaintenanceManager.h"
#include "VehicleManager.h"
#include "DateCalculator.h"
#include <algorithm>

// Constructor
MaintenanceManager::MaintenanceManager()
    : nextTypeId(9), nextScheduleId(1), nextRecordId(1) {}

// Helper methods
void MaintenanceManager::rebuildTypeIndex() {
    typeIdToIndex.clear();
    for (size_t i = 0; i < maintenanceTypes.size(); i++) {
        typeIdToIndex[maintenanceTypes[i].getTypeId()] = static_cast<int>(i);
        if (maintenanceTypes[i].getTypeId() >= nextTypeId) {
            nextTypeId = maintenanceTypes[i].getTypeId() + 1;
        }
    }
}

void MaintenanceManager::rebuildScheduleIndex() {
    schedulesByVehicle.clear();
    for (size_t i = 0; i < schedules.size(); i++) {
        schedulesByVehicle[schedules[i].getVehicleId()].push_back(static_cast<int>(i));
        if (schedules[i].getScheduleId() >= nextScheduleId) {
            nextScheduleId = schedules[i].getScheduleId() + 1;
        }
    }
}

void MaintenanceManager::rebuildHistoryIndex() {
    historyByVehicle.clear();
    for (size_t i = 0; i < serviceHistory.size(); i++) {
        historyByVehicle[serviceHistory[i].getVehicleId()].push_back(static_cast<int>(i));
        if (serviceHistory[i].getRecordId() >= nextRecordId) {
            nextRecordId = serviceHistory[i].getRecordId() + 1;
        }
    }
}

// Initialization
void MaintenanceManager::loadDefaultMaintenanceTypes() {
    maintenanceTypes.clear();
    maintenanceTypes.push_back(MaintenanceType::createOilChange());
    maintenanceTypes.push_back(MaintenanceType::createTireRotation());
    maintenanceTypes.push_back(MaintenanceType::createBrakeInspection());
    maintenanceTypes.push_back(MaintenanceType::createBatteryCheck());
    maintenanceTypes.push_back(MaintenanceType::createAirFilterReplacement());
    maintenanceTypes.push_back(MaintenanceType::createTransmissionService());
    maintenanceTypes.push_back(MaintenanceType::createCoolantFlush());
    maintenanceTypes.push_back(MaintenanceType::createGeneralInspection());
    rebuildTypeIndex();
}

void MaintenanceManager::initializeMaintenanceTypes() {
    if (maintenanceTypes.empty()) {
        loadDefaultMaintenanceTypes();
    }
}

// Maintenance Type Operations
bool MaintenanceManager::addMaintenanceType(MaintenanceType& type) {
    if (typeExists(type.getName())) {
        return false;
    }

    if (type.getTypeId() == 0) {
        type.setTypeId(generateTypeId());
    }

    maintenanceTypes.push_back(type);
    rebuildTypeIndex();
    return true;
}

MaintenanceType* MaintenanceManager::getMaintenanceType(int typeId) {
    auto it = typeIdToIndex.find(typeId);
    if (it == typeIdToIndex.end()) {
        return nullptr;
    }
    return &maintenanceTypes[it->second];
}

const MaintenanceType* MaintenanceManager::getMaintenanceType(int typeId) const {
    auto it = typeIdToIndex.find(typeId);
    if (it == typeIdToIndex.end()) {
        return nullptr;
    }
    return &maintenanceTypes[it->second];
}

std::vector<MaintenanceType> MaintenanceManager::getAllMaintenanceTypes() const {
    return maintenanceTypes;
}

bool MaintenanceManager::typeExists(const std::string& name) const {
    for (const auto& type : maintenanceTypes) {
        if (type.getName() == name) {
            return true;
        }
    }
    return false;
}

int MaintenanceManager::generateTypeId() {
    return nextTypeId++;
}

// Schedule Operations
bool MaintenanceManager::scheduleMaintenance(int vehicleId, int typeId,
                                             const Date& dueDate, int dueMileage,
                                             float estimatedCost) {
    MaintenanceSchedule schedule;
    schedule.setScheduleId(generateScheduleId());
    schedule.setVehicleId(vehicleId);
    schedule.setMaintenanceTypeId(typeId);
    schedule.setDueDate(dueDate);
    schedule.setDueMileage(dueMileage);
    schedule.setEstimatedCost(estimatedCost);
    schedule.setStatus(Status::PENDING);

    schedules.push_back(schedule);
    rebuildScheduleIndex();
    return true;
}

bool MaintenanceManager::scheduleMaintenance(int vehicleId, int typeId,
                                             VehicleManager& vehicleManager) {
    const MaintenanceType* type = getMaintenanceType(typeId);
    const Vehicle* vehicle = vehicleManager.getVehicle(vehicleId);

    if (type == nullptr || vehicle == nullptr) {
        return false;
    }

    // Get last service date and mileage
    Date lastServiceDate = getLastServiceDate(vehicleId, typeId);
    int lastServiceMileage = getLastServiceMileage(vehicleId, typeId);

    // If no previous service, use purchase date and current mileage
    if (lastServiceDate.getYear() == 2000) {  // Default date
        lastServiceDate = vehicle->getPurchaseDate();
    }
    if (lastServiceMileage == 0) {
        lastServiceMileage = vehicle->getCurrentMileage();
    }

    // Calculate next due date and mileage
    Date dueDate = DateCalculator::calculateNextDueDate(lastServiceDate, type->getTimeInterval());
    int dueMileage = DateCalculator::calculateNextDueMileage(lastServiceMileage, type->getMileageInterval());

    return scheduleMaintenance(vehicleId, typeId, dueDate, dueMileage, type->getEstimatedCost());
}

MaintenanceSchedule* MaintenanceManager::getSchedule(int scheduleId) {
    for (auto& schedule : schedules) {
        if (schedule.getScheduleId() == scheduleId) {
            return &schedule;
        }
    }
    return nullptr;
}

const MaintenanceSchedule* MaintenanceManager::getSchedule(int scheduleId) const {
    for (const auto& schedule : schedules) {
        if (schedule.getScheduleId() == scheduleId) {
            return &schedule;
        }
    }
    return nullptr;
}

std::vector<MaintenanceSchedule> MaintenanceManager::getAllSchedules() const {
    return schedules;
}

std::vector<MaintenanceSchedule> MaintenanceManager::getVehicleSchedules(int vehicleId) const {
    std::vector<MaintenanceSchedule> result;
    auto it = schedulesByVehicle.find(vehicleId);
    if (it != schedulesByVehicle.end()) {
        for (int index : it->second) {
            result.push_back(schedules[index]);
        }
    }
    return result;
}

std::vector<MaintenanceSchedule> MaintenanceManager::getPendingSchedules() const {
    std::vector<MaintenanceSchedule> result;
    for (const auto& schedule : schedules) {
        if (schedule.getStatus() == Status::PENDING) {
            result.push_back(schedule);
        }
    }
    return result;
}

std::vector<MaintenanceSchedule> MaintenanceManager::getPendingSchedules(int vehicleId) const {
    std::vector<MaintenanceSchedule> result;
    auto it = schedulesByVehicle.find(vehicleId);
    if (it != schedulesByVehicle.end()) {
        for (int index : it->second) {
            if (schedules[index].getStatus() == Status::PENDING) {
                result.push_back(schedules[index]);
            }
        }
    }
    return result;
}

bool MaintenanceManager::rescheduleMaintenance(int scheduleId, const Date& newDate) {
    MaintenanceSchedule* schedule = getSchedule(scheduleId);
    if (schedule == nullptr) return false;
    if (schedule->getStatus() == Status::COMPLETED) return false;

    schedule->setDueDate(newDate);
    schedule->setStatus(Status::PENDING);
    return true;
}

bool MaintenanceManager::rescheduleMaintenance(int scheduleId, int newMileage) {
    MaintenanceSchedule* schedule = getSchedule(scheduleId);
    if (schedule == nullptr) return false;
    if (schedule->getStatus() == Status::COMPLETED) return false;

    schedule->setDueMileage(newMileage);
    schedule->setStatus(Status::PENDING);
    return true;
}

bool MaintenanceManager::deleteSchedule(int scheduleId) {
    for (auto it = schedules.begin(); it != schedules.end(); ++it) {
        if (it->getScheduleId() == scheduleId) {
            schedules.erase(it);
            rebuildScheduleIndex();
            return true;
        }
    }
    return false;
}

int MaintenanceManager::generateScheduleId() {
    return nextScheduleId++;
}

// Completion Operations
bool MaintenanceManager::completeMaintenance(int scheduleId, const ServiceRecord& record) {
    MaintenanceSchedule* schedule = getSchedule(scheduleId);
    if (schedule == nullptr) return false;
    if (schedule->getStatus() == Status::COMPLETED) return false;

    // Update schedule status
    schedule->setStatus(Status::COMPLETED);

    // Add service record
    ServiceRecord newRecord = record;
    if (newRecord.getRecordId() == 0) {
        newRecord.setRecordId(generateRecordId());
    }
    newRecord.setVehicleId(schedule->getVehicleId());
    newRecord.setMaintenanceTypeId(schedule->getMaintenanceTypeId());

    serviceHistory.push_back(newRecord);
    rebuildHistoryIndex();

    return true;
}

bool MaintenanceManager::scheduleNextOccurrence(int vehicleId, int typeId,
                                                const Date& lastServiceDate,
                                                int lastServiceMileage,
                                                VehicleManager& vehicleManager) {
    const MaintenanceType* type = getMaintenanceType(typeId);
    if (type == nullptr) return false;

    Date dueDate = DateCalculator::calculateNextDueDate(lastServiceDate, type->getTimeInterval());
    int dueMileage = DateCalculator::calculateNextDueMileage(lastServiceMileage, type->getMileageInterval());

    return scheduleMaintenance(vehicleId, typeId, dueDate, dueMileage, type->getEstimatedCost());
}

// Service Record Operations
bool MaintenanceManager::addServiceRecord(ServiceRecord& record) {
    if (record.getRecordId() == 0) {
        record.setRecordId(generateRecordId());
    }

    serviceHistory.push_back(record);
    rebuildHistoryIndex();
    return true;
}

ServiceRecord* MaintenanceManager::getServiceRecord(int recordId) {
    for (auto& record : serviceHistory) {
        if (record.getRecordId() == recordId) {
            return &record;
        }
    }
    return nullptr;
}

std::vector<ServiceRecord> MaintenanceManager::getAllServiceRecords() const {
    return serviceHistory;
}

std::vector<ServiceRecord> MaintenanceManager::getVehicleHistory(int vehicleId) const {
    std::vector<ServiceRecord> result;
    auto it = historyByVehicle.find(vehicleId);
    if (it != historyByVehicle.end()) {
        for (int index : it->second) {
            result.push_back(serviceHistory[index]);
        }
    }
    return result;
}

Date MaintenanceManager::getLastServiceDate(int vehicleId, int typeId) const {
    Date lastDate;
    for (const auto& record : serviceHistory) {
        if (record.getVehicleId() == vehicleId && record.getMaintenanceTypeId() == typeId) {
            if (record.getServiceDate() > lastDate) {
                lastDate = record.getServiceDate();
            }
        }
    }
    return lastDate;
}

int MaintenanceManager::getLastServiceMileage(int vehicleId, int typeId) const {
    int lastMileage = 0;
    for (const auto& record : serviceHistory) {
        if (record.getVehicleId() == vehicleId && record.getMaintenanceTypeId() == typeId) {
            if (record.getServiceMileage() > lastMileage) {
                lastMileage = record.getServiceMileage();
            }
        }
    }
    return lastMileage;
}

bool MaintenanceManager::deleteServiceRecord(int recordId) {
    for (auto it = serviceHistory.begin(); it != serviceHistory.end(); ++it) {
        if (it->getRecordId() == recordId) {
            serviceHistory.erase(it);
            rebuildHistoryIndex();
            return true;
        }
    }
    return false;
}

int MaintenanceManager::generateRecordId() {
    return nextRecordId++;
}

// Filtering
std::vector<ServiceRecord> MaintenanceManager::filterByDateRange(
    const std::vector<ServiceRecord>& records, const Date& start, const Date& end) const {
    std::vector<ServiceRecord> result;
    for (const auto& record : records) {
        if (DateCalculator::isDateInRange(record.getServiceDate(), start, end)) {
            result.push_back(record);
        }
    }
    return result;
}

std::vector<ServiceRecord> MaintenanceManager::filterByMaintenanceType(
    const std::vector<ServiceRecord>& records, int typeId) const {
    std::vector<ServiceRecord> result;
    for (const auto& record : records) {
        if (record.getMaintenanceTypeId() == typeId) {
            result.push_back(record);
        }
    }
    return result;
}

std::vector<ServiceRecord> MaintenanceManager::filterByCostRange(
    const std::vector<ServiceRecord>& records, float minCost, float maxCost) const {
    std::vector<ServiceRecord> result;
    for (const auto& record : records) {
        float cost = record.getActualCost();
        if (cost >= minCost && cost <= maxCost) {
            result.push_back(record);
        }
    }
    return result;
}

// Sorting
std::vector<ServiceRecord> MaintenanceManager::sortHistoryByDate(
    std::vector<ServiceRecord> records, bool ascending) const {
    std::sort(records.begin(), records.end(),
        [ascending](const ServiceRecord& a, const ServiceRecord& b) {
            if (ascending) {
                return a.getServiceDate() < b.getServiceDate();
            }
            return a.getServiceDate() > b.getServiceDate();
        });
    return records;
}

std::vector<ServiceRecord> MaintenanceManager::sortHistoryByMileage(
    std::vector<ServiceRecord> records, bool ascending) const {
    std::sort(records.begin(), records.end(),
        [ascending](const ServiceRecord& a, const ServiceRecord& b) {
            if (ascending) {
                return a.getServiceMileage() < b.getServiceMileage();
            }
            return a.getServiceMileage() > b.getServiceMileage();
        });
    return records;
}

// Cascade Delete
void MaintenanceManager::deleteVehicleSchedules(int vehicleId) {
    schedules.erase(
        std::remove_if(schedules.begin(), schedules.end(),
            [vehicleId](const MaintenanceSchedule& s) {
                return s.getVehicleId() == vehicleId;
            }),
        schedules.end());
    rebuildScheduleIndex();
}

void MaintenanceManager::deleteVehicleHistory(int vehicleId) {
    serviceHistory.erase(
        std::remove_if(serviceHistory.begin(), serviceHistory.end(),
            [vehicleId](const ServiceRecord& r) {
                return r.getVehicleId() == vehicleId;
            }),
        serviceHistory.end());
    rebuildHistoryIndex();
}

// Data management
void MaintenanceManager::setMaintenanceTypes(const std::vector<MaintenanceType>& types) {
    maintenanceTypes = types;
    rebuildTypeIndex();
}

void MaintenanceManager::setSchedules(const std::vector<MaintenanceSchedule>& scheduleList) {
    schedules = scheduleList;
    rebuildScheduleIndex();
}

void MaintenanceManager::setServiceHistory(const std::vector<ServiceRecord>& records) {
    serviceHistory = records;
    rebuildHistoryIndex();
}

void MaintenanceManager::clear() {
    maintenanceTypes.clear();
    schedules.clear();
    serviceHistory.clear();
    typeIdToIndex.clear();
    schedulesByVehicle.clear();
    historyByVehicle.clear();
    nextTypeId = 9;
    nextScheduleId = 1;
    nextRecordId = 1;
}

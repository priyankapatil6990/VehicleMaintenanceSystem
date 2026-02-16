#ifndef MAINTENANCEMANAGER_H
#define MAINTENANCEMANAGER_H

#include <vector>
#include <map>
#include <string>
#include "MaintenanceType.h"
#include "MaintenanceSchedule.h"
#include "ServiceRecord.h"
#include "Date.h"

// Forward declaration
class VehicleManager;

class MaintenanceManager {
private:
    std::vector<MaintenanceType> maintenanceTypes;
    std::vector<MaintenanceSchedule> schedules;
    std::vector<ServiceRecord> serviceHistory;

    std::map<int, int> typeIdToIndex;
    std::map<int, std::vector<int>> schedulesByVehicle;    // vehicleId -> schedule indices
    std::map<int, std::vector<int>> historyByVehicle;      // vehicleId -> record indices

    int nextTypeId;
    int nextScheduleId;
    int nextRecordId;

    void rebuildTypeIndex();
    void rebuildScheduleIndex();
    void rebuildHistoryIndex();

public:
    // Constructor
    MaintenanceManager();

    // Initialization
    void loadDefaultMaintenanceTypes();
    void initializeMaintenanceTypes();

    // Maintenance Type Operations
    bool addMaintenanceType(MaintenanceType& type);
    MaintenanceType* getMaintenanceType(int typeId);
    const MaintenanceType* getMaintenanceType(int typeId) const;
    std::vector<MaintenanceType> getAllMaintenanceTypes() const;
    bool typeExists(const std::string& name) const;
    int generateTypeId();

    // Schedule Operations
    bool scheduleMaintenance(int vehicleId, int typeId, const Date& dueDate,
                            int dueMileage, float estimatedCost);
    bool scheduleMaintenance(int vehicleId, int typeId, VehicleManager& vehicleManager);
    MaintenanceSchedule* getSchedule(int scheduleId);
    const MaintenanceSchedule* getSchedule(int scheduleId) const;
    std::vector<MaintenanceSchedule> getAllSchedules() const;
    std::vector<MaintenanceSchedule> getVehicleSchedules(int vehicleId) const;
    std::vector<MaintenanceSchedule> getPendingSchedules() const;
    std::vector<MaintenanceSchedule> getPendingSchedules(int vehicleId) const;
    bool rescheduleMaintenance(int scheduleId, const Date& newDate);
    bool rescheduleMaintenance(int scheduleId, int newMileage);
    bool deleteSchedule(int scheduleId);
    int generateScheduleId();

    // Completion Operations
    bool completeMaintenance(int scheduleId, const ServiceRecord& record);
    bool scheduleNextOccurrence(int vehicleId, int typeId, const Date& lastServiceDate,
                                int lastServiceMileage, VehicleManager& vehicleManager);

    // Service Record Operations
    bool addServiceRecord(ServiceRecord& record);
    ServiceRecord* getServiceRecord(int recordId);
    std::vector<ServiceRecord> getAllServiceRecords() const;
    std::vector<ServiceRecord> getVehicleHistory(int vehicleId) const;
    Date getLastServiceDate(int vehicleId, int typeId) const;
    int getLastServiceMileage(int vehicleId, int typeId) const;
    bool deleteServiceRecord(int recordId);
    int generateRecordId();

    // Filtering
    std::vector<ServiceRecord> filterByDateRange(const std::vector<ServiceRecord>& records,
                                                  const Date& start, const Date& end) const;
    std::vector<ServiceRecord> filterByMaintenanceType(const std::vector<ServiceRecord>& records,
                                                        int typeId) const;
    std::vector<ServiceRecord> filterByCostRange(const std::vector<ServiceRecord>& records,
                                                  float minCost, float maxCost) const;

    // Sorting
    std::vector<ServiceRecord> sortHistoryByDate(std::vector<ServiceRecord> records, bool ascending = true) const;
    std::vector<ServiceRecord> sortHistoryByMileage(std::vector<ServiceRecord> records, bool ascending = true) const;

    // Cascade Delete
    void deleteVehicleSchedules(int vehicleId);
    void deleteVehicleHistory(int vehicleId);

    // Data management
    void setMaintenanceTypes(const std::vector<MaintenanceType>& types);
    void setSchedules(const std::vector<MaintenanceSchedule>& scheduleList);
    void setServiceHistory(const std::vector<ServiceRecord>& records);
    void clear();
};

#endif // MAINTENANCEMANAGER_H

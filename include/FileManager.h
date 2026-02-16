#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include "Vehicle.h"
#include "MaintenanceType.h"
#include "MaintenanceSchedule.h"
#include "ServiceRecord.h"

class FileManager {
private:
    std::string dataDirectory;
    std::string backupDirectory;

    static const std::string VEHICLES_FILE;
    static const std::string TYPES_FILE;
    static const std::string SCHEDULES_FILE;
    static const std::string HISTORY_FILE;

    // Singleton pattern
    static FileManager* instance;
    FileManager();

public:
    // Singleton access
    static FileManager* getInstance();
    static void destroyInstance();

    // Directory management
    void setDataDirectory(const std::string& dir);
    void setBackupDirectory(const std::string& dir);
    bool ensureDataDirectory();
    bool ensureBackupDirectory();

    // File path helpers
    std::string getVehiclesFilePath() const;
    std::string getTypesFilePath() const;
    std::string getSchedulesFilePath() const;
    std::string getHistoryFilePath() const;

    // Save operations
    bool saveVehicles(const std::vector<Vehicle>& vehicles);
    bool saveMaintenanceTypes(const std::vector<MaintenanceType>& types);
    bool saveSchedules(const std::vector<MaintenanceSchedule>& schedules);
    bool saveServiceRecords(const std::vector<ServiceRecord>& records);
    bool saveAllData(const std::vector<Vehicle>& vehicles,
                     const std::vector<MaintenanceType>& types,
                     const std::vector<MaintenanceSchedule>& schedules,
                     const std::vector<ServiceRecord>& records);

    // Load operations
    std::vector<Vehicle> loadVehicles();
    std::vector<MaintenanceType> loadMaintenanceTypes();
    std::vector<MaintenanceSchedule> loadSchedules();
    std::vector<ServiceRecord> loadServiceRecords();
    bool loadAllData(std::vector<Vehicle>& vehicles,
                     std::vector<MaintenanceType>& types,
                     std::vector<MaintenanceSchedule>& schedules,
                     std::vector<ServiceRecord>& records);

    // Backup operations
    bool backupData();
    bool backupFile(const std::string& sourceFile);
    std::string generateBackupFilename(const std::string& originalFile) const;
    bool restoreData(const std::string& backupTimestamp);
    std::vector<std::string> listBackups() const;
    bool deleteOldBackups(int keepCount);

    // File utilities
    bool fileExists(const std::string& filename) const;
    bool copyFile(const std::string& source, const std::string& dest);
    bool deleteFile(const std::string& filename);
    bool createDirectory(const std::string& path);
    long getFileSize(const std::string& filename) const;

    // Validation
    bool validateFilePath(const std::string& path) const;
    bool checkFilePermissions(const std::string& filename) const;
    bool preventPathTraversal(const std::string& filename) const;

    // CSV Export
    bool exportToCSV(const std::vector<ServiceRecord>& records, const std::string& filename);
    bool exportVehiclesToCSV(const std::vector<Vehicle>& vehicles, const std::string& filename);
    bool exportSchedulesToCSV(const std::vector<MaintenanceSchedule>& schedules, const std::string& filename);
};

#endif // FILEMANAGER_H

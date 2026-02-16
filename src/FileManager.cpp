#include "FileManager.h"
#include "DataParser.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif

// Static members
FileManager* FileManager::instance = nullptr;
const std::string FileManager::VEHICLES_FILE = "vehicles.dat";
const std::string FileManager::TYPES_FILE = "types.dat";
const std::string FileManager::SCHEDULES_FILE = "schedules.dat";
const std::string FileManager::HISTORY_FILE = "history.dat";

// Constructor
FileManager::FileManager()
    : dataDirectory("data"), backupDirectory("backups") {}

// Singleton access
FileManager* FileManager::getInstance() {
    if (instance == nullptr) {
        instance = new FileManager();
    }
    return instance;
}

void FileManager::destroyInstance() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

// Directory management
void FileManager::setDataDirectory(const std::string& dir) {
    dataDirectory = dir;
}

void FileManager::setBackupDirectory(const std::string& dir) {
    backupDirectory = dir;
}

bool FileManager::ensureDataDirectory() {
    return createDirectory(dataDirectory);
}

bool FileManager::ensureBackupDirectory() {
    return createDirectory(backupDirectory);
}

// File path helpers
std::string FileManager::getVehiclesFilePath() const {
    return dataDirectory + "/" + VEHICLES_FILE;
}

std::string FileManager::getTypesFilePath() const {
    return dataDirectory + "/" + TYPES_FILE;
}

std::string FileManager::getSchedulesFilePath() const {
    return dataDirectory + "/" + SCHEDULES_FILE;
}

std::string FileManager::getHistoryFilePath() const {
    return dataDirectory + "/" + HISTORY_FILE;
}

// Save operations
bool FileManager::saveVehicles(const std::vector<Vehicle>& vehicles) {
    ensureDataDirectory();
    std::string content = DataParser::serializeVehicles(vehicles);

    std::ofstream file(getVehiclesFilePath());
    if (!file.is_open()) return false;

    file << content;
    file.close();
    return true;
}

bool FileManager::saveMaintenanceTypes(const std::vector<MaintenanceType>& types) {
    ensureDataDirectory();
    std::string content = DataParser::serializeMaintenanceTypes(types);

    std::ofstream file(getTypesFilePath());
    if (!file.is_open()) return false;

    file << content;
    file.close();
    return true;
}

bool FileManager::saveSchedules(const std::vector<MaintenanceSchedule>& schedules) {
    ensureDataDirectory();
    std::string content = DataParser::serializeSchedules(schedules);

    std::ofstream file(getSchedulesFilePath());
    if (!file.is_open()) return false;

    file << content;
    file.close();
    return true;
}

bool FileManager::saveServiceRecords(const std::vector<ServiceRecord>& records) {
    ensureDataDirectory();
    std::string content = DataParser::serializeServiceRecords(records);

    std::ofstream file(getHistoryFilePath());
    if (!file.is_open()) return false;

    file << content;
    file.close();
    return true;
}

bool FileManager::saveAllData(const std::vector<Vehicle>& vehicles,
                               const std::vector<MaintenanceType>& types,
                               const std::vector<MaintenanceSchedule>& schedules,
                               const std::vector<ServiceRecord>& records) {
    bool success = true;
    success = saveVehicles(vehicles) && success;
    success = saveMaintenanceTypes(types) && success;
    success = saveSchedules(schedules) && success;
    success = saveServiceRecords(records) && success;
    return success;
}

// Load operations
std::vector<Vehicle> FileManager::loadVehicles() {
    std::string filepath = getVehiclesFilePath();
    if (!fileExists(filepath)) {
        return std::vector<Vehicle>();
    }

    std::ifstream file(filepath);
    if (!file.is_open()) {
        return std::vector<Vehicle>();
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return DataParser::parseVehicles(buffer.str());
}

std::vector<MaintenanceType> FileManager::loadMaintenanceTypes() {
    std::string filepath = getTypesFilePath();
    if (!fileExists(filepath)) {
        return std::vector<MaintenanceType>();
    }

    std::ifstream file(filepath);
    if (!file.is_open()) {
        return std::vector<MaintenanceType>();
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return DataParser::parseMaintenanceTypes(buffer.str());
}

std::vector<MaintenanceSchedule> FileManager::loadSchedules() {
    std::string filepath = getSchedulesFilePath();
    if (!fileExists(filepath)) {
        return std::vector<MaintenanceSchedule>();
    }

    std::ifstream file(filepath);
    if (!file.is_open()) {
        return std::vector<MaintenanceSchedule>();
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return DataParser::parseSchedules(buffer.str());
}

std::vector<ServiceRecord> FileManager::loadServiceRecords() {
    std::string filepath = getHistoryFilePath();
    if (!fileExists(filepath)) {
        return std::vector<ServiceRecord>();
    }

    std::ifstream file(filepath);
    if (!file.is_open()) {
        return std::vector<ServiceRecord>();
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return DataParser::parseServiceRecords(buffer.str());
}

bool FileManager::loadAllData(std::vector<Vehicle>& vehicles,
                               std::vector<MaintenanceType>& types,
                               std::vector<MaintenanceSchedule>& schedules,
                               std::vector<ServiceRecord>& records) {
    vehicles = loadVehicles();
    types = loadMaintenanceTypes();
    schedules = loadSchedules();
    records = loadServiceRecords();
    return true;
}

// Backup operations
bool FileManager::backupData() {
    ensureBackupDirectory();

    std::string timestamp = generateBackupFilename("");

    bool success = true;
    success = backupFile(getVehiclesFilePath()) && success;
    success = backupFile(getTypesFilePath()) && success;
    success = backupFile(getSchedulesFilePath()) && success;
    success = backupFile(getHistoryFilePath()) && success;

    return success;
}

bool FileManager::backupFile(const std::string& sourceFile) {
    if (!fileExists(sourceFile)) return true;  // Nothing to backup

    std::string backupPath = backupDirectory + "/" + generateBackupFilename(sourceFile);
    return copyFile(sourceFile, backupPath);
}

std::string FileManager::generateBackupFilename(const std::string& originalFile) const {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(4) << (localTime->tm_year + 1900)
        << std::setw(2) << (localTime->tm_mon + 1)
        << std::setw(2) << localTime->tm_mday << "_"
        << std::setw(2) << localTime->tm_hour
        << std::setw(2) << localTime->tm_min
        << std::setw(2) << localTime->tm_sec;

    if (!originalFile.empty()) {
        // Extract filename from path
        size_t lastSlash = originalFile.find_last_of("/\\");
        std::string filename = (lastSlash != std::string::npos)
                              ? originalFile.substr(lastSlash + 1)
                              : originalFile;

        // Insert timestamp before extension
        size_t dotPos = filename.find_last_of('.');
        if (dotPos != std::string::npos) {
            return filename.substr(0, dotPos) + "_" + oss.str() + filename.substr(dotPos);
        }
        return filename + "_" + oss.str();
    }

    return oss.str();
}

bool FileManager::restoreData(const std::string& backupTimestamp) {
    // Find backup files with matching timestamp
    std::string vehiclesBackup = backupDirectory + "/vehicles_" + backupTimestamp + ".dat";
    std::string typesBackup = backupDirectory + "/types_" + backupTimestamp + ".dat";
    std::string schedulesBackup = backupDirectory + "/schedules_" + backupTimestamp + ".dat";
    std::string historyBackup = backupDirectory + "/history_" + backupTimestamp + ".dat";

    bool success = true;
    if (fileExists(vehiclesBackup)) {
        success = copyFile(vehiclesBackup, getVehiclesFilePath()) && success;
    }
    if (fileExists(typesBackup)) {
        success = copyFile(typesBackup, getTypesFilePath()) && success;
    }
    if (fileExists(schedulesBackup)) {
        success = copyFile(schedulesBackup, getSchedulesFilePath()) && success;
    }
    if (fileExists(historyBackup)) {
        success = copyFile(historyBackup, getHistoryFilePath()) && success;
    }

    return success;
}

std::vector<std::string> FileManager::listBackups() const {
    std::vector<std::string> backups;
    // Note: Simplified implementation - in a real system, use directory iteration
    // For now, return empty list
    return backups;
}

bool FileManager::deleteOldBackups(int keepCount) {
    // Simplified implementation
    return true;
}

// File utilities
bool FileManager::fileExists(const std::string& filename) const {
    std::ifstream file(filename);
    return file.good();
}

bool FileManager::copyFile(const std::string& source, const std::string& dest) {
    std::ifstream src(source, std::ios::binary);
    if (!src.is_open()) return false;

    std::ofstream dst(dest, std::ios::binary);
    if (!dst.is_open()) return false;

    dst << src.rdbuf();
    return true;
}

bool FileManager::deleteFile(const std::string& filename) {
    return std::remove(filename.c_str()) == 0;
}

bool FileManager::createDirectory(const std::string& path) {
    struct stat info;
    if (stat(path.c_str(), &info) == 0) {
        return (info.st_mode & S_IFDIR) != 0;
    }
    return mkdir(path.c_str(), 0755) == 0;
}

long FileManager::getFileSize(const std::string& filename) const {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return -1;
    return static_cast<long>(file.tellg());
}

// Validation
bool FileManager::validateFilePath(const std::string& path) const {
    // Check for path traversal attempts
    if (path.find("..") != std::string::npos) return false;

    // Check for absolute paths
    if (path.length() > 0 && (path[0] == '/' || path[0] == '\\')) return false;
    if (path.length() > 1 && path[1] == ':') return false;

    return true;
}

bool FileManager::checkFilePermissions(const std::string& filename) const {
    // Try to open for reading and writing
    std::fstream file(filename, std::ios::in | std::ios::out);
    return file.is_open();
}

bool FileManager::preventPathTraversal(const std::string& filename) const {
    return filename.find("..") == std::string::npos;
}

// CSV Export
bool FileManager::exportToCSV(const std::vector<ServiceRecord>& records, const std::string& filename) {
    if (!validateFilePath(filename)) return false;

    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << DataParser::createServiceRecordCSVHeader() << "\n";
    for (const auto& record : records) {
        file << DataParser::toCSVRow(record) << "\n";
    }

    file.close();
    return true;
}

bool FileManager::exportVehiclesToCSV(const std::vector<Vehicle>& vehicles, const std::string& filename) {
    if (!validateFilePath(filename)) return false;

    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << DataParser::createVehicleCSVHeader() << "\n";
    for (const auto& vehicle : vehicles) {
        file << DataParser::toCSVRow(vehicle) << "\n";
    }

    file.close();
    return true;
}

bool FileManager::exportSchedulesToCSV(const std::vector<MaintenanceSchedule>& schedules, const std::string& filename) {
    if (!validateFilePath(filename)) return false;

    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << DataParser::createScheduleCSVHeader() << "\n";
    for (const auto& schedule : schedules) {
        file << DataParser::toCSVRow(schedule) << "\n";
    }

    file.close();
    return true;
}

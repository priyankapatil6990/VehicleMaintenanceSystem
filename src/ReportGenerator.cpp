#include "ReportGenerator.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Constructor
ReportGenerator::ReportGenerator() {}

// Report Generation
ReportData ReportGenerator::generateServiceSummary(int vehicleId,
                                                    MaintenanceManager& maintenanceManager,
                                                    VehicleManager& vehicleManager) {
    ReportData data;
    data.vehicleId = vehicleId;
    data.reportGeneratedDate = Date::getCurrentDate();

    const Vehicle* vehicle = vehicleManager.getVehicle(vehicleId);
    if (vehicle) {
        data.vehicleInfo = vehicle->getDisplayInfo();
    }

    std::vector<ServiceRecord> history = maintenanceManager.getVehicleHistory(vehicleId);

    data.totalServices = static_cast<int>(history.size());
    data.totalCost = calculateTotalCost(history);
    data.averageCost = calculateAverageCost(history);
    data.costByType = calculateCostByType(history, maintenanceManager);
    data.countByType = calculateCountByType(history, maintenanceManager);
    data.mostCommonService = identifyMostCommonService(history, maintenanceManager);

    // Find first and last service dates
    if (!history.empty()) {
        std::vector<ServiceRecord> sorted = maintenanceManager.sortHistoryByDate(history, true);
        data.firstService = sorted.front().getServiceDate();
        data.lastService = sorted.back().getServiceDate();
    }

    return data;
}

ReportData ReportGenerator::generateCostAnalysis(int vehicleId,
                                                  const Date& startDate, const Date& endDate,
                                                  MaintenanceManager& maintenanceManager,
                                                  VehicleManager& vehicleManager) {
    ReportData data;
    data.vehicleId = vehicleId;
    data.reportGeneratedDate = Date::getCurrentDate();
    data.firstService = startDate;
    data.lastService = endDate;

    const Vehicle* vehicle = vehicleManager.getVehicle(vehicleId);
    if (vehicle) {
        data.vehicleInfo = vehicle->getDisplayInfo();
    }

    std::vector<ServiceRecord> history = maintenanceManager.getVehicleHistory(vehicleId);
    std::vector<ServiceRecord> filtered = maintenanceManager.filterByDateRange(history, startDate, endDate);

    data.totalServices = static_cast<int>(filtered.size());
    data.totalCost = calculateTotalCost(filtered);
    data.averageCost = calculateAverageCost(filtered);
    data.costByType = calculateCostByType(filtered, maintenanceManager);
    data.countByType = calculateCountByType(filtered, maintenanceManager);
    data.mostCommonService = identifyMostCommonService(filtered, maintenanceManager);

    return data;
}

// Helper comparison functions for C++11 compatibility
static bool compareIntPairDesc(const std::pair<std::string, int>& a,
                                const std::pair<std::string, int>& b) {
    return a.second > b.second;
}

static bool compareIntPairAsc(const std::pair<std::string, int>& a,
                               const std::pair<std::string, int>& b) {
    return a.second < b.second;
}

static bool compareFloatPairDesc(const std::pair<std::string, float>& a,
                                  const std::pair<std::string, float>& b) {
    return a.second > b.second;
}

std::string ReportGenerator::generateMaintenanceFrequency(int vehicleId,
                                                          MaintenanceManager& maintenanceManager,
                                                          VehicleManager& vehicleManager) {
    std::ostringstream oss;

    const Vehicle* vehicle = vehicleManager.getVehicle(vehicleId);
    if (!vehicle) {
        return "Vehicle not found.";
    }

    oss << "Maintenance Frequency Report\n";
    oss << "Vehicle: " << vehicle->getDisplayInfo() << "\n";
    oss << std::string(50, '-') << "\n\n";

    std::vector<ServiceRecord> history = maintenanceManager.getVehicleHistory(vehicleId);
    std::map<std::string, int> countByType = calculateCountByType(history, maintenanceManager);

    if (countByType.empty()) {
        oss << "No service history available.\n";
        return oss.str();
    }

    // Sort by count (descending)
    std::vector<std::pair<std::string, int> > sorted(countByType.begin(), countByType.end());
    std::sort(sorted.begin(), sorted.end(), compareIntPairDesc);

    oss << std::left << std::setw(30) << "Service Type"
        << std::right << std::setw(10) << "Count" << "\n";
    oss << std::string(40, '-') << "\n";

    for (size_t i = 0; i < sorted.size(); ++i) {
        oss << std::left << std::setw(30) << sorted[i].first
            << std::right << std::setw(10) << sorted[i].second << "\n";
    }

    return oss.str();
}

// Calculations
float ReportGenerator::calculateTotalCost(const std::vector<ServiceRecord>& records) const {
    float total = 0.0f;
    for (size_t i = 0; i < records.size(); ++i) {
        total += records[i].getActualCost();
    }
    return total;
}

float ReportGenerator::calculateAverageCost(const std::vector<ServiceRecord>& records) const {
    if (records.empty()) return 0.0f;
    return calculateTotalCost(records) / static_cast<float>(records.size());
}

std::map<std::string, float> ReportGenerator::calculateCostByType(
    const std::vector<ServiceRecord>& records,
    MaintenanceManager& maintenanceManager) const {

    std::map<std::string, float> result;

    for (size_t i = 0; i < records.size(); ++i) {
        const MaintenanceType* type = maintenanceManager.getMaintenanceType(records[i].getMaintenanceTypeId());
        std::string typeName = type ? type->getName() : "Unknown";
        result[typeName] += records[i].getActualCost();
    }

    return result;
}

std::map<std::string, int> ReportGenerator::calculateCountByType(
    const std::vector<ServiceRecord>& records,
    MaintenanceManager& maintenanceManager) const {

    std::map<std::string, int> result;

    for (size_t i = 0; i < records.size(); ++i) {
        const MaintenanceType* type = maintenanceManager.getMaintenanceType(records[i].getMaintenanceTypeId());
        std::string typeName = type ? type->getName() : "Unknown";
        result[typeName]++;
    }

    return result;
}

std::string ReportGenerator::identifyMostCommonService(
    const std::vector<ServiceRecord>& records,
    MaintenanceManager& maintenanceManager) const {

    std::map<std::string, int> countByType = calculateCountByType(records, maintenanceManager);

    if (countByType.empty()) {
        return "N/A";
    }

    std::map<std::string, int>::const_iterator maxIt = std::max_element(
        countByType.begin(), countByType.end(), compareIntPairAsc);

    return maxIt->first;
}

// Formatting
std::string ReportGenerator::formatReport(const ReportData& data) const {
    std::ostringstream oss;

    oss << "\n" << std::string(60, '=') << "\n";
    oss << "                SERVICE SUMMARY REPORT\n";
    oss << std::string(60, '=') << "\n\n";

    oss << "Vehicle: " << data.vehicleInfo << "\n";
    oss << "Report Generated: " << data.reportGeneratedDate.toString() << "\n";
    oss << std::string(60, '-') << "\n\n";

    oss << "OVERVIEW\n";
    oss << std::string(40, '-') << "\n";
    oss << "Total Services: " << data.totalServices << "\n";
    oss << "Total Cost: $" << std::fixed << std::setprecision(2) << data.totalCost << "\n";
    oss << "Average Cost per Service: $" << std::fixed << std::setprecision(2) << data.averageCost << "\n";
    oss << "Most Common Service: " << data.mostCommonService << "\n";

    if (data.totalServices > 0) {
        oss << "First Service: " << data.firstService.toString() << "\n";
        oss << "Last Service: " << data.lastService.toString() << "\n";
    }

    oss << "\n" << formatCostBreakdown(data.costByType);
    oss << "\n" << formatServiceFrequency(data.countByType);

    oss << "\n" << std::string(60, '=') << "\n";

    return oss.str();
}

std::string ReportGenerator::formatCostBreakdown(const std::map<std::string, float>& costByType) const {
    std::ostringstream oss;

    oss << "COST BREAKDOWN BY SERVICE TYPE\n";
    oss << std::string(40, '-') << "\n";

    if (costByType.empty()) {
        oss << "No data available.\n";
        return oss.str();
    }

    // Sort by cost (descending)
    std::vector<std::pair<std::string, float> > sorted(costByType.begin(), costByType.end());
    std::sort(sorted.begin(), sorted.end(), compareFloatPairDesc);

    oss << std::left << std::setw(30) << "Service Type"
        << std::right << std::setw(12) << "Total Cost" << "\n";
    oss << std::string(42, '-') << "\n";

    for (size_t i = 0; i < sorted.size(); ++i) {
        oss << std::left << std::setw(30) << sorted[i].first
            << std::right << "$" << std::setw(11) << std::fixed << std::setprecision(2) << sorted[i].second << "\n";
    }

    return oss.str();
}

std::string ReportGenerator::formatServiceFrequency(const std::map<std::string, int>& countByType) const {
    std::ostringstream oss;

    oss << "SERVICE FREQUENCY\n";
    oss << std::string(40, '-') << "\n";

    if (countByType.empty()) {
        oss << "No data available.\n";
        return oss.str();
    }

    // Sort by count (descending)
    std::vector<std::pair<std::string, int> > sorted(countByType.begin(), countByType.end());
    std::sort(sorted.begin(), sorted.end(), compareIntPairDesc);

    oss << std::left << std::setw(30) << "Service Type"
        << std::right << std::setw(10) << "Count" << "\n";
    oss << std::string(40, '-') << "\n";

    for (size_t i = 0; i < sorted.size(); ++i) {
        oss << std::left << std::setw(30) << sorted[i].first
            << std::right << std::setw(10) << sorted[i].second << "\n";
    }

    return oss.str();
}

// Export
std::string ReportGenerator::exportReportToCSV(const ReportData& data) const {
    std::ostringstream oss;

    oss << "Vehicle Maintenance Summary Report\n";
    oss << "Vehicle," << data.vehicleInfo << "\n";
    oss << "Report Date," << data.reportGeneratedDate.toString() << "\n";
    oss << "\n";
    oss << "Metric,Value\n";
    oss << "Total Services," << data.totalServices << "\n";
    oss << "Total Cost," << std::fixed << std::setprecision(2) << data.totalCost << "\n";
    oss << "Average Cost," << std::fixed << std::setprecision(2) << data.averageCost << "\n";
    oss << "Most Common Service," << data.mostCommonService << "\n";
    oss << "\n";
    oss << "Cost By Type\n";
    oss << "Service Type,Cost\n";

    for (std::map<std::string, float>::const_iterator it = data.costByType.begin();
         it != data.costByType.end(); ++it) {
        oss << it->first << "," << std::fixed << std::setprecision(2) << it->second << "\n";
    }

    oss << "\n";
    oss << "Service Frequency\n";
    oss << "Service Type,Count\n";

    for (std::map<std::string, int>::const_iterator it = data.countByType.begin();
         it != data.countByType.end(); ++it) {
        oss << it->first << "," << it->second << "\n";
    }

    return oss.str();
}

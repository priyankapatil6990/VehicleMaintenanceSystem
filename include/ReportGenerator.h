#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <vector>
#include <map>
#include <string>
#include "ServiceRecord.h"
#include "MaintenanceManager.h"
#include "VehicleManager.h"
#include "Date.h"

struct ReportData {
    int vehicleId;
    std::string vehicleInfo;
    int totalServices;
    float totalCost;
    float averageCost;
    std::map<std::string, float> costByType;
    std::map<std::string, int> countByType;
    std::string mostCommonService;
    Date firstService;
    Date lastService;
    Date reportGeneratedDate;
};

class ReportGenerator {
public:
    // Constructor
    ReportGenerator();

    // Report Generation
    ReportData generateServiceSummary(int vehicleId,
                                      MaintenanceManager& maintenanceManager,
                                      VehicleManager& vehicleManager);

    ReportData generateCostAnalysis(int vehicleId,
                                    const Date& startDate, const Date& endDate,
                                    MaintenanceManager& maintenanceManager,
                                    VehicleManager& vehicleManager);

    std::string generateMaintenanceFrequency(int vehicleId,
                                              MaintenanceManager& maintenanceManager,
                                              VehicleManager& vehicleManager);

    // Calculations
    float calculateTotalCost(const std::vector<ServiceRecord>& records) const;
    float calculateAverageCost(const std::vector<ServiceRecord>& records) const;
    std::map<std::string, float> calculateCostByType(const std::vector<ServiceRecord>& records,
                                                      MaintenanceManager& maintenanceManager) const;
    std::map<std::string, int> calculateCountByType(const std::vector<ServiceRecord>& records,
                                                     MaintenanceManager& maintenanceManager) const;
    std::string identifyMostCommonService(const std::vector<ServiceRecord>& records,
                                          MaintenanceManager& maintenanceManager) const;

    // Formatting
    std::string formatReport(const ReportData& data) const;
    std::string formatCostBreakdown(const std::map<std::string, float>& costByType) const;
    std::string formatServiceFrequency(const std::map<std::string, int>& countByType) const;

    // Export
    std::string exportReportToCSV(const ReportData& data) const;
};

#endif // REPORTGENERATOR_H

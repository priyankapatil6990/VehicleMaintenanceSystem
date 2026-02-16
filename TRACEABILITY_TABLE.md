# Requirements Traceability Matrix - Tabular Format
# Vehicle Maintenance Reminder System

**Document Version**: 1.0
**Last Updated**: January 26, 2026

---

## 1. VEHICLE MANAGEMENT REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-1.1 | Add new vehicle with details | Business Logic | Vehicle Manager | VehicleManager | `addVehicle(Vehicle v)`<br>`generateVehicleId()`<br>`saveVehicles()` | Vehicle<br>InputValidator<br>FileManager<br>UIManager |
| | | Data Model | Vehicle | Vehicle | `Vehicle(string, string, int, string)`<br>`setVehicleId(int)`<br>`setPurchaseDate(Date)`<br>`setCurrentMileage(int)` | Date |
| | | Presentation | UI Manager | UIManager | `promptVehicleDetails()`<br>`displayConfirmation(string)` | Menu |
| | | Presentation | Input Validator | InputValidator | `validateInteger(string)`<br>`validateVIN(string)`<br>`validateDate(string)` | - |
| | | Persistence | File Manager | FileManager | `saveVehicles(vector<Vehicle>, string)` | DataParser |
| **FR-1.2** | **Update vehicle information** | **Business Logic** | **Vehicle Manager** | **VehicleManager** | `updateVehicle(int, Vehicle)`<br>`getVehicle(int)`<br>`vehicleExists(int)` | **Vehicle**<br>**InputValidator**<br>**FileManager** |
| | | Data Model | Vehicle | Vehicle | `setMake(string)`<br>`setModel(string)`<br>`setYear(int)`<br>`setVIN(string)` | - |
| | | Presentation | UI Manager | UIManager | `displayVehicleList(vector<Vehicle>)`<br>`promptUpdateFields()` | - |
| **FR-1.3** | **Delete vehicle** | **Business Logic** | **Vehicle Manager** | **VehicleManager** | `deleteVehicle(int)`<br>`vehicleExists(int)` | **MaintenanceManager**<br>**FileManager** |
| | | Business Logic | Maintenance Manager | MaintenanceManager | `deleteVehicleSchedules(int)`<br>`deleteVehicleHistory(int)` | - |
| | | Persistence | File Manager | FileManager | `backupData()`<br>`saveVehicles()`<br>`saveSchedules()`<br>`saveHistory()` | - |
| | | Presentation | UI Manager | UIManager | `confirmDeletion(string)`<br>`displayWarning(string)` | - |
| **FR-1.4** | **Display list of vehicles** | **Business Logic** | **Vehicle Manager** | **VehicleManager** | `getAllVehicles()`<br>`getVehicleCount()` | **Vehicle** |
| | | Data Model | Vehicle | Vehicle | `getDisplayInfo()`<br>`toString()` | - |
| | | Presentation | UI Manager | UIManager | `displayVehicleList(vector<Vehicle>)`<br>`formatVehicleTable()`<br>`displayHeader()`<br>`displayVehicleRow(Vehicle)` | - |
| **FR-1.5** | **Update current mileage** | **Business Logic** | **Vehicle Manager** | **VehicleManager** | `updateMileage(int, int)`<br>`getVehicle(int)` | **Vehicle**<br>**ReminderManager**<br>**FileManager** |
| | | Data Model | Vehicle | Vehicle | `updateMileage(int)`<br>`getCurrentMileage()` | - |
| | | Presentation | Input Validator | InputValidator | `validateMileage(int)` | - |
| | | Presentation | UI Manager | UIManager | `promptMileageUpdate()`<br>`displayMileageWarning()` | - |

---

## 2. MAINTENANCE TYPE MANAGEMENT REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-2.1 | Support predefined maintenance types | Business Logic | Maintenance Manager | MaintenanceManager | `loadDefaultMaintenanceTypes()`<br>`initializeMaintenanceTypes()`<br>`getMaintenanceType(int)`<br>`getAllMaintenanceTypes()` | MaintenanceType<br>FileManager |
| | | Data Model | MaintenanceType | MaintenanceType | `MaintenanceType(string, int, int)`<br>`createOilChange()`<br>`createTireRotation()`<br>`createBrakeInspection()`<br>`createBatteryCheck()`<br>`createAirFilterReplacement()`<br>`createTransmissionService()`<br>`createCoolantFlush()`<br>`createGeneralInspection()` | - |
| **FR-2.2** | **Add custom maintenance types** | **Business Logic** | **Maintenance Manager** | **MaintenanceManager** | `addMaintenanceType(MaintenanceType)`<br>`generateTypeId()`<br>`typeExists(string)` | **MaintenanceType**<br>**InputValidator**<br>**FileManager** |
| | | Data Model | MaintenanceType | MaintenanceType | `MaintenanceType()`<br>`setName(string)`<br>`setDescription(string)`<br>`setMileageInterval(int)`<br>`setTimeInterval(int)`<br>`setEstimatedCost(float)` | - |
| | | Presentation | UI Manager | UIManager | `promptMaintenanceTypeDetails()` | - |
| | | Presentation | Input Validator | InputValidator | `validateInteger()`<br>`validateFloat()` | - |
| **FR-2.3** | **Maintenance type properties** | **Data Model** | **MaintenanceType** | **MaintenanceType** | `getTypeId()`<br>`getName()`<br>`getDescription()`<br>`getMileageInterval()`<br>`getTimeInterval()`<br>`getEstimatedCost()`<br>`toString()`<br>`validate()` | - |

---

## 3. MAINTENANCE SCHEDULING REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-3.1 | Schedule maintenance for vehicle | Business Logic | Maintenance Manager | MaintenanceManager | `scheduleMaintenance(int, int)`<br>`generateScheduleId()`<br>`validateSchedule(int, int)`<br>`getLastServiceDate(int, int)` | MaintenanceSchedule<br>DateCalculator<br>VehicleManager<br>FileManager |
| | | Business Logic | Date Calculator | DateCalculator | `calculateNextDueDate(Date, int)`<br>`calculateNextDueMileage(int, int)` | Date |
| | | Data Model | MaintenanceSchedule | MaintenanceSchedule | `MaintenanceSchedule()`<br>`setVehicleId(int)`<br>`setMaintenanceTypeId(int)`<br>`setDueDate(Date)`<br>`setDueMileage(int)`<br>`setStatus(Status)`<br>`setEstimatedCost(float)` | - |
| | | Presentation | UI Manager | UIManager | `displayVehicleSelection()`<br>`displayMaintenanceTypeSelection()`<br>`displayScheduleConfirmation(MaintenanceSchedule)` | - |
| **FR-3.2** | **Schedule properties** | **Data Model** | **MaintenanceSchedule** | **MaintenanceSchedule** | `getScheduleId()`<br>`getVehicleId()`<br>`getMaintenanceTypeId()`<br>`getDueDate()`<br>`getDueMileage()`<br>`getStatus()`<br>`getEstimatedCost()`<br>`updateStatus(Status)`<br>`toString()` | **Status enum** |
| **FR-3.3** | **Auto calculate due dates** | **Business Logic** | **Date Calculator** | **DateCalculator** | `calculateNextDueDate(Date, int)`<br>`calculateNextDueMileage(int, int)`<br>`addDays(Date, int)` | **Date**<br>**MaintenanceManager**<br>**MaintenanceType** |
| | | Data Model | Date | Date | `addDays(int)`<br>`operator+(int)` | - |
| | | Business Logic | Maintenance Manager | MaintenanceManager | `getLastServiceDate(int, int)`<br>`determineEarliestDue(Date, int)` | - |
| **FR-3.4** | **Mark maintenance completed** | **Business Logic** | **Maintenance Manager** | **MaintenanceManager** | `completeMaintenance(int, ServiceRecord)`<br>`getSchedule(int)`<br>`addServiceRecord(ServiceRecord)`<br>`scheduleNextOccurrence(int, int)` | **MaintenanceSchedule**<br>**ServiceRecord**<br>**FileManager**<br>**DateCalculator** |
| | | Data Model | MaintenanceSchedule | MaintenanceSchedule | `updateStatus(Status::COMPLETED)`<br>`getVehicleId()`<br>`getMaintenanceTypeId()` | - |
| | | Data Model | ServiceRecord | ServiceRecord | `ServiceRecord()`<br>`setVehicleId(int)`<br>`setMaintenanceTypeId(int)`<br>`setServiceDate(Date)`<br>`setServiceMileage(int)`<br>`setServiceProvider(string)`<br>`setActualCost(float)`<br>`setNotes(string)` | - |
| | | Presentation | UI Manager | UIManager | `displayPendingMaintenance()`<br>`promptServiceDetails()` | - |
| **FR-3.5** | **Reschedule maintenance** | **Business Logic** | **Maintenance Manager** | **MaintenanceManager** | `rescheduleMaintenance(int, Date)`<br>`rescheduleMaintenance(int, int)`<br>`getSchedule(int)` | **MaintenanceSchedule**<br>**DateCalculator**<br>**InputValidator**<br>**FileManager** |
| | | Data Model | MaintenanceSchedule | MaintenanceSchedule | `setDueDate(Date)`<br>`setDueMileage(int)`<br>`updateStatus(Status::PENDING)` | - |
| | | Business Logic | Date Calculator | DateCalculator | `isValidFutureDate(Date)` | - |
| | | Presentation | UI Manager | UIManager | `promptNewDueDate()`<br>`displayRescheduleConfirmation()` | - |

---

## 4. REMINDER SYSTEM REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-4.1 | Check maintenance on startup | Business Logic | Reminder Manager | ReminderManager | `checkAllReminders()`<br>`checkUpcoming(Date, int)`<br>`checkOverdue(Date)`<br>`generateReminders(vector<Schedule>, vector<Vehicle>)` | MaintenanceManager<br>VehicleManager<br>DateCalculator<br>Date |
| | | Business Logic | Date Calculator | DateCalculator | `daysBetween(Date, Date)`<br>`isOverdue(Date, Date)` | - |
| | | Data Model | Date | Date | `getCurrentDate()`<br>`operator<(Date)` | - |
| | | Application | Application | Application | `initialize()`<br>`displayStartupReminders()` | - |
| **FR-4.2** | **Display overdue & upcoming** | **Business Logic** | **Reminder Manager** | **ReminderManager** | `checkUpcoming(Date, int)`<br>`checkUpcomingByMileage(int)`<br>`checkOverdue(Date)`<br>`checkOverdueByMileage()`<br>`categorizeReminders(vector<Reminder>)` | **Reminder**<br>**MaintenanceSchedule**<br>**Vehicle**<br>**DateCalculator** |
| | | Business Logic | Date Calculator | DateCalculator | `daysBetween(Date, Date)`<br>`isWithinDays(Date, Date, int)`<br>`isOverdue(Date, Date)` | - |
| | | Data Model | Reminder | Reminder | `Reminder(MaintenanceSchedule, Vehicle)`<br>`getPriority()`<br>`getDaysUntilDue()`<br>`getMilesUntilDue()`<br>`isOverdue()` | - |
| | | Presentation | UI Manager | UIManager | `displayReminders(vector<Reminder>)`<br>`displayOverdueReminders(vector<Reminder>)`<br>`displayUpcomingReminders(vector<Reminder>)`<br>`formatReminderTable()` | - |
| **FR-4.3** | **Reminder display info** | **Data Model** | **Reminder** | **Reminder** | `getVehicleIdentification()`<br>`getMaintenanceTypeName()`<br>`getDaysUntilDue()`<br>`getMilesUntilDue()`<br>`getPriority()`<br>`toString()` | **Vehicle**<br>**MaintenanceType**<br>**MaintenanceSchedule**<br>**Priority enum** |
| | | Business Logic | Reminder Manager | ReminderManager | `prioritizeReminders(vector<Reminder>)`<br>`calculatePriority(Reminder)` | - |
| | | Presentation | UI Manager | UIManager | `displayReminderRow(Reminder)`<br>`formatPriority(Priority)` | - |

---

## 5. SERVICE HISTORY REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-5.1 | Maintain complete service history | Business Logic | Maintenance Manager | MaintenanceManager | `addServiceRecord(ServiceRecord)`<br>`getVehicleHistory(int)`<br>`getAllServiceRecords()`<br>`deleteServiceRecord(int)`<br>`generateRecordId()` | ServiceRecord<br>FileManager |
| | | Persistence | File Manager | FileManager | `saveServiceRecords(vector<ServiceRecord>, string)`<br>`loadServiceRecords(string)` | - |
| **FR-5.2** | **Service record properties** | **Data Model** | **ServiceRecord** | **ServiceRecord** | `ServiceRecord()`<br>`getRecordId()`<br>`getVehicleId()`<br>`getMaintenanceTypeId()`<br>`getServiceDate()`<br>`getServiceMileage()`<br>`getServiceProvider()`<br>`getActualCost()`<br>`getNotes()`<br>`setVehicleId(int)`<br>`setMaintenanceTypeId(int)`<br>`setServiceDate(Date)`<br>`setServiceMileage(int)`<br>`setServiceProvider(string)`<br>`setActualCost(float)`<br>`setNotes(string)`<br>`getFormattedRecord()`<br>`toString()`<br>`validate()` | - |
| **FR-5.3** | **View history by vehicle** | **Business Logic** | **Maintenance Manager** | **MaintenanceManager** | `getVehicleHistory(int)`<br>`sortHistoryByDate(vector<ServiceRecord>)`<br>`sortHistoryByMileage(vector<ServiceRecord>)`<br>`getMaintenanceType(int)` | **ServiceRecord**<br>**VehicleManager**<br>**MaintenanceType** |
| | | Presentation | UI Manager | UIManager | `displayServiceHistory(vector<ServiceRecord>)`<br>`displayVehicleList()`<br>`formatHistoryTable()`<br>`displayHistoryHeader()`<br>`displayHistoryRow(ServiceRecord)` | - |
| **FR-5.4** | **Filter service history** | **Business Logic** | **Maintenance Manager** | **MaintenanceManager** | `filterByDateRange(vector<ServiceRecord>, Date, Date)`<br>`filterByMaintenanceType(vector<ServiceRecord>, int)`<br>`filterByCostRange(vector<ServiceRecord>, float, float)`<br>`applyFilters(vector<ServiceRecord>, FilterCriteria)` | **ServiceRecord**<br>**DateCalculator**<br>**FilterCriteria** |
| | | Business Logic | Date Calculator | DateCalculator | `isDateInRange(Date, Date, Date)` | - |
| | | Presentation | UI Manager | UIManager | `promptDateRange()`<br>`displayMaintenanceTypeSelection()`<br>`promptCostRange()`<br>`displayFilteredResults(vector<ServiceRecord>)` | - |
| **FR-5.5** | **Generate summary reports** | **Business Logic** | **Report Generator** | **ReportGenerator** | `generateServiceSummary(int)`<br>`generateCostAnalysis(int, DateRange)`<br>`generateMaintenanceFrequency(int)`<br>`calculateTotalCost(vector<ServiceRecord>)`<br>`calculateAverageCost(vector<ServiceRecord>)`<br>`calculateCostByType(vector<ServiceRecord>)`<br>`identifyMostCommonService(vector<ServiceRecord>)`<br>`formatReport(ReportData)` | **ServiceRecord**<br>**MaintenanceManager**<br>**VehicleManager**<br>**DateCalculator**<br>**ReportData** |
| | | Presentation | UI Manager | UIManager | `displayReport(ReportData)` | - |

---

## 6. DATA PERSISTENCE REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-6.1 | Save all data automatically | Persistence | File Manager | FileManager | `saveVehicles(vector<Vehicle>, string)`<br>`saveSchedules(vector<MaintenanceSchedule>, string)`<br>`saveServiceRecords(vector<ServiceRecord>, string)`<br>`saveMaintenanceTypes(vector<MaintenanceType>, string)`<br>`saveAllData()`<br>`autoSave()`<br>`checkFileAccess(string)`<br>`createDirectory(string)` | DataParser<br>VehicleManager<br>MaintenanceManager |
| | | Persistence | Data Parser | DataParser | `vehicleToString(Vehicle)`<br>`scheduleToString(MaintenanceSchedule)`<br>`serviceRecordToString(ServiceRecord)`<br>`maintenanceTypeToString(MaintenanceType)` | - |
| **FR-6.2** | **Load data on startup** | **Persistence** | **File Manager** | **FileManager** | `loadVehicles(string)`<br>`loadSchedules(string)`<br>`loadServiceRecords(string)`<br>`loadMaintenanceTypes(string)`<br>`loadAllData()`<br>`fileExists(string)`<br>`createDefaultData()` | **DataParser**<br>**DataValidator**<br>**Application** |
| | | Persistence | Data Parser | DataParser | `stringToVehicle(string)`<br>`stringToSchedule(string)`<br>`stringToServiceRecord(string)`<br>`stringToMaintenanceType(string)` | - |
| | | Application | Application | Application | `initialize()`<br>`handleLoadErrors()` | - |
| **FR-6.3** | **Export to CSV** | **Persistence** | **Data Parser** | **DataParser** | `exportToCSV(vector<ServiceRecord>, string)`<br>`exportVehiclesToCSV(vector<Vehicle>, string)`<br>`exportSchedulesToCSV(vector<Schedule>, string)`<br>`createCSVHeader(string)`<br>`toCSVRow(ServiceRecord)`<br>`toCSVRow(Vehicle)`<br>`toCSVRow(MaintenanceSchedule)`<br>`escapeCSVField(string)` | **FileManager**<br>**ServiceRecord**<br>**Vehicle** |
| | | Business Logic | Report Generator | ReportGenerator | `exportReport(ReportData, string)` | - |
| | | Presentation | UI Manager | UIManager | `promptExportFilename()`<br>`displayExportConfirmation(string)` | - |
| **FR-6.4** | **Data backup** | **Persistence** | **File Manager** | **FileManager** | `backupData()`<br>`backupFile(string, string)`<br>`generateBackupFilename(string)`<br>`restoreData(string)`<br>`listBackups()`<br>`deleteOldBackups(int)`<br>`copyFile(string, string)` | - |
| | | Presentation | Menu | Menu | `displayBackupMenu()` | - |
| | | Presentation | UI Manager | UIManager | `displayBackupList(vector<string>)`<br>`promptRestoreConfirmation()` | - |
| **FR-6.5** | **Validate data integrity** | **Persistence** | **Data Validator** | **DataValidator** | `validateFileFormat(string)`<br>`checkDataIntegrity(vector<Vehicle>)`<br>`checkScheduleIntegrity(vector<Schedule>)`<br>`checkServiceRecordIntegrity(vector<ServiceRecord>)`<br>`validateForeignKeys()`<br>`checkForDuplicates(vector<T>)`<br>`sanitizeFileData(string)`<br>`repairData(vector<T>)` | **FileManager**<br>**DataParser** |

---

## 7. USER INTERFACE REQUIREMENTS

| Req ID | Requirement | Layer | Component | Class | Key Methods | Supporting Classes |
|--------|-------------|-------|-----------|-------|-------------|-------------------|
| FR-7.1 | Menu-driven console interface | Presentation | Main Menu | Menu | `displayMenu()`<br>`displayVehicleMenu()`<br>`displayMaintenanceMenu()`<br>`displayReportMenu()`<br>`run()`<br>`processChoice(int)`<br>`handleVehicleOperations(int)`<br>`handleMaintenanceOperations(int)`<br>`handleReportOperations(int)` | UIManager<br>InputValidator |
| | | Presentation | UI Manager | UIManager | `displayMenuHeader()`<br>`displayMenuOptions(vector<string>)`<br>`displayMenuFooter()` | - |
| | | Presentation | Input Validator | InputValidator | `validateMenuChoice(string, int, int)` | - |
| **FR-7.2** | **Clear prompts & instructions** | **Presentation** | **UI Manager** | **UIManager** | `displayPrompt(string)`<br>`displayInstruction(string)`<br>`displayHelp(string)`<br>`displayFieldDescription(string)`<br>`displayExamples(string)`<br>`formatInstruction(string)`<br>`displayNavigationHelp()` | - |
| **FR-7.3** | **Validate all inputs** | **Presentation** | **Input Validator** | **InputValidator** | `validateInteger(string)`<br>`validateFloat(string)`<br>`validateDate(string)`<br>`validateMileage(int)`<br>`validateVIN(string)`<br>`validateYear(int)`<br>`validateCost(float)`<br>`validateStringLength(string, int, int)`<br>`sanitizeInput(string)`<br>`isEmpty(string)`<br>`isNumeric(string)`<br>`isAlphanumeric(string)`<br>`getValidatedInteger(string, int, int)`<br>`getValidatedDate(string)`<br>`retryOnInvalid(string, function)` | - |
| **FR-7.4** | **Error messages** | **Presentation** | **UI Manager** | **UIManager** | `displayError(string)`<br>`displayWarning(string)`<br>`displayValidationError(string, string)`<br>`displayOperationError(string, string)`<br>`formatErrorMessage(string)`<br>`displayErrorWithSuggestion(string, string)`<br>`displayExceptionMessage(exception&)`<br>`logError(string)` | - |
| **FR-7.5** | **Navigation between modules** | **Presentation** | **Main Menu** | **Menu** | `displayMainMenu()`<br>`navigateToVehicleMenu()`<br>`navigateToMaintenanceMenu()`<br>`navigateToReminderView()`<br>`navigateToHistoryMenu()`<br>`navigateToReportMenu()`<br>`navigateToSettings()`<br>`returnToMainMenu()`<br>`exitApplication()`<br>`pushMenu(string)`<br>`popMenu()`<br>`getCurrentMenu()`<br>`quickNavigate(string)`<br>`displayQuickAccessKeys()` | **UIManager** |
| | | Presentation | UI Manager | UIManager | `displayBreadcrumb()`<br>`displayBackOption()` | - |

---

## 8. NON-FUNCTIONAL REQUIREMENTS

| Req ID | Requirement | Layer | Component | Implementation Strategy | Key Classes/Methods |
|--------|-------------|-------|-----------|------------------------|-------------------|
| NFR-1.1 | Load & display within 2 sec | All Layers | File Manager, Data Parser, UI Manager | - Buffered I/O<br>- Lazy loading<br>- Efficient parsing (no regex)<br>- Pre-allocate memory with vector::reserve()<br>- Use const references<br>- Cache frequently accessed data | FileManager::loadAllData()<br>DataParser (efficient algorithms)<br>UIManager::displayDataInChunks() |
| NFR-1.2 | Handle 100 vehicles efficiently | Business Logic, Persistence | Vehicle Manager, Maintenance Manager | - Use vector for O(1) access<br>- map<int, int> for O(log n) ID lookup<br>- Index schedules by vehicle<br>- Index history by vehicle | VehicleManager::vehicleIdToIndex<br>MaintenanceManager::schedulesByVehicle<br>MaintenanceManager::historyByVehicle |
| NFR-1.3 | Search within 1 second | Business Logic | Vehicle Manager, Maintenance Manager | - Hash map for O(1) VIN lookup<br>- Sorted schedule lists<br>- Binary search for dates<br>- Indexed maps | VehicleManager::findByVIN()<br>ReminderManager::binarySearchByDate() |
| NFR-2.1 | No crashes on invalid input | All Layers | Input Validator, Error Handlers | - All validation returns bool<br>- Try-catch wrapping<br>- Parameter validation<br>- Exception hierarchy | InputValidator::validateWithRetry()<br>ValidationException<br>FileException<br>DataIntegrityException |
| NFR-2.2 | Maintain data integrity | Business Logic, Persistence | All Managers, File Manager, Data Validator | - Transaction pattern (begin/commit/rollback)<br>- Validate relationships before delete<br>- Cascade updates<br>- Foreign key validation | FileManager::beginTransaction()<br>FileManager::commit()<br>FileManager::rollback()<br>DataValidator::validateForeignKeys() |
| NFR-2.3 | Auto backups before destructive ops | Persistence | File Manager | - Backup before delete operations<br>- Timestamped backups<br>- Retention policy | FileManager::backupData()<br>VehicleManager::deleteVehicle() (calls backup first) |
| NFR-3.1 | Intuitive interface | Presentation | Menu, UI Manager | - Numbered menu options<br>- Consistent structure<br>- Breadcrumb navigation<br>- Clear visual separation<br>- Color coding | UIManager::displayMenuBox()<br>UIManager::useColorCoding()<br>Menu (logical grouping) |
| NFR-3.2 | Clear error messages | Presentation | UI Manager | - "What went wrong + How to fix"<br>- Include examples<br>- Offer retry/cancel | UIManager::displayErrorWithSuggestion() |
| NFR-3.3 | Help available | Presentation | UI Manager, Menu | - Context-sensitive help<br>- '?' key for help<br>- Topic-based help<br>- Field tooltips | UIManager::displayHelp(string topic)<br>Menu::handleHelpRequest() |
| NFR-6.1 | Validate file operations | Persistence | File Manager, Data Validator | - Path safety checks<br>- Permission verification<br>- Size limit checks<br>- No path traversal<br>- Disk space checks | FileManager::validateFilePath()<br>FileManager::checkFilePermissions()<br>FileManager::preventPathTraversal() |
| NFR-6.2 | Prevent buffer overflows & leaks | All Layers | All Classes | - Use std::vector, std::string, std::map<br>- RAII principles<br>- Smart pointers (unique_ptr, shared_ptr)<br>- Auto-close streams<br>- Valgrind testing | Standard library containers<br>RAII destructors |
| NFR-6.3 | Sanitize inputs | Presentation | Input Validator | - Remove control characters<br>- Escape delimiters<br>- Trim whitespace<br>- Length limits<br>- No file path chars in names | InputValidator::sanitizeInput()<br>InputValidator::removeControlCharacters()<br>InputValidator::limitLength() |

---

## 9. QUICK REFERENCE: REQUIREMENT TO CLASS MAPPING

| Requirement Area | Primary Classes | Supporting Classes |
|------------------|----------------|-------------------|
| Vehicle Management | VehicleManager, Vehicle | InputValidator, FileManager, UIManager, Menu |
| Maintenance Types | MaintenanceManager, MaintenanceType | FileManager, InputValidator, UIManager |
| Scheduling | MaintenanceManager, MaintenanceSchedule, DateCalculator | Date, VehicleManager, FileManager, UIManager |
| Reminders | ReminderManager, Reminder | MaintenanceManager, VehicleManager, DateCalculator, Date, UIManager |
| Service History | MaintenanceManager, ServiceRecord | ReportGenerator, FileManager, UIManager, FilterCriteria |
| Data Persistence | FileManager, DataParser, DataValidator | All domain classes |
| User Interface | Menu, UIManager, InputValidator | All business logic classes |
| Application Control | Application | All managers |

---

## 10. CLASS RESPONSIBILITY SUMMARY

| Class | Primary Responsibility | Requirements Served |
|-------|----------------------|-------------------|
| Vehicle | Store vehicle data | FR-1.1, FR-1.2, FR-1.4, FR-1.5 |
| VehicleManager | Manage vehicle CRUD operations | FR-1.1, FR-1.2, FR-1.3, FR-1.4, FR-1.5 |
| MaintenanceType | Store maintenance type definitions | FR-2.1, FR-2.2, FR-2.3 |
| MaintenanceSchedule | Store maintenance schedule data | FR-3.1, FR-3.2, FR-3.4, FR-3.5 |
| ServiceRecord | Store service history records | FR-5.1, FR-5.2, FR-5.3, FR-5.4 |
| MaintenanceManager | Manage scheduling, types, history | FR-2.1, FR-2.2, FR-3.1, FR-3.4, FR-3.5, FR-5.1, FR-5.3, FR-5.4 |
| ReminderManager | Generate and display reminders | FR-4.1, FR-4.2, FR-4.3 |
| Reminder | Store reminder information | FR-4.2, FR-4.3 |
| DateCalculator | Calculate dates and intervals | FR-3.3, FR-4.1, FR-4.2, FR-5.4 |
| Date | Represent and manipulate dates | FR-3.3, FR-4.1, FR-4.2 |
| ReportGenerator | Generate reports and analytics | FR-5.5, FR-6.3 |
| FileManager | Handle all file I/O operations | FR-6.1, FR-6.2, FR-6.4, NFR-6.1 |
| DataParser | Serialize/deserialize data | FR-6.1, FR-6.2, FR-6.3 |
| DataValidator | Validate data integrity | FR-6.5, NFR-2.2 |
| Menu | Display menus and route choices | FR-7.1, FR-7.5 |
| UIManager | Handle all display operations | FR-1.4, FR-7.1, FR-7.2, FR-7.4, NFR-3.1, NFR-3.2, NFR-3.3 |
| InputValidator | Validate and sanitize user input | FR-7.3, NFR-6.3 |
| Application | Application lifecycle management | FR-4.1, FR-6.2 |

---

## 11. METHODS BY REQUIREMENT SUMMARY

### Vehicle Management Methods
```
FR-1.1: VehicleManager::addVehicle(), VehicleManager::generateVehicleId(), Vehicle::Vehicle()
FR-1.2: VehicleManager::updateVehicle(), VehicleManager::getVehicle(), Vehicle::setters
FR-1.3: VehicleManager::deleteVehicle(), MaintenanceManager::deleteVehicleSchedules()
FR-1.4: VehicleManager::getAllVehicles(), UIManager::displayVehicleList()
FR-1.5: VehicleManager::updateMileage(), Vehicle::updateMileage()
```

### Maintenance Type Methods
```
FR-2.1: MaintenanceManager::loadDefaultMaintenanceTypes(), MaintenanceType::createXXX()
FR-2.2: MaintenanceManager::addMaintenanceType(), MaintenanceManager::generateTypeId()
FR-2.3: MaintenanceType::getters/setters, MaintenanceType::validate()
```

### Scheduling Methods
```
FR-3.1: MaintenanceManager::scheduleMaintenance(), DateCalculator::calculateNextDueDate()
FR-3.2: MaintenanceSchedule::getters/setters, MaintenanceSchedule::updateStatus()
FR-3.3: DateCalculator::calculateNextDueDate(), DateCalculator::calculateNextDueMileage()
FR-3.4: MaintenanceManager::completeMaintenance(), MaintenanceManager::addServiceRecord()
FR-3.5: MaintenanceManager::rescheduleMaintenance(), MaintenanceSchedule::setDueDate()
```

### Reminder Methods
```
FR-4.1: ReminderManager::checkAllReminders(), Application::initialize()
FR-4.2: ReminderManager::checkUpcoming(), ReminderManager::checkOverdue()
FR-4.3: Reminder::getVehicleIdentification(), ReminderManager::prioritizeReminders()
```

### Service History Methods
```
FR-5.1: MaintenanceManager::addServiceRecord(), MaintenanceManager::getVehicleHistory()
FR-5.2: ServiceRecord::getters/setters, ServiceRecord::getFormattedRecord()
FR-5.3: MaintenanceManager::getVehicleHistory(), UIManager::displayServiceHistory()
FR-5.4: MaintenanceManager::filterByDateRange(), MaintenanceManager::filterByMaintenanceType()
FR-5.5: ReportGenerator::generateServiceSummary(), ReportGenerator::generateCostAnalysis()
```

### Data Persistence Methods
```
FR-6.1: FileManager::saveAllData(), DataParser::vehicleToString()
FR-6.2: FileManager::loadAllData(), DataParser::stringToVehicle()
FR-6.3: DataParser::exportToCSV(), DataParser::toCSVRow()
FR-6.4: FileManager::backupData(), FileManager::restoreData()
FR-6.5: DataValidator::validateFileFormat(), DataValidator::checkDataIntegrity()
```

### User Interface Methods
```
FR-7.1: Menu::displayMenu(), Menu::run(), Menu::processChoice()
FR-7.2: UIManager::displayPrompt(), UIManager::displayInstruction()
FR-7.3: InputValidator::validateInteger(), InputValidator::validateDate()
FR-7.4: UIManager::displayError(), UIManager::displayWarning()
FR-7.5: Menu::navigateToXMenu(), Menu::returnToMainMenu()
```

---

## 12. IMPLEMENTATION CHECKLIST

| Phase | Classes to Implement | Estimated Completion |
|-------|---------------------|---------------------|
| Phase 1: Core Models | Date, Vehicle, MaintenanceType, MaintenanceSchedule, ServiceRecord, Status enum, Priority enum | Week 1 |
| Phase 2: Business Logic | VehicleManager, MaintenanceManager, DateCalculator, InputValidator | Week 2-3 |
| Phase 3: Persistence | FileManager, DataParser, DataValidator | Week 3-4 |
| Phase 4: Reminders & Reports | ReminderManager, Reminder, ReportGenerator, ReportData, FilterCriteria | Week 4 |
| Phase 5: User Interface | Menu, UIManager, Application | Week 5 |
| Phase 6: Integration & Testing | Unit tests, Integration tests, User acceptance testing | Week 6 |

---

**End of Traceability Matrix - Tabular Format**

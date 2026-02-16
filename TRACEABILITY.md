# Requirements Traceability Matrix
# Vehicle Maintenance Reminder System

This document provides complete traceability from requirements through architecture to implementation.

**Document Version**: 1.0
**Last Updated**: January 26, 2026

---

## How to Read This Document

Each requirement is traced through:
1. **Requirement ID** - From REQUIREMENTS.md
2. **Architecture Layer** - Which layer handles this
3. **Component** - Specific component in that layer
4. **Class** - Implementing class
5. **Methods/Functions** - Specific implementation

---

## 1. VEHICLE MANAGEMENT REQUIREMENTS

### FR-1.1: Add New Vehicle
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to add new vehicles with details (ID, Make, Model, Year, VIN, Purchase Date, Mileage) |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Vehicle Manager |
| **Primary Class** | `VehicleManager` |
| **Supporting Classes** | `Vehicle`, `InputValidator`, `FileManager` |
| **Key Methods** | |
| VehicleManager | `addVehicle(Vehicle v)` - Adds vehicle to collection |
| VehicleManager | `generateVehicleId()` - Auto-generates unique ID |
| VehicleManager | `saveVehicles()` - Persists to storage |
| Vehicle | `Vehicle(string make, string model, int year, string vin)` - Constructor |
| Vehicle | `setVehicleId(int id)` - Sets auto-generated ID |
| Vehicle | `setPurchaseDate(Date d)` - Sets purchase date |
| Vehicle | `setCurrentMileage(int mileage)` - Sets initial mileage |
| InputValidator | `validateInteger(string input)` - Validates year, mileage |
| InputValidator | `validateVIN(string vin)` - Validates VIN format |
| InputValidator | `validateDate(string input)` - Validates purchase date |
| FileManager | `saveVehicles(vector<Vehicle>, string filename)` - Saves to file |
| **UI Component** | Menu, UIManager |
| Menu | `displayVehicleMenu()` - Shows vehicle options |
| Menu | `handleAddVehicle()` - Coordinates add vehicle flow |
| UIManager | `promptVehicleDetails()` - Prompts user for input |
| UIManager | `displayConfirmation(string message)` - Shows success message |

---

### FR-1.2: Update Vehicle Information
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to update vehicle information |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Vehicle Manager |
| **Primary Class** | `VehicleManager` |
| **Supporting Classes** | `Vehicle`, `InputValidator`, `FileManager` |
| **Key Methods** | |
| VehicleManager | `updateVehicle(int id, Vehicle v)` - Updates existing vehicle |
| VehicleManager | `getVehicle(int id)` - Retrieves vehicle to update |
| VehicleManager | `vehicleExists(int id)` - Validates vehicle exists |
| Vehicle | Setter methods for all updatable fields |
| Vehicle | `setMake(string make)` |
| Vehicle | `setModel(string model)` |
| Vehicle | `setYear(int year)` |
| Vehicle | `setVIN(string vin)` |
| InputValidator | `validateInteger()`, `validateVIN()` - Validates new data |
| FileManager | `saveVehicles()` - Persists changes |
| **UI Component** | Menu, UIManager |
| UIManager | `displayVehicleList(vector<Vehicle>)` - Shows vehicles to select |
| UIManager | `promptUpdateFields()` - Prompts for new values |

---

### FR-1.3: Delete Vehicle
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to delete vehicles from the system |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Vehicle Manager |
| **Primary Class** | `VehicleManager` |
| **Supporting Classes** | `MaintenanceManager`, `FileManager` |
| **Key Methods** | |
| VehicleManager | `deleteVehicle(int id)` - Removes vehicle from collection |
| VehicleManager | `vehicleExists(int id)` - Validates before deletion |
| MaintenanceManager | `deleteVehicleSchedules(int vehicleId)` - Cascade delete schedules |
| MaintenanceManager | `deleteVehicleHistory(int vehicleId)` - Cascade delete history |
| FileManager | `backupData()` - Creates backup before deletion |
| FileManager | `saveVehicles()` - Persists changes |
| FileManager | `saveSchedules()` - Persists schedule changes |
| FileManager | `saveHistory()` - Persists history changes |
| **UI Component** | Menu, UIManager |
| UIManager | `confirmDeletion(string message)` - Gets user confirmation |
| UIManager | `displayWarning(string warning)` - Warns about cascade delete |

---

### FR-1.4: Display List of Vehicles
| Element | Details |
|---------|---------|
| **Requirement** | System shall display list of all registered vehicles |
| **Architecture Layer** | Business Logic + Presentation Layers |
| **Component** | Vehicle Manager, UI Manager |
| **Primary Class** | `VehicleManager`, `UIManager` |
| **Key Methods** | |
| VehicleManager | `getAllVehicles()` - Returns vector of all vehicles |
| VehicleManager | `getVehicleCount()` - Returns total count |
| Vehicle | `getDisplayInfo()` - Formats vehicle info for display |
| Vehicle | `toString()` - Converts vehicle to string |
| UIManager | `displayVehicleList(vector<Vehicle>)` - Formats and displays list |
| UIManager | `formatVehicleTable()` - Creates table layout |
| UIManager | `displayHeader()` - Shows column headers |
| UIManager | `displayVehicleRow(Vehicle v)` - Displays single vehicle |

---

### FR-1.5: Update Current Mileage
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to update current mileage |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Vehicle Manager |
| **Primary Class** | `VehicleManager` |
| **Supporting Classes** | `Vehicle`, `InputValidator`, `ReminderManager`, `FileManager` |
| **Key Methods** | |
| VehicleManager | `updateMileage(int vehicleId, int mileage)` - Updates mileage |
| VehicleManager | `getVehicle(int id)` - Gets vehicle to update |
| Vehicle | `updateMileage(int newMileage)` - Sets new mileage |
| Vehicle | `getCurrentMileage()` - Gets current value |
| InputValidator | `validateMileage(int mileage)` - Ensures valid (>= current) |
| ReminderManager | `checkMileageBasedReminders(int vehicleId)` - Triggers reminder check |
| FileManager | `saveVehicles()` - Persists mileage update |
| **UI Component** | UIManager |
| UIManager | `promptMileageUpdate()` - Gets new mileage from user |
| UIManager | `displayMileageWarning()` - Warns if new < current |

---

## 2. MAINTENANCE TYPE MANAGEMENT REQUIREMENTS

### FR-2.1: Predefined Maintenance Types
| Element | Details |
|---------|---------|
| **Requirement** | System shall support predefined maintenance types (Oil Change, Tire Rotation, etc.) |
| **Architecture Layer** | Business Logic + Data Model Layers |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager`, `MaintenanceType` |
| **Key Methods** | |
| MaintenanceManager | `loadDefaultMaintenanceTypes()` - Loads predefined types |
| MaintenanceManager | `initializeMaintenanceTypes()` - Called on startup |
| MaintenanceManager | `getMaintenanceType(int typeId)` - Retrieves type |
| MaintenanceManager | `getAllMaintenanceTypes()` - Returns all types |
| MaintenanceType | `MaintenanceType(string name, int mileageInt, int timeInt)` - Constructor |
| MaintenanceType | Static factory methods for each type: |
| MaintenanceType | `createOilChange()` - Returns Oil Change type |
| MaintenanceType | `createTireRotation()` - Returns Tire Rotation type |
| MaintenanceType | `createBrakeInspection()` - Returns Brake Inspection type |
| MaintenanceType | `createBatteryCheck()` - Returns Battery Check type |
| MaintenanceType | `createAirFilterReplacement()` - Returns Air Filter type |
| MaintenanceType | `createTransmissionService()` - Returns Transmission type |
| MaintenanceType | `createCoolantFlush()` - Returns Coolant Flush type |
| MaintenanceType | `createGeneralInspection()` - Returns General Inspection type |
| FileManager | `loadMaintenanceTypes(string filename)` - Loads from file |

---

### FR-2.2: Add Custom Maintenance Types
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to add custom maintenance types |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `MaintenanceType`, `InputValidator`, `FileManager` |
| **Key Methods** | |
| MaintenanceManager | `addMaintenanceType(MaintenanceType type)` - Adds custom type |
| MaintenanceManager | `generateTypeId()` - Auto-generates unique type ID |
| MaintenanceManager | `typeExists(string name)` - Prevents duplicates |
| MaintenanceType | `MaintenanceType()` - Default constructor |
| MaintenanceType | `setName(string name)` |
| MaintenanceType | `setDescription(string desc)` |
| MaintenanceType | `setMileageInterval(int miles)` |
| MaintenanceType | `setTimeInterval(int days)` |
| MaintenanceType | `setEstimatedCost(float cost)` |
| InputValidator | `validateInteger()` - Validates intervals and cost |
| FileManager | `saveMaintenanceTypes()` - Persists new types |
| **UI Component** | UIManager |
| UIManager | `promptMaintenanceTypeDetails()` - Gets custom type info |

---

### FR-2.3: Maintenance Type Properties
| Element | Details |
|---------|---------|
| **Requirement** | Each maintenance type shall have: Name, Description, Mileage Interval, Time Interval, Estimated Cost |
| **Architecture Layer** | Data Model Layer |
| **Component** | MaintenanceType (Data Model) |
| **Primary Class** | `MaintenanceType` |
| **Key Attributes** | |
| | `int typeId` - Unique identifier |
| | `string name` - Type name |
| | `string description` - Detailed description |
| | `int mileageInterval` - Miles between services |
| | `int timeInterval` - Days between services |
| | `float estimatedCost` - Expected cost range |
| **Key Methods** | |
| MaintenanceType | Getters for all attributes: |
| | `getTypeId()`, `getName()`, `getDescription()` |
| | `getMileageInterval()`, `getTimeInterval()` |
| | `getEstimatedCost()` |
| MaintenanceType | Setters for all attributes (except typeId) |
| MaintenanceType | `toString()` - Formats for display |
| MaintenanceType | `validate()` - Ensures all required fields are set |

---

## 3. MAINTENANCE SCHEDULING REQUIREMENTS

### FR-3.1: Schedule Maintenance
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to schedule maintenance for a vehicle |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `MaintenanceSchedule`, `DateCalculator`, `VehicleManager`, `FileManager` |
| **Key Methods** | |
| MaintenanceManager | `scheduleMaintenance(int vehicleId, int typeId)` - Creates schedule |
| MaintenanceManager | `generateScheduleId()` - Auto-generates unique ID |
| MaintenanceManager | `validateSchedule(int vehicleId, int typeId)` - Validates inputs |
| MaintenanceManager | `getLastServiceDate(int vehicleId, int typeId)` - Gets last service |
| DateCalculator | `calculateNextDueDate(Date lastService, int interval)` - Calculates date |
| DateCalculator | `calculateNextDueMileage(int currentMileage, int interval)` - Calculates mileage |
| VehicleManager | `getVehicle(int id)` - Gets vehicle for current mileage |
| MaintenanceSchedule | `MaintenanceSchedule()` - Constructor |
| MaintenanceSchedule | `setVehicleId()`, `setMaintenanceTypeId()` |
| MaintenanceSchedule | `setDueDate(Date d)`, `setDueMileage(int m)` |
| MaintenanceSchedule | `setStatus(Status s)` - Sets to PENDING |
| MaintenanceSchedule | `setEstimatedCost(float c)` |
| FileManager | `saveSchedules(vector<MaintenanceSchedule>)` - Persists schedule |
| **UI Component** | UIManager |
| UIManager | `displayVehicleSelection()` - Shows vehicles |
| UIManager | `displayMaintenanceTypeSelection()` - Shows types |
| UIManager | `displayScheduleConfirmation(MaintenanceSchedule s)` - Shows created schedule |

---

### FR-3.2: Schedule Properties
| Element | Details |
|---------|---------|
| **Requirement** | Schedule shall include: Vehicle ID, Maintenance type, Due date, Due mileage, Status, Estimated cost |
| **Architecture Layer** | Data Model Layer |
| **Component** | MaintenanceSchedule (Data Model) |
| **Primary Class** | `MaintenanceSchedule` |
| **Key Attributes** | |
| | `int scheduleId` - Unique identifier |
| | `int vehicleId` - Foreign key to Vehicle |
| | `int maintenanceTypeId` - Foreign key to MaintenanceType |
| | `Date dueDate` - When maintenance is due |
| | `int dueMileage` - Mileage when due |
| | `Status status` - Enum: PENDING/COMPLETED/OVERDUE |
| | `float estimatedCost` - Expected cost |
| **Supporting Class** | `Status` enum |
| Status enum | `enum class Status { PENDING, COMPLETED, OVERDUE }` |
| **Key Methods** | |
| MaintenanceSchedule | Getters for all attributes |
| MaintenanceSchedule | Setters for mutable attributes |
| MaintenanceSchedule | `updateStatus(Status newStatus)` - Changes status |
| MaintenanceSchedule | `toString()` - Formats for display |

---

### FR-3.3: Automatic Due Date Calculation
| Element | Details |
|---------|---------|
| **Requirement** | System shall automatically calculate next due date based on last service + interval and current mileage + interval |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Date Calculator, Maintenance Manager |
| **Primary Class** | `DateCalculator` |
| **Supporting Classes** | `Date`, `MaintenanceManager`, `MaintenanceType` |
| **Key Methods** | |
| DateCalculator | `calculateNextDueDate(Date lastService, int intervalDays)` - Time-based |
| DateCalculator | `calculateNextDueMileage(int currentMileage, int intervalMiles)` - Mileage-based |
| DateCalculator | `addDays(Date d, int days)` - Helper for date arithmetic |
| MaintenanceManager | `getLastServiceDate(int vehicleId, int typeId)` - Gets last service from history |
| MaintenanceManager | `determineEarliestDue(Date dueDate, int dueMileage)` - Chooses earliest |
| Date | `addDays(int days)` - Returns new date |
| Date | `operator+(int days)` - Adds days to date |
| MaintenanceType | `getTimeInterval()` - Returns interval in days |
| MaintenanceType | `getMileageInterval()` - Returns interval in miles |
| **Algorithm** | |
| | 1. Get last service date from ServiceRecord history |
| | 2. Get time interval from MaintenanceType |
| | 3. Calculate: nextDueDate = lastServiceDate + timeInterval |
| | 4. Get current mileage from Vehicle |
| | 5. Get mileage interval from MaintenanceType |
| | 6. Calculate: nextDueMileage = currentMileage + mileageInterval |
| | 7. Use whichever comes first as the due trigger |

---

### FR-3.4: Mark Maintenance as Completed
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to mark maintenance as completed |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `MaintenanceSchedule`, `ServiceRecord`, `FileManager`, `DateCalculator` |
| **Key Methods** | |
| MaintenanceManager | `completeMaintenance(int scheduleId, ServiceRecord record)` - Marks complete |
| MaintenanceManager | `getSchedule(int scheduleId)` - Gets schedule to complete |
| MaintenanceManager | `addServiceRecord(ServiceRecord record)` - Adds to history |
| MaintenanceManager | `scheduleNextOccurrence(int vehicleId, int typeId)` - Auto-reschedules |
| MaintenanceSchedule | `updateStatus(Status::COMPLETED)` - Changes status |
| MaintenanceSchedule | `getVehicleId()`, `getMaintenanceTypeId()` - For creating next schedule |
| ServiceRecord | `ServiceRecord()` - Constructor |
| ServiceRecord | `setVehicleId()`, `setMaintenanceTypeId()` |
| ServiceRecord | `setServiceDate(Date d)`, `setServiceMileage(int m)` |
| ServiceRecord | `setServiceProvider(string p)`, `setActualCost(float c)` |
| ServiceRecord | `setNotes(string n)` |
| DateCalculator | `calculateNextDueDate()` - For next occurrence |
| FileManager | `saveSchedules()` - Persists status update |
| FileManager | `saveServiceRecords()` - Saves history |
| **UI Component** | UIManager |
| UIManager | `displayPendingMaintenance()` - Shows pending items |
| UIManager | `promptServiceDetails()` - Gets completion details |

---

### FR-3.5: Reschedule Maintenance
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow users to reschedule maintenance |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `MaintenanceSchedule`, `DateCalculator`, `InputValidator`, `FileManager` |
| **Key Methods** | |
| MaintenanceManager | `rescheduleMaintenance(int scheduleId, Date newDate)` - Reschedules |
| MaintenanceManager | `rescheduleMaintenance(int scheduleId, int newMileage)` - Mileage-based reschedule |
| MaintenanceManager | `getSchedule(int scheduleId)` - Gets schedule to modify |
| MaintenanceSchedule | `setDueDate(Date newDate)` - Updates due date |
| MaintenanceSchedule | `setDueMileage(int newMileage)` - Updates due mileage |
| MaintenanceSchedule | `updateStatus(Status::PENDING)` - Resets to pending if was overdue |
| DateCalculator | `isValidFutureDate(Date d)` - Validates new date is in future |
| InputValidator | `validateDate(string input)` - Validates date input |
| InputValidator | `validateMileage(int mileage)` - Validates mileage input |
| FileManager | `saveSchedules()` - Persists changes |
| **UI Component** | UIManager |
| UIManager | `promptNewDueDate()` - Gets new date from user |
| UIManager | `displayRescheduleConfirmation()` - Shows updated schedule |

---

## 4. REMINDER SYSTEM REQUIREMENTS

### FR-4.1: Check for Upcoming Maintenance on Startup
| Element | Details |
|---------|---------|
| **Requirement** | System shall check for upcoming maintenance on startup |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Reminder Manager |
| **Primary Class** | `ReminderManager` |
| **Supporting Classes** | `MaintenanceManager`, `VehicleManager`, `DateCalculator`, `Date` |
| **Key Methods** | |
| ReminderManager | `checkAllReminders()` - Main check method, called on startup |
| ReminderManager | `checkUpcoming(Date currentDate, int days)` - Checks within X days |
| ReminderManager | `checkOverdue(Date currentDate)` - Checks overdue items |
| ReminderManager | `generateReminders(vector<Schedule>, vector<Vehicle>)` - Creates reminder list |
| MaintenanceManager | `getAllSchedules()` - Gets all schedules to check |
| MaintenanceManager | `getPendingSchedules()` - Gets only pending schedules |
| VehicleManager | `getAllVehicles()` - Gets vehicles for mileage checks |
| DateCalculator | `daysBetween(Date d1, Date d2)` - Calculates days until due |
| DateCalculator | `isOverdue(Date dueDate, Date currentDate)` - Checks if overdue |
| Date | `getCurrentDate()` - Static method to get system date |
| Date | `operator<(Date other)` - Comparison for overdue check |
| **Application Class** | `Application` |
| Application | `initialize()` - Calls ReminderManager.checkAllReminders() on startup |
| Application | `displayStartupReminders()` - Shows reminders after initialization |

---

### FR-4.2: Display Reminders for Overdue and Upcoming
| Element | Details |
|---------|---------|
| **Requirement** | System shall display reminders for overdue (past due date or mileage) and upcoming (within 7 days or 500 miles) |
| **Architecture Layer** | Business Logic + Presentation Layers |
| **Component** | Reminder Manager, UI Manager |
| **Primary Class** | `ReminderManager`, `UIManager` |
| **Supporting Classes** | `Reminder`, `MaintenanceSchedule`, `Vehicle`, `DateCalculator` |
| **Key Methods** | |
| ReminderManager | `checkUpcoming(Date currentDate, int daysThreshold)` - daysThreshold = 7 |
| ReminderManager | `checkUpcomingByMileage(int mileageThreshold)` - mileageThreshold = 500 |
| ReminderManager | `checkOverdue(Date currentDate)` - Checks past due |
| ReminderManager | `checkOverdueByMileage()` - Checks mileage-based overdue |
| ReminderManager | `categorizeReminders(vector<Reminder>)` - Separates overdue/upcoming |
| DateCalculator | `daysBetween(Date d1, Date d2)` - Calculates days |
| DateCalculator | `isWithinDays(Date dueDate, Date current, int threshold)` - Checks if within 7 days |
| DateCalculator | `isOverdue(Date dueDate, Date currentDate)` - Checks overdue |
| **Reminder Class** | `Reminder` (new supporting class) |
| Reminder | `Reminder(MaintenanceSchedule s, Vehicle v)` - Constructor |
| Reminder | `getPriority()` - Returns priority level |
| Reminder | `getDaysUntilDue()` - Returns days (negative if overdue) |
| Reminder | `getMilesUntilDue()` - Returns miles (negative if overdue) |
| Reminder | `isOverdue()` - Boolean check |
| **UI Component** | UIManager |
| UIManager | `displayReminders(vector<Reminder>)` - Shows all reminders |
| UIManager | `displayOverdueReminders(vector<Reminder>)` - Shows overdue in red |
| UIManager | `displayUpcomingReminders(vector<Reminder>)` - Shows upcoming in yellow |
| UIManager | `formatReminderTable()` - Creates formatted table |

---

### FR-4.3: Reminder Display Information
| Element | Details |
|---------|---------|
| **Requirement** | Reminders shall show: Vehicle identification, Maintenance type, Days/Mileage until due, Priority level |
| **Architecture Layer** | Data Model + Presentation Layers |
| **Component** | Reminder (Data Model), UI Manager |
| **Primary Class** | `Reminder` |
| **Supporting Classes** | `Vehicle`, `MaintenanceType`, `MaintenanceSchedule` |
| **Reminder Attributes** | |
| | `int scheduleId` - Reference to schedule |
| | `int vehicleId` - Reference to vehicle |
| | `string vehicleInfo` - Make/Model/Year display |
| | `int maintenanceTypeId` - Reference to type |
| | `string maintenanceTypeName` - Type name for display |
| | `Date dueDate` - When due |
| | `int dueMileage` - Mileage when due |
| | `int daysUntilDue` - Calculated days (negative if overdue) |
| | `int milesUntilDue` - Calculated miles (negative if overdue) |
| | `Priority priority` - Enum: CRITICAL/HIGH/MEDIUM/LOW |
| **Priority Enum** | |
| | `enum class Priority { CRITICAL, HIGH, MEDIUM, LOW }` |
| **Key Methods** | |
| Reminder | `getVehicleIdentification()` - Returns formatted vehicle info |
| Reminder | `getMaintenanceTypeName()` - Returns type name |
| Reminder | `getDaysUntilDue()` - Returns days (with sign) |
| Reminder | `getMilesUntilDue()` - Returns miles (with sign) |
| Reminder | `getPriority()` - Returns priority level |
| Reminder | `toString()` - Formats all info for display |
| ReminderManager | `prioritizeReminders(vector<Reminder>)` - Assigns priority |
| ReminderManager | `calculatePriority(Reminder r)` - Algorithm: |
| | CRITICAL: Overdue by >30 days OR >1000 miles |
| | HIGH: Overdue by 1-30 days OR 1-1000 miles |
| | MEDIUM: Due within 3 days OR 200 miles |
| | LOW: Due within 7 days OR 500 miles |
| UIManager | `displayReminderRow(Reminder r)` - Displays single reminder |
| UIManager | `formatPriority(Priority p)` - Color codes priority |

---

## 5. SERVICE HISTORY REQUIREMENTS

### FR-5.1: Maintain Complete Service History
| Element | Details |
|---------|---------|
| **Requirement** | System shall maintain complete service history for each vehicle |
| **Architecture Layer** | Business Logic + Data Model Layers |
| **Component** | Maintenance Manager |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `ServiceRecord`, `FileManager` |
| **Key Attributes** | |
| MaintenanceManager | `vector<ServiceRecord> serviceHistory` - Stores all records |
| **Key Methods** | |
| MaintenanceManager | `addServiceRecord(ServiceRecord record)` - Adds new record |
| MaintenanceManager | `getVehicleHistory(int vehicleId)` - Returns all records for vehicle |
| MaintenanceManager | `getAllServiceRecords()` - Returns complete history |
| MaintenanceManager | `deleteServiceRecord(int recordId)` - Removes record |
| MaintenanceManager | `generateRecordId()` - Auto-generates unique ID |
| FileManager | `saveServiceRecords(vector<ServiceRecord>)` - Persists history |
| FileManager | `loadServiceRecords(string filename)` - Loads on startup |

---

### FR-5.2: Service Record Properties
| Element | Details |
|---------|---------|
| **Requirement** | Service record shall include: Service ID, Vehicle ID, Maintenance type, Service date, Mileage, Provider, Cost, Notes |
| **Architecture Layer** | Data Model Layer |
| **Component** | ServiceRecord (Data Model) |
| **Primary Class** | `ServiceRecord` |
| **Key Attributes** | |
| | `int recordId` - Unique identifier (auto-generated) |
| | `int vehicleId` - Foreign key to Vehicle |
| | `int maintenanceTypeId` - Foreign key to MaintenanceType |
| | `Date serviceDate` - When service was performed |
| | `int serviceMileage` - Odometer reading at service |
| | `string serviceProvider` - Shop/mechanic name/location |
| | `float actualCost` - What was actually paid |
| | `string notes` - Additional comments/details |
| **Key Methods** | |
| ServiceRecord | `ServiceRecord()` - Default constructor |
| ServiceRecord | Getters for all attributes: |
| | `getRecordId()`, `getVehicleId()`, `getMaintenanceTypeId()` |
| | `getServiceDate()`, `getServiceMileage()` |
| | `getServiceProvider()`, `getActualCost()`, `getNotes()` |
| ServiceRecord | Setters for all attributes (except recordId): |
| | `setVehicleId()`, `setMaintenanceTypeId()` |
| | `setServiceDate()`, `setServiceMileage()` |
| | `setServiceProvider()`, `setActualCost()`, `setNotes()` |
| ServiceRecord | `getFormattedRecord()` - Returns formatted string for display |
| ServiceRecord | `toString()` - Serialization for file storage |
| ServiceRecord | `validate()` - Ensures all required fields are populated |

---

### FR-5.3: View Service History by Vehicle
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow viewing service history by vehicle |
| **Architecture Layer** | Business Logic + Presentation Layers |
| **Component** | Maintenance Manager, UI Manager |
| **Primary Class** | `MaintenanceManager`, `UIManager` |
| **Supporting Classes** | `ServiceRecord`, `VehicleManager`, `MaintenanceType` |
| **Key Methods** | |
| MaintenanceManager | `getVehicleHistory(int vehicleId)` - Filters by vehicle ID |
| MaintenanceManager | `sortHistoryByDate(vector<ServiceRecord>)` - Sorts chronologically |
| MaintenanceManager | `sortHistoryByMileage(vector<ServiceRecord>)` - Sorts by mileage |
| VehicleManager | `getVehicle(int id)` - Gets vehicle info for display |
| MaintenanceManager | `getMaintenanceType(int typeId)` - Gets type name for display |
| ServiceRecord | `getFormattedRecord()` - Formats individual record |
| UIManager | `displayServiceHistory(vector<ServiceRecord>)` - Shows history table |
| UIManager | `displayVehicleList()` - Shows vehicles to select from |
| UIManager | `formatHistoryTable()` - Creates formatted table |
| UIManager | `displayHistoryHeader()` - Shows column headers |
| UIManager | `displayHistoryRow(ServiceRecord r)` - Displays single record |
| **UI Flow** | |
| | 1. Display list of vehicles |
| | 2. User selects vehicle |
| | 3. Retrieve service records for vehicle |
| | 4. Sort by date (most recent first) |
| | 5. Display formatted table |

---

### FR-5.4: Filter Service History
| Element | Details |
|---------|---------|
| **Requirement** | System shall allow filtering service history by: Date range, Maintenance type, Cost range |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Maintenance Manager, Report Generator |
| **Primary Class** | `MaintenanceManager` |
| **Supporting Classes** | `ServiceRecord`, `DateCalculator` |
| **Key Methods** | |
| MaintenanceManager | `filterByDateRange(vector<ServiceRecord>, Date start, Date end)` - Date filter |
| MaintenanceManager | `filterByMaintenanceType(vector<ServiceRecord>, int typeId)` - Type filter |
| MaintenanceManager | `filterByCostRange(vector<ServiceRecord>, float min, float max)` - Cost filter |
| MaintenanceManager | `applyFilters(vector<ServiceRecord>, FilterCriteria)` - Combined filters |
| DateCalculator | `isDateInRange(Date d, Date start, Date end)` - Date comparison |
| **FilterCriteria Class** | Supporting class for filter parameters |
| FilterCriteria | `Date startDate` - Optional start date |
| FilterCriteria | `Date endDate` - Optional end date |
| FilterCriteria | `int maintenanceTypeId` - Optional type filter |
| FilterCriteria | `float minCost` - Optional minimum cost |
| FilterCriteria | `float maxCost` - Optional maximum cost |
| FilterCriteria | `isActive(string filterName)` - Checks which filters are set |
| **UI Component** | UIManager |
| UIManager | `promptDateRange()` - Gets date range from user |
| UIManager | `displayMaintenanceTypeSelection()` - Shows types for filtering |
| UIManager | `promptCostRange()` - Gets cost range from user |
| UIManager | `displayFilteredResults(vector<ServiceRecord>)` - Shows filtered records |

---

### FR-5.5: Generate Service Summary Reports
| Element | Details |
|---------|---------|
| **Requirement** | System shall generate service summary reports |
| **Architecture Layer** | Business Logic Layer |
| **Component** | Report Generator |
| **Primary Class** | `ReportGenerator` |
| **Supporting Classes** | `ServiceRecord`, `MaintenanceManager`, `VehicleManager`, `DateCalculator` |
| **Key Methods** | |
| ReportGenerator | `generateServiceSummary(int vehicleId)` - Creates summary report |
| ReportGenerator | `generateCostAnalysis(int vehicleId, DateRange range)` - Cost breakdown |
| ReportGenerator | `generateMaintenanceFrequency(int vehicleId)` - Service frequency analysis |
| ReportGenerator | `calculateTotalCost(vector<ServiceRecord>)` - Sums costs |
| ReportGenerator | `calculateAverageCost(vector<ServiceRecord>)` - Average per service |
| ReportGenerator | `calculateCostByType(vector<ServiceRecord>)` - Groups by type |
| ReportGenerator | `identifyMostCommonService(vector<ServiceRecord>)` - Finds most frequent |
| ReportGenerator | `formatReport(ReportData)` - Creates formatted output |
| MaintenanceManager | `getVehicleHistory(int vehicleId)` - Provides data for report |
| VehicleManager | `getVehicle(int id)` - Gets vehicle info for report header |
| **ReportData Class** | Supporting class for report data |
| ReportData | `int vehicleId`, `string vehicleInfo` |
| ReportData | `int totalServices` - Count of services |
| ReportData | `float totalCost` - Sum of all costs |
| ReportData | `float averageCost` - Average per service |
| ReportData | `map<string, float> costByType` - Cost breakdown by type |
| ReportData | `string mostCommonService` - Most frequent service |
| ReportData | `Date firstService`, `Date lastService` - Date range |
| **UI Component** | UIManager |
| UIManager | `displayReport(ReportData)` - Shows formatted report |

---

## 6. DATA PERSISTENCE REQUIREMENTS

### FR-6.1: Save All Data Automatically
| Element | Details |
|---------|---------|
| **Requirement** | System shall save all data to file(s) automatically |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | File Manager |
| **Primary Class** | `FileManager` |
| **Supporting Classes** | `DataParser`, `VehicleManager`, `MaintenanceManager` |
| **Key Methods** | |
| FileManager | `saveVehicles(vector<Vehicle>, string filename)` - Saves to vehicles.dat |
| FileManager | `saveSchedules(vector<MaintenanceSchedule>, string filename)` - Saves to schedules.dat |
| FileManager | `saveServiceRecords(vector<ServiceRecord>, string filename)` - Saves to history.dat |
| FileManager | `saveMaintenanceTypes(vector<MaintenanceType>, string filename)` - Saves to types.dat |
| FileManager | `saveAllData()` - Saves all data files |
| FileManager | `autoSave()` - Called after any data modification |
| FileManager | `checkFileAccess(string filename)` - Validates write permissions |
| FileManager | `createDirectory(string path)` - Creates data directory if missing |
| DataParser | `vehicleToString(Vehicle v)` - Serializes vehicle |
| DataParser | `scheduleToString(MaintenanceSchedule s)` - Serializes schedule |
| DataParser | `serviceRecordToString(ServiceRecord r)` - Serializes record |
| DataParser | `maintenanceTypeToString(MaintenanceType t)` - Serializes type |
| **File Paths** | |
| | `data/vehicles.dat` - Vehicle data |
| | `data/schedules.dat` - Schedule data |
| | `data/history.dat` - Service history |
| | `data/types.dat` - Maintenance types |
| **Trigger Points** | Auto-save is called after: |
| | - Adding/updating/deleting vehicle |
| | - Scheduling/rescheduling maintenance |
| | - Completing maintenance |
| | - Adding service record |
| | - Adding custom maintenance type |

---

### FR-6.2: Load Existing Data on Startup
| Element | Details |
|---------|---------|
| **Requirement** | System shall load existing data on startup |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | File Manager |
| **Primary Class** | `FileManager` |
| **Supporting Classes** | `DataParser`, `DataValidator`, `Application` |
| **Key Methods** | |
| FileManager | `loadVehicles(string filename)` - Loads from vehicles.dat |
| FileManager | `loadSchedules(string filename)` - Loads from schedules.dat |
| FileManager | `loadServiceRecords(string filename)` - Loads from history.dat |
| FileManager | `loadMaintenanceTypes(string filename)` - Loads from types.dat |
| FileManager | `loadAllData()` - Loads all data files |
| FileManager | `fileExists(string filename)` - Checks if file exists |
| FileManager | `createDefaultData()` - Creates default data if files missing |
| DataParser | `stringToVehicle(string data)` - Deserializes vehicle |
| DataParser | `stringToSchedule(string data)` - Deserializes schedule |
| DataParser | `stringToServiceRecord(string data)` - Deserializes record |
| DataParser | `stringToMaintenanceType(string data)` - Deserializes type |
| DataValidator | `validateFileFormat(string filename)` - Checks file format |
| DataValidator | `checkDataIntegrity(vector<Vehicle>)` - Validates loaded data |
| **Application Class** | |
| Application | `initialize()` - Calls FileManager.loadAllData() on startup |
| Application | `handleLoadErrors()` - Handles missing/corrupt files |
| **Error Handling** | |
| | - If file missing: Create default/empty data |
| | - If file corrupt: Try to load valid records, log errors |
| | - If parse error: Skip invalid records, continue loading |

---

### FR-6.3: Export to CSV
| Element | Details |
|---------|---------|
| **Requirement** | System shall support data export to CSV format |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | Data Parser, Report Generator |
| **Primary Class** | `DataParser` |
| **Supporting Classes** | `FileManager`, `ServiceRecord`, `Vehicle` |
| **Key Methods** | |
| DataParser | `exportToCSV(vector<ServiceRecord>, string filename)` - Main export method |
| DataParser | `exportVehiclesToCSV(vector<Vehicle>, string filename)` - Export vehicles |
| DataParser | `exportSchedulesToCSV(vector<Schedule>, string filename)` - Export schedules |
| DataParser | `createCSVHeader(string entityType)` - Creates column headers |
| DataParser | `toCSVRow(ServiceRecord r)` - Converts record to CSV row |
| DataParser | `toCSVRow(Vehicle v)` - Converts vehicle to CSV row |
| DataParser | `toCSVRow(MaintenanceSchedule s)` - Converts schedule to CSV row |
| DataParser | `escapeCSVField(string field)` - Handles commas, quotes in data |
| FileManager | `writeCSVFile(string filename, string content)` - Writes CSV file |
| **CSV Format** | Service History CSV: |
| | RecordID,VehicleID,Vehicle,MaintenanceType,ServiceDate,Mileage,Provider,Cost,Notes |
| | Vehicle CSV: |
| | VehicleID,Make,Model,Year,VIN,PurchaseDate,CurrentMileage |
| | Schedule CSV: |
| | ScheduleID,VehicleID,Vehicle,MaintenanceType,DueDate,DueMileage,Status,EstimatedCost |
| ReportGenerator | `exportReport(ReportData, string format)` - Exports report to CSV |
| **UI Component** | UIManager |
| UIManager | `promptExportFilename()` - Gets filename from user |
| UIManager | `displayExportConfirmation(string filename)` - Shows success message |

---

### FR-6.4: Data Backup Functionality
| Element | Details |
|---------|---------|
| **Requirement** | System shall support data backup functionality |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | File Manager |
| **Primary Class** | `FileManager` |
| **Key Methods** | |
| FileManager | `backupData()` - Creates backup of all data files |
| FileManager | `backupFile(string sourceFile, string backupDir)` - Backs up single file |
| FileManager | `generateBackupFilename(string originalFile)` - Creates timestamped name |
| FileManager | `restoreData(string backupFile)` - Restores from backup |
| FileManager | `listBackups()` - Returns available backups |
| FileManager | `deleteOldBackups(int keepCount)` - Manages backup retention |
| FileManager | `copyFile(string source, string dest)` - File copy utility |
| **Backup Strategy** | |
| | - Backup before destructive operations (delete vehicle, etc.) |
| | - Timestamp format: YYYYMMDD_HHMMSS |
| | - Location: backups/ directory |
| | - File naming: vehicles_20260126_143022.dat |
| **Trigger Points** | Backup is created before: |
| | - Deleting vehicle |
| | - Bulk data operations |
| | - User-requested manual backup |
| **UI Component** | Menu, UIManager |
| Menu | `displayBackupMenu()` - Shows backup options |
| UIManager | `displayBackupList(vector<string>)` - Shows available backups |
| UIManager | `promptRestoreConfirmation()` - Warns before restore |

---

### FR-6.5: Validate Data Integrity
| Element | Details |
|---------|---------|
| **Requirement** | System shall validate data integrity on load |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | Data Validator |
| **Primary Class** | `DataValidator` |
| **Supporting Classes** | `FileManager`, `DataParser` |
| **Key Methods** | |
| DataValidator | `validateFileFormat(string filename)` - Checks file structure |
| DataValidator | `checkDataIntegrity(vector<Vehicle>)` - Validates vehicle data |
| DataValidator | `checkScheduleIntegrity(vector<Schedule>)` - Validates schedules |
| DataValidator | `checkServiceRecordIntegrity(vector<ServiceRecord>)` - Validates history |
| DataValidator | `validateForeignKeys()` - Ensures referential integrity |
| DataValidator | `checkForDuplicates(vector<T>)` - Finds duplicate IDs |
| DataValidator | `sanitizeFileData(string data)` - Cleans loaded data |
| DataValidator | `repairData(vector<T>)` - Attempts to fix invalid data |
| **Validation Checks** | |
| | **Vehicle Validation**: |
| | - Unique vehicle IDs |
| | - Valid year (1900-current) |
| | - VIN format (17 characters) |
| | - Non-negative mileage |
| | **Schedule Validation**: |
| | - References valid vehicle ID |
| | - References valid maintenance type ID |
| | - Valid dates |
| | - Non-negative costs |
| | **Service Record Validation**: |
| | - References valid vehicle ID |
| | - References valid maintenance type ID |
| | - Service date <= current date |
| | - Service mileage reasonable for vehicle |
| | **Foreign Key Validation**: |
| | - All schedule.vehicleId exists in vehicles |
| | - All record.vehicleId exists in vehicles |
| | - All schedule.typeId exists in types |
| | - All record.typeId exists in types |
| FileManager | `loadAllData()` - Calls validation after loading |
| **Error Handling** | |
| | - Log validation errors |
| | - Skip invalid records (don't crash) |
| | - Report summary of issues to user |
| | - Offer to repair/remove invalid data |

---

## 7. USER INTERFACE REQUIREMENTS

### FR-7.1: Menu-Driven Console Interface
| Element | Details |
|---------|---------|
| **Requirement** | System shall provide a menu-driven console interface |
| **Architecture Layer** | Presentation Layer |
| **Component** | Main Menu |
| **Primary Class** | `Menu` |
| **Supporting Classes** | `UIManager`, `InputValidator` |
| **Key Methods** | |
| Menu | `displayMenu()` - Shows main menu options |
| Menu | `displayVehicleMenu()` - Vehicle submenu |
| Menu | `displayMaintenanceMenu()` - Maintenance submenu |
| Menu | `displayReportMenu()` - Report submenu |
| Menu | `run()` - Main menu loop |
| Menu | `processChoice(int choice)` - Routes to appropriate handler |
| Menu | `handleVehicleOperations(int choice)` - Handles vehicle menu |
| Menu | `handleMaintenanceOperations(int choice)` - Handles maintenance menu |
| Menu | `handleReportOperations(int choice)` - Handles report menu |
| **Menu Structure** | |
| | **Main Menu**: |
| | 1. Vehicle Management |
| | 2. Maintenance Scheduling |
| | 3. View Reminders |
| | 4. Service History |
| | 5. Reports |
| | 6. Settings |
| | 7. Exit |
| | **Vehicle Submenu**: |
| | 1. Add Vehicle |
| | 2. Update Vehicle |
| | 3. Delete Vehicle |
| | 4. List All Vehicles |
| | 5. Update Mileage |
| | 6. Back to Main Menu |
| UIManager | `displayMenuHeader()` - Shows application header |
| UIManager | `displayMenuOptions(vector<string>)` - Shows menu items |
| UIManager | `displayMenuFooter()` - Shows navigation help |
| InputValidator | `validateMenuChoice(string input, int min, int max)` - Validates selection |

---

### FR-7.2: Clear Prompts and Instructions
| Element | Details |
|---------|---------|
| **Requirement** | System shall display clear prompts and instructions |
| **Architecture Layer** | Presentation Layer |
| **Component** | UI Manager |
| **Primary Class** | `UIManager` |
| **Key Methods** | |
| UIManager | `displayPrompt(string message)` - Shows prompt to user |
| UIManager | `displayInstruction(string instruction)` - Shows how-to message |
| UIManager | `displayHelp(string context)` - Context-sensitive help |
| UIManager | `displayFieldDescription(string field)` - Explains input fields |
| UIManager | `displayExamples(string inputType)` - Shows format examples |
| **Example Prompts** | |
| | "Enter vehicle make: " |
| | "Enter VIN (17 characters): " |
| | "Enter purchase date (MM/DD/YYYY): " |
| | "Enter current mileage: " |
| | "Select maintenance type (1-8): " |
| **Example Instructions** | |
| | "VIN must be exactly 17 characters" |
| | "Date format: MM/DD/YYYY (e.g., 01/15/2024)" |
| | "Mileage must be a positive number" |
| | "Press Enter to continue..." |
| UIManager | `formatInstruction(string text)` - Adds formatting (colors, boxes) |
| UIManager | `displayNavigationHelp()` - Shows available commands |

---

### FR-7.3: Validate All User Inputs
| Element | Details |
|---------|---------|
| **Requirement** | System shall validate all user inputs |
| **Architecture Layer** | Presentation Layer |
| **Component** | Input Validator |
| **Primary Class** | `InputValidator` |
| **Key Methods** | |
| InputValidator | `validateInteger(string input)` - Validates and converts to int |
| InputValidator | `validateFloat(string input)` - Validates and converts to float |
| InputValidator | `validateDate(string input)` - Validates date format and value |
| InputValidator | `validateMileage(int mileage)` - Validates mileage value |
| InputValidator | `validateVIN(string vin)` - Validates VIN format |
| InputValidator | `validateYear(int year)` - Validates year range |
| InputValidator | `validateCost(float cost)` - Validates cost value |
| InputValidator | `validateStringLength(string input, int min, int max)` - Length check |
| InputValidator | `sanitizeInput(string input)` - Removes dangerous characters |
| InputValidator | `isEmpty(string input)` - Checks for empty input |
| InputValidator | `isNumeric(string input)` - Checks if string is number |
| InputValidator | `isAlphanumeric(string input)` - Checks alphanumeric |
| **Validation Rules** | |
| | **Integer**: Must be numeric, within valid range |
| | **Float**: Must be numeric, non-negative for costs |
| | **Date**: Must match MM/DD/YYYY, must be valid date, reasonable range |
| | **Mileage**: Must be non-negative, < 1,000,000 |
| | **VIN**: Must be exactly 17 alphanumeric characters |
| | **Year**: Must be 1900 <= year <= current year + 1 |
| | **String**: Must not contain special characters (for file safety) |
| InputValidator | `getValidatedInteger(string prompt, int min, int max)` - Prompt and validate |
| InputValidator | `getValidatedDate(string prompt)` - Prompt and validate date |
| InputValidator | `retryOnInvalid(string prompt, function validator)` - Retry loop |

---

### FR-7.4: Error Messages for Invalid Operations
| Element | Details |
|---------|---------|
| **Requirement** | System shall provide error messages for invalid operations |
| **Architecture Layer** | Presentation Layer |
| **Component** | UI Manager |
| **Primary Class** | `UIManager` |
| **Key Methods** | |
| UIManager | `displayError(string message)` - Shows error message |
| UIManager | `displayWarning(string message)` - Shows warning message |
| UIManager | `displayValidationError(string field, string reason)` - Validation errors |
| UIManager | `displayOperationError(string operation, string reason)` - Operation errors |
| UIManager | `formatErrorMessage(string message)` - Adds formatting (red text, borders) |
| UIManager | `displayErrorWithSuggestion(string error, string suggestion)` - Error + help |
| **Error Categories** | |
| | **Validation Errors**: |
| | "Invalid date format. Please use MM/DD/YYYY" |
| | "VIN must be exactly 17 characters" |
| | "Mileage must be a positive number" |
| | **Operation Errors**: |
| | "Vehicle not found with ID: 123" |
| | "Cannot delete vehicle with scheduled maintenance" |
| | "Schedule already completed" |
| | **File Errors**: |
| | "Unable to save data. Check file permissions" |
| | "Data file not found. Creating new file..." |
| | **Business Logic Errors**: |
| | "New mileage cannot be less than current mileage" |
| | "Cannot reschedule completed maintenance" |
| | "Duplicate VIN already exists" |
| UIManager | `displayExceptionMessage(exception& e)` - Shows exception details |
| UIManager | `logError(string message)` - Logs to error file |

---

### FR-7.5: Navigation Between Modules
| Element | Details |
|---------|---------|
| **Requirement** | System shall support navigation between different modules |
| **Architecture Layer** | Presentation Layer |
| **Component** | Main Menu |
| **Primary Class** | `Menu` |
| **Key Methods** | |
| Menu | `displayMainMenu()` - Shows main menu |
| Menu | `navigateToVehicleMenu()` - Goes to vehicle module |
| Menu | `navigateToMaintenanceMenu()` - Goes to maintenance module |
| Menu | `navigateToReminderView()` - Goes to reminder view |
| Menu | `navigateToHistoryMenu()` - Goes to history module |
| Menu | `navigateToReportMenu()` - Goes to report module |
| Menu | `navigateToSettings()` - Goes to settings |
| Menu | `returnToMainMenu()` - Returns from submenu |
| Menu | `exitApplication()` - Exits with cleanup |
| **Navigation Stack** | |
| Menu | `stack<string> navigationStack` - Tracks navigation path |
| Menu | `pushMenu(string menuName)` - Adds to stack |
| Menu | `popMenu()` - Returns to previous menu |
| Menu | `getCurrentMenu()` - Gets current menu context |
| UIManager | `displayBreadcrumb()` - Shows navigation path (Main > Vehicles > Add) |
| UIManager | `displayBackOption()` - Shows "Back to previous menu" |
| **Special Navigation** | |
| Menu | `quickNavigate(string menuCode)` - Jump to menu by code |
| Menu | `displayQuickAccessKeys()` - Shows keyboard shortcuts |
| | Example: V = Vehicles, M = Maintenance, R = Reminders |

---

## 8. NON-FUNCTIONAL REQUIREMENTS TRACEABILITY

### NFR-1.1: Load and Display Within 2 Seconds
| Element | Details |
|---------|---------|
| **Requirement** | System shall load and display data within 2 seconds |
| **Architecture Layer** | All Layers |
| **Components** | File Manager, Data Parser, UI Manager |
| **Implementation Strategies** | |
| FileManager | `loadAllData()` - Optimized file reading |
| FileManager | Use buffered I/O for faster reads |
| FileManager | Lazy loading: load only needed data |
| DataParser | Efficient parsing algorithms (no regex) |
| DataParser | Pre-compiled parsing patterns |
| VehicleManager | Use vector for O(1) access by index |
| MaintenanceManager | Index by vehicle ID for fast lookups |
| UIManager | `displayDataInChunks()` - Paginated display for large datasets |
| **Performance Optimizations** | |
| | - Use `vector::reserve()` to pre-allocate memory |
| | - Minimize string copying (use const references) |
| | - Cache frequently accessed data |
| | - Avoid unnecessary object creation |

---

### NFR-1.2: Handle Up to 100 Vehicles Efficiently
| Element | Details |
|---------|---------|
| **Requirement** | System shall handle up to 100 vehicles efficiently |
| **Architecture Layer** | Business Logic + Data Persistence |
| **Components** | Vehicle Manager, Maintenance Manager |
| **Implementation Strategies** | |
| VehicleManager | `vector<Vehicle> vehicles` - Efficient storage (not linked list) |
| VehicleManager | `map<int, int> vehicleIdToIndex` - O(log n) lookup by ID |
| MaintenanceManager | `map<int, vector<Schedule>> schedulesByVehicle` - Indexed by vehicle |
| MaintenanceManager | `map<int, vector<ServiceRecord>> historyByVehicle` - Indexed by vehicle |
| **Scalability Considerations** | |
| | - 100 vehicles × 10 avg schedules = 1000 schedules (easily manageable) |
| | - 100 vehicles × 50 avg history records = 5000 records (still efficient) |
| | - File size estimate: ~500KB total (well under 10MB limit) |

---

### NFR-1.3: Search Operations Within 1 Second
| Element | Details |
|---------|---------|
| **Requirement** | Search operations shall complete within 1 second |
| **Architecture Layer** | Business Logic Layer |
| **Components** | Vehicle Manager, Maintenance Manager |
| **Implementation Strategies** | |
| VehicleManager | `findByVIN(string vin)` - Use hash map for O(1) lookup |
| VehicleManager | `findByMakeModel(string make, string model)` - Linear search acceptable |
| MaintenanceManager | `getVehicleHistory(int vehicleId)` - Use indexed map |
| ReminderManager | `checkUpcoming()` - Use sorted schedule list |
| ReminderManager | `binarySearchByDate(Date d)` - O(log n) search |
| **Indexing Strategy** | |
| | `map<string, int> vinIndex` - VIN to vehicle ID |
| | `map<int, vector<int>> vehicleSchedules` - Vehicle ID to schedule IDs |
| | `multimap<Date, int> schedulesByDate` - Date to schedule ID (sorted) |

---

### NFR-2.1: No Crashes on Invalid Input
| Element | Details |
|---------|---------|
| **Requirement** | System shall not crash on invalid input |
| **Architecture Layer** | All Layers |
| **Components** | Input Validator, Error Handlers |
| **Implementation Strategies** | |
| InputValidator | All validation methods return bool (success/failure) |
| InputValidator | `validateWithRetry()` - Allows multiple attempts |
| Menu | `processChoice()` - Wrapped in try-catch |
| VehicleManager | All methods validate parameters before proceeding |
| FileManager | All file operations wrapped in try-catch |
| **Exception Hierarchy** | |
| | `class ValidationException : public exception` |
| | `class FileException : public exception` |
| | `class DataIntegrityException : public exception` |
| **Error Handling Pattern** | |
```cpp
try {
    // Critical operation
} catch (FileException& e) {
    UIManager::displayError(e.what());
    // Graceful recovery
} catch (ValidationException& e) {
    UIManager::displayValidationError(e.what());
    // Retry prompt
} catch (exception& e) {
    UIManager::displayError("Unexpected error");
    // Log and continue
}
```

---

### NFR-2.2: Maintain Data Integrity
| Element | Details |
|---------|---------|
| **Requirement** | System shall maintain data integrity during operations |
| **Architecture Layer** | Business Logic + Data Persistence |
| **Components** | All Managers, File Manager, Data Validator |
| **Implementation Strategies** | |
| FileManager | `beginTransaction()` - Mark start of operation |
| FileManager | `commit()` - Finalize changes |
| FileManager | `rollback()` - Revert on error |
| VehicleManager | Validate all relationships before delete |
| MaintenanceManager | Cascade updates (delete vehicle → delete schedules) |
| DataValidator | `validateForeignKeys()` - Before save |
| **Integrity Constraints** | |
| | - No orphaned schedules (all reference valid vehicles) |
| | - No orphaned service records |
| | - Unique IDs within entity type |
| | - Mileage never decreases |
| | - Completed schedules have service records |

---

### NFR-2.3: Automatic Backups Before Destructive Operations
| Element | Details |
|---------|---------|
| **Requirement** | System shall create automatic backups before destructive operations |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | File Manager |
| **Implementation** | See FR-6.4 above |
| **Destructive Operations** | |
| | - Delete vehicle |
| | - Delete schedule |
| | - Delete service record |
| | - Bulk data modifications |
| **Auto-Backup Triggers** | |
| VehicleManager | `deleteVehicle()` calls `FileManager::backupData()` first |
| MaintenanceManager | Destructive methods call backup first |
| FileManager | `saveAllData()` creates backup if last backup > 24 hours old |

---

### NFR-3.1: Intuitive and Easy to Navigate
| Element | Details |
|---------|---------|
| **Requirement** | Interface shall be intuitive and easy to navigate |
| **Architecture Layer** | Presentation Layer |
| **Component** | Menu, UI Manager |
| **Design Principles** | |
| | - Numbered menu options (1-7, not A-G) |
| | - Consistent menu structure across all submenus |
| | - Always show "Back" and "Exit" options |
| | - Display breadcrumb navigation |
| | - Clear visual separation between sections |
| UIManager | `displayMenuBox()` - Box drawing characters for clarity |
| UIManager | `useColorCoding()` - Color for errors (red), success (green), etc. |
| UIManager | `displayInstructions()` - Always show what to do next |
| Menu | Logical grouping: All vehicle ops in one menu, etc. |

---

### NFR-3.2: Clear and Actionable Error Messages
| Element | Details |
|---------|---------|
| **Requirement** | Error messages shall be clear and actionable |
| **Architecture Layer** | Presentation Layer |
| **Component** | UI Manager |
| **Implementation** | See FR-7.4 above |
| **Message Format** | |
| | **Bad**: "Error 123" |
| | **Good**: "Invalid date format. Please use MM/DD/YYYY (e.g., 01/15/2024)" |
| UIManager | Always include: What went wrong + How to fix it |
| UIManager | Provide examples of correct input |
| UIManager | Offer to retry or cancel operation |

---

### NFR-3.3: Help Information Available
| Element | Details |
|---------|---------|
| **Requirement** | Help information shall be available for all features |
| **Architecture Layer** | Presentation Layer |
| **Component** | UI Manager, Menu |
| **Key Methods** | |
| UIManager | `displayHelp(string topic)` - Shows help for specific topic |
| UIManager | `displayGeneralHelp()` - Shows overview help |
| Menu | `handleHelpRequest(string context)` - Context-sensitive help |
| **Help Topics** | |
| | - How to add a vehicle |
| | - How to schedule maintenance |
| | - Understanding reminders |
| | - Viewing service history |
| | - Exporting data |
| | - Backup and restore |
| Menu | Special key: '?' shows help for current screen |
| UIManager | `displayTooltip(string field)` - Field-level help |

---

### NFR-6.1: Validate All File Operations
| Element | Details |
|---------|---------|
| **Requirement** | System shall validate all file operations |
| **Architecture Layer** | Data Persistence Layer |
| **Component** | File Manager, Data Validator |
| **Key Methods** | |
| FileManager | `validateFilePath(string path)` - Checks path safety |
| FileManager | `checkFilePermissions(string filename)` - Verifies read/write access |
| FileManager | `validateFileSize(string filename)` - Checks size limit (10MB) |
| FileManager | `preventPathTraversal(string filename)` - Security check |
| FileManager | `ensureDataDirectory()` - Creates directory if missing |
| **Security Checks** | |
| | - No absolute paths from user input |
| | - No ".." in file paths |
| | - Restrict to data/ and backups/ directories |
| | - Check available disk space before write |
| DataValidator | `validateFileFormat(string filename)` - See FR-6.5 above |

---

### NFR-6.2: Prevent Buffer Overflows and Memory Leaks
| Element | Details |
|---------|---------|
| **Requirement** | System shall prevent buffer overflows and memory leaks |
| **Architecture Layer** | All Layers |
| **Implementation Strategies** | |
| | **Use Standard Library Containers**: |
| | - `std::vector` instead of raw arrays |
| | - `std::string` instead of char arrays |
| | - `std::map` for key-value storage |
| | **RAII Principles**: |
| | - All resources managed by objects |
| | - Destructors clean up resources |
| | - No manual `new`/`delete` |
| | **Smart Pointers** (if needed): |
| | - `std::unique_ptr` for ownership |
| | - `std::shared_ptr` for shared resources |
| InputValidator | `sanitizeInput()` - Limits input length |
| InputValidator | Max string length constants (e.g., MAX_VIN_LENGTH = 17) |
| FileManager | Use `ifstream`/`ofstream` (auto-close on destruction) |
| **Testing** | |
| | - Valgrind for memory leak detection |
| | - AddressSanitizer for buffer overflows |

---

### NFR-6.3: Sanitize User Inputs
| Element | Details |
|---------|---------|
| **Requirement** | System shall sanitize user inputs |
| **Architecture Layer** | Presentation Layer |
| **Component** | Input Validator |
| **Key Methods** | |
| InputValidator | `sanitizeInput(string input)` - Removes dangerous characters |
| InputValidator | `removeControlCharacters(string input)` - Strips \0, \r\n, etc. |
| InputValidator | `escapeSpecialCharacters(string input)` - Escapes for file storage |
| InputValidator | `trimWhitespace(string input)` - Removes leading/trailing spaces |
| InputValidator | `limitLength(string input, int maxLength)` - Truncates long input |
| **Sanitization Rules** | |
| | - Remove: \0, \r, \n in single-line fields |
| | - Escape: Pipe |, Comma , if used as delimiter |
| | - Trim: Leading/trailing whitespace |
| | - Validate: No file path characters in names (/, \, :) |
| | - Length limits: Make/Model: 50 chars, VIN: 17, etc. |
| **Applied To** | All user inputs before: |
| | - Storing in data structures |
| | - Writing to files |
| | - Displaying to screen |

---

## 9. CROSS-REFERENCE SUMMARY

### By Functional Area

#### Vehicle Management
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-1.1 Add | VehicleManager | addVehicle(), generateVehicleId() |
| FR-1.2 Update | VehicleManager | updateVehicle(), getVehicle() |
| FR-1.3 Delete | VehicleManager | deleteVehicle(), vehicleExists() |
| FR-1.4 List | VehicleManager, UIManager | getAllVehicles(), displayVehicleList() |
| FR-1.5 Mileage | VehicleManager | updateMileage() |

#### Maintenance Types
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-2.1 Predefined | MaintenanceManager, MaintenanceType | loadDefaultMaintenanceTypes(), factory methods |
| FR-2.2 Custom | MaintenanceManager | addMaintenanceType(), generateTypeId() |
| FR-2.3 Properties | MaintenanceType | Getters/Setters, validate() |

#### Scheduling
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-3.1 Schedule | MaintenanceManager | scheduleMaintenance() |
| FR-3.2 Properties | MaintenanceSchedule | Getters/Setters, updateStatus() |
| FR-3.3 Calculate | DateCalculator | calculateNextDueDate(), calculateNextDueMileage() |
| FR-3.4 Complete | MaintenanceManager | completeMaintenance(), addServiceRecord() |
| FR-3.5 Reschedule | MaintenanceManager | rescheduleMaintenance() |

#### Reminders
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-4.1 Startup Check | ReminderManager | checkAllReminders() |
| FR-4.2 Display | ReminderManager, UIManager | checkUpcoming(), checkOverdue(), displayReminders() |
| FR-4.3 Info | Reminder | Getters, prioritizeReminders() |

#### Service History
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-5.1 Maintain | MaintenanceManager | addServiceRecord(), getVehicleHistory() |
| FR-5.2 Properties | ServiceRecord | Getters/Setters, getFormattedRecord() |
| FR-5.3 View | MaintenanceManager, UIManager | getVehicleHistory(), displayServiceHistory() |
| FR-5.4 Filter | MaintenanceManager | filterByDateRange(), filterByMaintenanceType() |
| FR-5.5 Reports | ReportGenerator | generateServiceSummary(), generateCostAnalysis() |

#### Data Persistence
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-6.1 Save | FileManager, DataParser | saveAllData(), autoSave(), serialize methods |
| FR-6.2 Load | FileManager, DataParser | loadAllData(), deserialize methods |
| FR-6.3 Export CSV | DataParser | exportToCSV(), toCSVRow() |
| FR-6.4 Backup | FileManager | backupData(), restoreData() |
| FR-6.5 Validate | DataValidator | validateFileFormat(), checkDataIntegrity() |

#### User Interface
| Requirement | Class | Primary Methods |
|-------------|-------|-----------------|
| FR-7.1 Menu | Menu | displayMenu(), run(), processChoice() |
| FR-7.2 Prompts | UIManager | displayPrompt(), displayInstruction() |
| FR-7.3 Validation | InputValidator | validateInteger(), validateDate(), sanitizeInput() |
| FR-7.4 Errors | UIManager | displayError(), displayWarning() |
| FR-7.5 Navigation | Menu | navigateToXMenu(), returnToMainMenu() |

---

## 10. IMPLEMENTATION PRIORITY

### Phase 1: Core Data Models (Week 1)
1. Date class
2. Vehicle class
3. MaintenanceType class
4. MaintenanceSchedule class
5. ServiceRecord class

### Phase 2: Business Logic (Week 2-3)
1. VehicleManager
2. MaintenanceManager
3. DateCalculator
4. InputValidator

### Phase 3: Data Persistence (Week 3-4)
1. FileManager
2. DataParser
3. DataValidator

### Phase 4: Reminders & Reports (Week 4)
1. ReminderManager
2. ReportGenerator

### Phase 5: User Interface (Week 5)
1. Menu
2. UIManager
3. Integration and testing

---

**End of Traceability Matrix**

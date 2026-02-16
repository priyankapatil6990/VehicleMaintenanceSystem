# Vehicle Maintenance Reminder System - Architecture Document

## 1. System Architecture Overview

The Vehicle Maintenance Reminder System follows a layered, object-oriented architecture with clear separation of concerns.

---

## 2. Architecture Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                      PRESENTATION LAYER                         │
│  ┌──────────────┐  ┌──────────────┐  ┌─────────────────────┐  │
│  │   Main Menu  │  │  UI Manager  │  │  Input Validator    │  │
│  │              │  │              │  │                     │  │
│  └──────────────┘  └──────────────┘  └─────────────────────┘  │
└────────────────────────────┬────────────────────────────────────┘
                             │
                             ▼
┌─────────────────────────────────────────────────────────────────┐
│                      BUSINESS LOGIC LAYER                       │
│  ┌──────────────────┐  ┌──────────────────┐  ┌──────────────┐ │
│  │ Vehicle Manager  │  │ Maintenance Mgr  │  │Reminder Mgr  │ │
│  │  - Add Vehicle   │  │  - Schedule      │  │ - Check Due  │ │
│  │  - Update Info   │  │  - Complete      │  │ - Generate   │ │
│  │  - Delete        │  │  - Reschedule    │  │ - Display    │ │
│  │  - List All      │  │  - View History  │  │              │ │
│  └──────────────────┘  └──────────────────┘  └──────────────┘ │
│                                                                  │
│  ┌──────────────────┐  ┌──────────────────┐                   │
│  │   Report Gen.    │  │  Date Calculator │                   │
│  │  - Service Hist  │  │  - Due Dates     │                   │
│  │  - Cost Summary  │  │  - Intervals     │                   │
│  └──────────────────┘  └──────────────────┘                   │
└────────────────────────────┬────────────────────────────────────┘
                             │
                             ▼
┌─────────────────────────────────────────────────────────────────┐
│                         DATA MODEL LAYER                        │
│  ┌──────────────┐  ┌─────────────────┐  ┌──────────────────┐  │
│  │   Vehicle    │  │ MaintenanceType │  │MaintenanceSchedule│ │
│  │              │  │                 │  │                  │  │
│  └──────────────┘  └─────────────────┘  └──────────────────┘  │
│                                                                  │
│  ┌──────────────┐  ┌─────────────────┐  ┌──────────────────┐  │
│  │ServiceRecord │  │      Date       │  │      Enums       │  │
│  │              │  │                 │  │   (Status, etc)  │  │
│  └──────────────┘  └─────────────────┘  └──────────────────┘  │
└────────────────────────────┬────────────────────────────────────┘
                             │
                             ▼
┌─────────────────────────────────────────────────────────────────┐
│                    DATA PERSISTENCE LAYER                       │
│  ┌──────────────────┐  ┌──────────────────┐  ┌──────────────┐ │
│  │   File Manager   │  │   Data Parser    │  │Data Validator│ │
│  │  - Save          │  │  - Serialize     │  │ - Integrity  │ │
│  │  - Load          │  │  - Deserialize   │  │ - Sanitize   │ │
│  │  - Backup        │  │  - CSV Export    │  │              │ │
│  └──────────────────┘  └──────────────────┘  └──────────────┘ │
└────────────────────────────┬────────────────────────────────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │   File System   │
                    │  - vehicles.dat │
                    │  - schedule.dat │
                    │  - history.dat  │
                    │  - types.dat    │
                    └─────────────────┘
```

---

## 3. Component Details

### 3.1 Presentation Layer

#### Main Menu
- **Responsibility**: Display main application menu and route user choices
- **Key Methods**:
  - `displayMenu()`
  - `processChoice(int choice)`
  - `run()`

#### UI Manager
- **Responsibility**: Handle all user interface operations
- **Key Methods**:
  - `displayVehicleList(vector<Vehicle>)`
  - `displayMaintenanceSchedule(vector<Schedule>)`
  - `displayServiceHistory(vector<Record>)`
  - `displayReminders(vector<Reminder>)`
  - `formatOutput()`

#### Input Validator
- **Responsibility**: Validate all user inputs
- **Key Methods**:
  - `validateInteger(string input)`
  - `validateDate(string input)`
  - `validateMileage(int mileage)`
  - `validateVIN(string vin)`
  - `sanitizeInput(string input)`

---

### 3.2 Business Logic Layer

#### Vehicle Manager
- **Responsibility**: Manage vehicle CRUD operations
- **Key Attributes**:
  - `vector<Vehicle> vehicles`
  - `int nextVehicleId`
- **Key Methods**:
  - `addVehicle(Vehicle v)`
  - `updateVehicle(int id, Vehicle v)`
  - `deleteVehicle(int id)`
  - `getVehicle(int id)`
  - `getAllVehicles()`
  - `updateMileage(int id, int mileage)`

#### Maintenance Manager
- **Responsibility**: Manage maintenance scheduling and service records
- **Key Attributes**:
  - `vector<MaintenanceSchedule> schedules`
  - `vector<ServiceRecord> history`
  - `vector<MaintenanceType> types`
- **Key Methods**:
  - `scheduleMainten(int vehicleId, int typeId)`
  - `completeMainten(int scheduleId, ServiceRecord record)`
  - `rescheduleMainten(int scheduleId, Date newDate)`
  - `getVehicleHistory(int vehicleId)`
  - `addMaintenanceType(MaintenanceType type)`

#### Reminder Manager
- **Responsibility**: Generate and manage maintenance reminders
- **Key Methods**:
  - `checkUpcoming(Date currentDate, int days)`
  - `checkOverdue(Date currentDate)`
  - `generateReminders(vector<Schedule>, vector<Vehicle>)`
  - `prioritizeReminders(vector<Reminder>)`
  - `displayActiveReminders()`

#### Report Generator
- **Responsibility**: Create reports and summaries
- **Key Methods**:
  - `generateServiceSummary(int vehicleId)`
  - `generateCostAnalysis(int vehicleId, DateRange)`
  - `exportToCSV(string filename)`

#### Date Calculator
- **Responsibility**: Calculate due dates and intervals
- **Key Methods**:
  - `calculateNextDueDate(Date lastService, int interval)`
  - `calculateNextDueMileage(int currentMileage, int interval)`
  - `daysBetween(Date d1, Date d2)`
  - `isOverdue(Date dueDate, Date currentDate)`

---

### 3.3 Data Model Layer

#### Vehicle Class
```cpp
class Vehicle {
private:
    int vehicleId;
    string make;
    string model;
    int year;
    string vin;
    Date purchaseDate;
    int currentMileage;

public:
    // Constructors, getters, setters
    Vehicle();
    Vehicle(string make, string model, int year, string vin);

    // Methods
    void updateMileage(int newMileage);
    string getDisplayInfo();
};
```

#### MaintenanceType Class
```cpp
class MaintenanceType {
private:
    int typeId;
    string name;
    string description;
    int mileageInterval;
    int timeInterval;
    float estimatedCost;

public:
    // Constructors, getters, setters
    MaintenanceType();
    MaintenanceType(string name, int mileageInt, int timeInt);
};
```

#### MaintenanceSchedule Class
```cpp
enum class Status { PENDING, COMPLETED, OVERDUE };

class MaintenanceSchedule {
private:
    int scheduleId;
    int vehicleId;
    int maintenanceTypeId;
    Date dueDate;
    int dueMileage;
    Status status;
    float estimatedCost;

public:
    // Constructors, getters, setters
    void updateStatus(Status newStatus);
    bool isDue(Date currentDate, int currentMileage);
};
```

#### ServiceRecord Class
```cpp
class ServiceRecord {
private:
    int recordId;
    int vehicleId;
    int maintenanceTypeId;
    Date serviceDate;
    int serviceMileage;
    string serviceProvider;
    float actualCost;
    string notes;

public:
    // Constructors, getters, setters
    string getFormattedRecord();
};
```

#### Date Class
```cpp
class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();
    Date(int d, int m, int y);

    bool isValid();
    Date addDays(int days);
    int daysBetween(Date other);
    bool operator<(const Date& other);
    bool operator>(const Date& other);
    string toString();
};
```

---

### 3.4 Data Persistence Layer

#### File Manager
- **Responsibility**: Handle file I/O operations
- **Key Methods**:
  - `saveVehicles(vector<Vehicle>, string filename)`
  - `loadVehicles(string filename)`
  - `saveSchedules(vector<Schedule>, string filename)`
  - `loadSchedules(string filename)`
  - `backupData()`
  - `restoreData(string backupFile)`

#### Data Parser
- **Responsibility**: Serialize/deserialize data
- **Key Methods**:
  - `vehicleToString(Vehicle v)`
  - `stringToVehicle(string data)`
  - `scheduleToString(Schedule s)`
  - `stringToSchedule(string data)`
  - `exportToCSV(vector<ServiceRecord>, string file)`

#### Data Validator
- **Responsibility**: Ensure data integrity
- **Key Methods**:
  - `validateFileFormat(string filename)`
  - `checkDataIntegrity(vector<Vehicle>)`
  - `sanitizeFileData(string data)`

---

## 4. Class Diagram

```
┌─────────────────────┐
│     Application     │
│─────────────────────│
│ - vehicleManager    │
│ - maintenanceManager│
│ - reminderManager   │
│ - fileManager       │
│─────────────────────│
│ + run()             │
│ + initialize()      │
│ + shutdown()        │
└──────────┬──────────┘
           │
           │ uses
           ▼
┌─────────────────────┐         ┌──────────────────────┐
│  VehicleManager     │◆───────▶│      Vehicle         │
│─────────────────────│1      * │──────────────────────│
│ - vehicles: vector  │         │ - vehicleId: int     │
│ - nextId: int       │         │ - make: string       │
│─────────────────────│         │ - model: string      │
│ + addVehicle()      │         │ - year: int          │
│ + updateVehicle()   │         │ - vin: string        │
│ + deleteVehicle()   │         │ - purchaseDate: Date │
│ + getVehicle()      │         │ - currentMileage: int│
└─────────────────────┘         └──────────────────────┘
           │
           │ uses
           ▼
┌──────────────────────┐        ┌───────────────────────┐
│ MaintenanceManager   │◆──────▶│ MaintenanceSchedule   │
│──────────────────────│1     * │───────────────────────│
│ - schedules: vector  │        │ - scheduleId: int     │
│ - history: vector    │        │ - vehicleId: int      │
│ - types: vector      │        │ - typeId: int         │
│──────────────────────│        │ - dueDate: Date       │
│ + schedule()         │        │ - dueMileage: int     │
│ + complete()         │        │ - status: Status      │
│ + getHistory()       │        └───────────────────────┘
└──────────────────────┘
           │◆
           │1
           │
           │*                   ┌───────────────────────┐
           └───────────────────▶│   ServiceRecord       │
                                │───────────────────────│
┌──────────────────────┐        │ - recordId: int       │
│  ReminderManager     │        │ - vehicleId: int      │
│──────────────────────│        │ - typeId: int         │
│ - reminders: vector  │        │ - serviceDate: Date   │
│──────────────────────│        │ - serviceMileage: int │
│ + checkUpcoming()    │        │ - provider: string    │
│ + checkOverdue()     │        │ - cost: float         │
│ + generate()         │        │ - notes: string       │
└──────────────────────┘        └───────────────────────┘

┌──────────────────────┐        ┌───────────────────────┐
│    FileManager       │        │   MaintenanceType     │
│──────────────────────│        │───────────────────────│
│ - dataPath: string   │        │ - typeId: int         │
│──────────────────────│        │ - name: string        │
│ + save()             │        │ - description: string │
│ + load()             │        │ - mileageInterval: int│
│ + backup()           │        │ - timeInterval: int   │
│ + export()           │        │ - estimatedCost: float│
└──────────────────────┘        └───────────────────────┘
```

---

## 5. Data Flow Diagram

### 5.1 Add Vehicle Flow
```
User → Main Menu → Vehicle Manager → Vehicle Object → File Manager → vehicles.dat
  ↑                                                                         │
  └─────────────────── Confirmation ◀────────────────────────────────────┘
```

### 5.2 Schedule Maintenance Flow
```
User → Main Menu → Maintenance Manager → Date Calculator
  │                       │                     │
  │                       ▼                     ▼
  │                  Vehicle Manager      Calculate Due Dates
  │                       │                     │
  │                       ▼                     │
  │                  Create Schedule ◀──────────┘
  │                       │
  │                       ▼
  │                  File Manager → schedule.dat
  │                       │
  └◀── Confirmation ◀─────┘
```

### 5.3 Check Reminders Flow
```
System Startup → Reminder Manager → Maintenance Manager → Get Schedules
                       │                                         │
                       │                  ┌──────────────────────┘
                       ▼                  ▼
                  Date Calculator → Check Due/Overdue
                       │
                       ▼
                  Prioritize Reminders
                       │
                       ▼
                  UI Manager → Display to User
```

---

## 6. File Structure

```
VehicleMaintenanceSystem/
│
├── src/
│   ├── main.cpp
│   │
│   ├── models/
│   │   ├── Vehicle.h
│   │   ├── Vehicle.cpp
│   │   ├── MaintenanceType.h
│   │   ├── MaintenanceType.cpp
│   │   ├── MaintenanceSchedule.h
│   │   ├── MaintenanceSchedule.cpp
│   │   ├── ServiceRecord.h
│   │   ├── ServiceRecord.cpp
│   │   ├── Date.h
│   │   └── Date.cpp
│   │
│   ├── managers/
│   │   ├── VehicleManager.h
│   │   ├── VehicleManager.cpp
│   │   ├── MaintenanceManager.h
│   │   ├── MaintenanceManager.cpp
│   │   ├── ReminderManager.h
│   │   └── ReminderManager.cpp
│   │
│   ├── persistence/
│   │   ├── FileManager.h
│   │   ├── FileManager.cpp
│   │   ├── DataParser.h
│   │   └── DataParser.cpp
│   │
│   ├── ui/
│   │   ├── Menu.h
│   │   ├── Menu.cpp
│   │   ├── UIManager.h
│   │   └── UIManager.cpp
│   │
│   └── utils/
│       ├── InputValidator.h
│       ├── InputValidator.cpp
│       ├── DateCalculator.h
│       └── DateCalculator.cpp
│
├── data/
│   ├── vehicles.dat
│   ├── schedules.dat
│   ├── history.dat
│   └── types.dat
│
├── backups/
│
├── docs/
│   ├── REQUIREMENTS.md
│   └── ARCHITECTURE.md
│
├── tests/
│   └── (unit tests)
│
├── Makefile
└── README.md
```

---

## 7. Design Patterns Used

### 7.1 Singleton Pattern
- **FileManager**: Ensures single instance for file operations
- **Application**: Single application instance

### 7.2 Manager Pattern
- **VehicleManager**: Centralized vehicle operations
- **MaintenanceManager**: Centralized maintenance operations
- **ReminderManager**: Centralized reminder logic

### 7.3 Data Access Object (DAO) Pattern
- **FileManager**: Abstracts data persistence
- **DataParser**: Handles serialization/deserialization

### 7.4 MVC-like Pattern
- **Models**: Data classes (Vehicle, Schedule, etc.)
- **View**: UI components (Menu, UIManager)
- **Controller**: Manager classes

---

## 8. Error Handling Strategy

### 8.1 Input Validation
- Validate all user inputs before processing
- Use InputValidator for consistency
- Display clear error messages

### 8.2 File Operations
- Check file existence before operations
- Handle file read/write errors gracefully
- Implement automatic backup before modifications

### 8.3 Exception Handling
```cpp
try {
    // Critical operations
} catch (FileException& e) {
    // Handle file errors
} catch (ValidationException& e) {
    // Handle validation errors
} catch (exception& e) {
    // Handle general errors
}
```

---

## 9. Memory Management

- Use RAII principles
- Smart pointers where appropriate
- Proper cleanup in destructors
- Avoid memory leaks through proper resource management

---

## 10. Testing Strategy

### 10.1 Unit Testing
- Test individual classes and methods
- Focus on business logic
- Test edge cases

### 10.2 Integration Testing
- Test interaction between components
- Test file I/O operations
- Test end-to-end workflows

### 10.3 User Acceptance Testing
- Verify all use cases work as expected
- Test usability and user experience

---

## 11. Performance Considerations

- Use efficient data structures (vectors for collections)
- Minimize file I/O operations
- Cache frequently accessed data
- Optimize search operations

---

## 12. Security Considerations

- Input sanitization to prevent buffer overflows
- File path validation
- Data integrity checks
- Secure data storage

---

**Document Version**: 1.0
**Last Updated**: January 26, 2026
**Status**: Draft

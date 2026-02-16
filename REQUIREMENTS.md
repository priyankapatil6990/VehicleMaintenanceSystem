# Vehicle Maintenance Reminder System - Requirements Document

## 1. Project Overview

### 1.1 Purpose
The Vehicle Maintenance Reminder System is a C++ application designed to help vehicle owners track maintenance schedules, receive timely reminders, and maintain a comprehensive service history for their vehicles.

### 1.2 Scope
- Single or multi-vehicle management
- Maintenance scheduling and tracking
- Automated reminder notifications
- Service history management
- Data persistence and retrieval
- User-friendly console interface

---

## 2. Functional Requirements

### 2.1 Vehicle Management
- **FR-1.1**: System shall allow users to add new vehicles with details:
  - Vehicle ID (auto-generated)
  - Make and Model
  - Year of manufacture
  - VIN (Vehicle Identification Number)
  - Purchase date
  - Current mileage/odometer reading

- **FR-1.2**: System shall allow users to update vehicle information
- **FR-1.3**: System shall allow users to delete vehicles from the system
- **FR-1.4**: System shall display list of all registered vehicles
- **FR-1.5**: System shall allow users to update current mileage

### 2.2 Maintenance Type Management
- **FR-2.1**: System shall support predefined maintenance types:
  - Oil Change
  - Tire Rotation
  - Brake Inspection
  - Battery Check
  - Air Filter Replacement
  - Transmission Service
  - Coolant Flush
  - General Inspection

- **FR-2.2**: System shall allow users to add custom maintenance types
- **FR-2.3**: Each maintenance type shall have:
  - Name
  - Description
  - Recommended interval (mileage-based)
  - Recommended interval (time-based)
  - Estimated cost range

### 2.3 Maintenance Scheduling
- **FR-3.1**: System shall allow users to schedule maintenance for a vehicle
- **FR-3.2**: Schedule shall include:
  - Vehicle ID
  - Maintenance type
  - Due date
  - Due mileage
  - Status (Pending/Completed/Overdue)
  - Estimated cost

- **FR-3.3**: System shall automatically calculate next due date based on:
  - Last service date + time interval
  - Current mileage + mileage interval

- **FR-3.4**: System shall allow users to mark maintenance as completed
- **FR-3.5**: System shall allow users to reschedule maintenance

### 2.4 Reminder System
- **FR-4.1**: System shall check for upcoming maintenance on startup
- **FR-4.2**: System shall display reminders for:
  - Overdue maintenance (past due date or mileage)
  - Upcoming maintenance (within 7 days or 500 miles)

- **FR-4.3**: Reminders shall show:
  - Vehicle identification
  - Maintenance type
  - Days until due / Mileage until due
  - Priority level (Critical/High/Medium/Low)

### 2.5 Service History
- **FR-5.1**: System shall maintain complete service history for each vehicle
- **FR-5.2**: Service record shall include:
  - Service ID (auto-generated)
  - Vehicle ID
  - Maintenance type
  - Service date
  - Mileage at service
  - Service provider/location
  - Cost
  - Notes/comments

- **FR-5.3**: System shall allow viewing service history by vehicle
- **FR-5.4**: System shall allow filtering service history by:
  - Date range
  - Maintenance type
  - Cost range

- **FR-5.5**: System shall generate service summary reports

### 2.6 Data Persistence
- **FR-6.1**: System shall save all data to file(s) automatically
- **FR-6.2**: System shall load existing data on startup
- **FR-6.3**: System shall support data export to CSV format
- **FR-6.4**: System shall support data backup functionality
- **FR-6.5**: System shall validate data integrity on load

### 2.7 User Interface
- **FR-7.1**: System shall provide a menu-driven console interface
- **FR-7.2**: System shall display clear prompts and instructions
- **FR-7.3**: System shall validate all user inputs
- **FR-7.4**: System shall provide error messages for invalid operations
- **FR-7.5**: System shall support navigation between different modules

---

## 3. Non-Functional Requirements

### 3.1 Performance
- **NFR-1.1**: System shall load and display data within 2 seconds
- **NFR-1.2**: System shall handle up to 100 vehicles efficiently
- **NFR-1.3**: Search operations shall complete within 1 second

### 3.2 Reliability
- **NFR-2.1**: System shall not crash on invalid input
- **NFR-2.2**: System shall maintain data integrity during operations
- **NFR-2.3**: System shall create automatic backups before destructive operations

### 3.3 Usability
- **NFR-3.1**: Interface shall be intuitive and easy to navigate
- **NFR-3.2**: Error messages shall be clear and actionable
- **NFR-3.3**: Help information shall be available for all features

### 3.4 Maintainability
- **NFR-4.1**: Code shall follow C++ best practices and coding standards
- **NFR-4.2**: Code shall be well-documented with comments
- **NFR-4.3**: System shall use modular design for easy updates

### 3.5 Portability
- **NFR-5.1**: System shall compile on Windows, Linux, and macOS
- **NFR-5.2**: System shall use standard C++ libraries (C++11 or later)

### 3.6 Security
- **NFR-6.1**: System shall validate all file operations
- **NFR-6.2**: System shall prevent buffer overflows and memory leaks
- **NFR-6.3**: System shall sanitize user inputs

---

## 4. System Constraints

### 4.1 Technical Constraints
- Must be developed in C++ (C++11 or later)
- Console-based application (no GUI)
- File-based data storage (no external database)
- Maximum file size: 10 MB

### 4.2 Development Constraints
- Must use object-oriented programming principles
- Must implement proper error handling
- Must include input validation

---

## 5. Use Cases

### 5.1 UC-01: Add New Vehicle
**Actor**: User
**Description**: User adds a new vehicle to the system
**Precondition**: System is running
**Postcondition**: Vehicle is saved in the system
**Main Flow**:
1. User selects "Add Vehicle" option
2. System prompts for vehicle details
3. User enters make, model, year, VIN, purchase date, mileage
4. System validates input
5. System generates unique vehicle ID
6. System saves vehicle data
7. System displays confirmation

### 5.2 UC-02: Schedule Maintenance
**Actor**: User
**Description**: User schedules maintenance for a vehicle
**Precondition**: At least one vehicle exists in the system
**Postcondition**: Maintenance is scheduled
**Main Flow**:
1. User selects "Schedule Maintenance" option
2. System displays list of vehicles
3. User selects a vehicle
4. System displays maintenance types
5. User selects maintenance type
6. System calculates due date and mileage
7. User confirms or modifies
8. System saves schedule
9. System displays confirmation

### 5.3 UC-03: View Reminders
**Actor**: System/User
**Description**: System displays upcoming and overdue maintenance
**Precondition**: System is running
**Postcondition**: Reminders are displayed
**Main Flow**:
1. System checks current date and vehicle mileages
2. System identifies overdue and upcoming maintenance
3. System categorizes by priority
4. System displays sorted list of reminders
5. User can take action on reminders

### 5.4 UC-04: Record Completed Service
**Actor**: User
**Description**: User records that maintenance was completed
**Precondition**: Scheduled maintenance exists
**Postcondition**: Service is recorded in history
**Main Flow**:
1. User selects "Complete Maintenance" option
2. System displays pending maintenance
3. User selects completed maintenance
4. System prompts for service details (date, mileage, cost, notes)
5. User enters details
6. System updates maintenance status
7. System creates service history record
8. System schedules next occurrence
9. System displays confirmation

### 5.5 UC-05: View Service History
**Actor**: User
**Description**: User views maintenance history for a vehicle
**Precondition**: At least one service record exists
**Postcondition**: Service history is displayed
**Main Flow**:
1. User selects "View Service History" option
2. System displays list of vehicles
3. User selects a vehicle
4. System retrieves service records
5. System displays records with details
6. User can filter or export data

---

## 6. Data Requirements

### 6.1 Data Entities

#### Vehicle
```
- vehicleId: int (primary key)
- make: string
- model: string
- year: int
- vin: string
- purchaseDate: Date
- currentMileage: int
```

#### MaintenanceType
```
- typeId: int (primary key)
- name: string
- description: string
- mileageInterval: int
- timeInterval: int (days)
- estimatedCost: float
```

#### MaintenanceSchedule
```
- scheduleId: int (primary key)
- vehicleId: int (foreign key)
- maintenanceTypeId: int (foreign key)
- dueDate: Date
- dueMileage: int
- status: enum (Pending/Completed/Overdue)
- estimatedCost: float
```

#### ServiceRecord
```
- recordId: int (primary key)
- vehicleId: int (foreign key)
- maintenanceTypeId: int (foreign key)
- serviceDate: Date
- serviceMileage: int
- serviceProvider: string
- actualCost: float
- notes: string
```

---

## 7. Assumptions and Dependencies

### 7.1 Assumptions
- Users will manually update vehicle mileage periodically
- Users have basic computer literacy
- System will be used on a single computer (not networked)

### 7.2 Dependencies
- C++ compiler supporting C++11 or later
- Standard C++ libraries
- File system access for data storage

---

## 8. Future Enhancements (Out of Scope for v1.0)

- GUI implementation
- Multi-user support
- Database integration
- Cloud synchronization
- Mobile app integration
- Email/SMS notifications
- Integration with service provider APIs
- Parts inventory management
- Cost tracking and analytics
- Fuel efficiency tracking
- Insurance and registration reminders

---

## 9. Acceptance Criteria

The system will be considered complete when:
1. All functional requirements (FR-1 through FR-7) are implemented
2. All non-functional requirements are met
3. All use cases can be successfully executed
4. System handles errors gracefully without crashes
5. Data persistence works correctly
6. Code is documented and follows best practices
7. Basic testing is completed

---

**Document Version**: 1.0
**Last Updated**: January 26, 2026
**Status**: Draft

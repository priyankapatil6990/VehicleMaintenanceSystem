# Vehicle Maintenance Reminder System

A comprehensive C++ console application for tracking vehicle maintenance schedules, managing service history, and receiving timely maintenance reminders.

## Project Overview

This system helps vehicle owners:
- Manage multiple vehicles
- Track maintenance schedules
- Receive automated reminders for upcoming/overdue maintenance
- Maintain complete service history
- Generate reports and export data

## Documentation

- [REQUIREMENTS.md](REQUIREMENTS.md) - Complete requirements specification
- [ARCHITECTURE.md](ARCHITECTURE.md) - System architecture and design details

## Features

### Vehicle Management
- Add, update, and delete vehicles
- Track vehicle details (make, model, year, VIN, mileage)
- Support for multiple vehicles

### Maintenance Scheduling
- Predefined maintenance types (Oil Change, Tire Rotation, etc.)
- Custom maintenance type support
- Time-based and mileage-based scheduling
- Automatic due date calculation

### Reminder System
- Automatic reminder checks on startup
- Overdue and upcoming maintenance alerts
- Priority-based reminder categorization
- Visual reminder display

### Service History
- Complete maintenance history per vehicle
- Service record details (date, mileage, cost, provider, notes)
- Filtering and search capabilities
- Report generation

### Data Management
- File-based data persistence
- Automatic data backup
- CSV export functionality
- Data integrity validation

## Technology Stack

- **Language**: C++ (C++11 or later)
- **Architecture**: Layered OOP architecture
- **Storage**: File-based (no external database required)
- **Interface**: Console/Terminal

## Project Structure

```
VehicleMaintenanceSystem/
├── src/
│   ├── main.cpp
│   ├── models/         # Data classes
│   ├── managers/       # Business logic
│   ├── persistence/    # File I/O
│   ├── ui/             # User interface
│   └── utils/          # Helper utilities
├── data/               # Data files
├── backups/            # Backup files
├── docs/               # Documentation
└── tests/              # Unit tests
```

## Getting Started

### Prerequisites
- C++ compiler with C++11 support (GCC, Clang, MSVC)
- Make (optional, for using Makefile)

### Building the Project
```bash
# Using g++
g++ -std=c++11 -o vehicle_maintenance src/main.cpp src/**/*.cpp

# Using make (once Makefile is created)
make
```

### Running the Application
```bash
./vehicle_maintenance
```

## Development Phases

### Phase 1: Core Data Models
- Implement Date class
- Implement Vehicle class
- Implement MaintenanceType class
- Implement MaintenanceSchedule class
- Implement ServiceRecord class

### Phase 2: Business Logic
- VehicleManager implementation
- MaintenanceManager implementation
- ReminderManager implementation
- DateCalculator utilities
- InputValidator utilities

### Phase 3: Data Persistence
- FileManager implementation
- DataParser for serialization
- Backup functionality
- CSV export

### Phase 4: User Interface
- Main menu system
- UIManager for display
- Input handling
- Error messages and help

### Phase 5: Testing & Refinement
- Unit testing
- Integration testing
- Bug fixes
- Performance optimization

## Use Cases

1. **Add New Vehicle** - Register a new vehicle in the system
2. **Schedule Maintenance** - Set up maintenance schedules
3. **View Reminders** - Check upcoming and overdue maintenance
4. **Record Service** - Log completed maintenance
5. **View History** - Review service history for vehicles

## Contributing

When contributing to this project:
1. Follow C++ best practices and coding standards
2. Document all classes and methods
3. Include error handling
4. Write unit tests for new features
5. Update documentation as needed

## License

[To be determined]

## Authors

[Your Name/Team]

## Version History

- **v1.0** (Planned) - Initial release with core features

## Contact

[Contact information]

---

**Status**: In Development
**Last Updated**: January 26, 2026

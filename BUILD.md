# Build Instructions

## Prerequisites

- CMake 3.10 or higher
- C++11 compatible compiler (GCC 4.8+, Clang 3.4+, MSVC 2015+)

## Building on Windows

### Using Visual Studio

1. Open Developer Command Prompt for Visual Studio

2. Navigate to project directory:
   ```cmd
   cd D:\CPP\VehicleMaintenanceSystem
   ```

3. Create build directory and generate project:
   ```cmd
   mkdir build
   cd build
   cmake ..
   ```

4. Build the project:
   ```cmd
   cmake --build . --config Release
   ```

5. Run the application:
   ```cmd
   bin\Release\VehicleMaintenanceSystem.exe
   ```

### Using MinGW

1. Open Command Prompt

2. Navigate to project directory:
   ```cmd
   cd D:\CPP\VehicleMaintenanceSystem
   ```

3. Create build directory and generate project:
   ```cmd
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   ```

4. Build:
   ```cmd
   mingw32-make
   ```

5. Run:
   ```cmd
   bin\VehicleMaintenanceSystem.exe
   ```

## Building on Linux/macOS

1. Open terminal

2. Navigate to project directory:
   ```bash
   cd /path/to/VehicleMaintenanceSystem
   ```

3. Create build directory and generate project:
   ```bash
   mkdir build && cd build
   cmake ..
   ```

4. Build:
   ```bash
   make
   ```

5. Run:
   ```bash
   ./bin/VehicleMaintenanceSystem
   ```

## Build Options

### Debug Build
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### Release Build
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
```

### Enable Tests (when implemented)
```bash
cmake -DBUILD_TESTS=ON ..
```

## Project Structure

```
VehicleMaintenanceSystem/
├── include/           # Header files
│   ├── Enums.h
│   ├── Date.h
│   ├── Vehicle.h
│   ├── MaintenanceType.h
│   ├── MaintenanceSchedule.h
│   ├── ServiceRecord.h
│   ├── Reminder.h
│   ├── DateCalculator.h
│   ├── InputValidator.h
│   ├── VehicleManager.h
│   ├── MaintenanceManager.h
│   ├── ReminderManager.h
│   ├── ReportGenerator.h
│   ├── FileManager.h
│   ├── DataParser.h
│   ├── DataValidator.h
│   ├── UIManager.h
│   ├── Menu.h
│   └── Application.h
├── src/               # Source files
│   ├── Date.cpp
│   ├── Vehicle.cpp
│   ├── MaintenanceType.cpp
│   ├── MaintenanceSchedule.cpp
│   ├── ServiceRecord.cpp
│   ├── Reminder.cpp
│   ├── DateCalculator.cpp
│   ├── InputValidator.cpp
│   ├── VehicleManager.cpp
│   ├── MaintenanceManager.cpp
│   ├── ReminderManager.cpp
│   ├── ReportGenerator.cpp
│   ├── FileManager.cpp
│   ├── DataParser.cpp
│   ├── DataValidator.cpp
│   ├── UIManager.cpp
│   ├── Menu.cpp
│   ├── Application.cpp
│   └── main.cpp
├── data/              # Data files (created at runtime)
├── backups/           # Backup files (created at runtime)
├── CMakeLists.txt     # CMake build configuration
├── README.md          # Project overview
├── REQUIREMENTS.md    # Requirements document
├── ARCHITECTURE.md    # Architecture documentation
├── TRACEABILITY.md    # Requirements traceability
└── BUILD.md           # This file
```

## Troubleshooting

### "CMake not found"
Ensure CMake is installed and added to your PATH.

### "Compiler not found"
- Windows: Install Visual Studio with C++ workload or MinGW
- Linux: `sudo apt-get install build-essential`
- macOS: `xcode-select --install`

### "Permission denied" errors
- Windows: Run as Administrator
- Linux/macOS: Check file permissions

### Application crashes on startup
- Ensure `data` and `backups` directories exist
- Check for corrupted data files

## Support

For issues, please check the project documentation or create an issue in the repository.

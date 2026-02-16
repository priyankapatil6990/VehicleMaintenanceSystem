#ifndef ENUMS_H
#define ENUMS_H

#include <string>

// Status enum for maintenance schedules
enum class Status {
    PENDING,
    COMPLETED,
    OVERDUE
};

// Priority enum for reminders
enum class Priority {
    CRITICAL,
    HIGH,
    MEDIUM,
    LOW
};

// Utility functions for enums
inline std::string statusToString(Status status) {
    switch (status) {
        case Status::PENDING: return "Pending";
        case Status::COMPLETED: return "Completed";
        case Status::OVERDUE: return "Overdue";
        default: return "Unknown";
    }
}

inline Status stringToStatus(const std::string& str) {
    if (str == "Pending" || str == "PENDING") return Status::PENDING;
    if (str == "Completed" || str == "COMPLETED") return Status::COMPLETED;
    if (str == "Overdue" || str == "OVERDUE") return Status::OVERDUE;
    return Status::PENDING;
}

inline std::string priorityToString(Priority priority) {
    switch (priority) {
        case Priority::CRITICAL: return "CRITICAL";
        case Priority::HIGH: return "HIGH";
        case Priority::MEDIUM: return "MEDIUM";
        case Priority::LOW: return "LOW";
        default: return "Unknown";
    }
}

inline Priority stringToPriority(const std::string& str) {
    if (str == "CRITICAL") return Priority::CRITICAL;
    if (str == "HIGH") return Priority::HIGH;
    if (str == "MEDIUM") return Priority::MEDIUM;
    if (str == "LOW") return Priority::LOW;
    return Priority::LOW;
}

#endif // ENUMS_H

#pragma once
#include <iostream>
#include <format>
#include <string>
#include <fstream>
#include <mutex>
#include <Windows.h>

inline bool debug = false;

FILE* stream = nullptr;
std::mutex logMutex;

void stopfnlogs() {
    freopen_s(&stream, "NUL", "w", stdout);
    freopen_s(&stream, "NUL", "w", stderr);
}

void restorelogs() {
    freopen_s(&stream, "CONOUT$", "w", stdout);
    freopen_s(&stream, "CONOUT$", "w", stderr);
}

enum class LogLevel {
    Log,
    Warning,
    Error,
    Debug,
    Fatal
};

inline const char* LogLevelToString(LogLevel level) {
    switch (level) {
    case LogLevel::Warning: return "Warning: ";
    case LogLevel::Error:   return "Error: ";
    case LogLevel::Debug:   return "Debug: ";
    case LogLevel::Fatal:   return "Fatal: ";
    default: return "";
    }
}

template<typename... Args>
void UELog(const char* category, LogLevel level, const std::string& format, Args&&... args) {
    if (level == LogLevel::Debug && !debug) return;

    std::string formatted = std::vformat(format, std::make_format_args(args...));
    std::string finalLog = std::format("{}: {}{}", category, LogLevelToString(level), formatted);

    {
        std::lock_guard<std::mutex> lock(logMutex);

        std::ofstream logFile("jungle.log", std::ios::app);
        if (logFile.is_open()) {
            logFile << finalLog << "\n";
        }

        restorelogs();
        std::cout << finalLog << "\n";
        stopfnlogs();
    }
}

#define LogStartup     "LogStartup"
#define LogGameMode    "LogGameMode"
#define LogGameplay    "LogGameplay"
#define LogWorld       "LogWorld"
#define LogInit        "LogInit"

#define UE_LOG(Category, Level, Format, ...) \
    UELog(Category, LogLevel::Level, Format, ##__VA_ARGS__)

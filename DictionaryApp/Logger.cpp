#include "pch.h"
#include "Logger.h"

#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger()
{
    file.open("log.txt", std::ios::app);
}

Logger& Logger::Instance()
{
    static Logger logger;
    return logger;
}

std::string Logger::GetTime()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm timeinfo;

    localtime_s(&timeinfo, &time);

    std::stringstream ss;

    ss << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S");

    return ss.str();
}

std::string Logger::LevelToString(LogLevel level)
{
    switch (level)
    {
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Warning:
        return "WARNING";
    case LogLevel::Error:
        return "ERROR";
    }

    return "";
}

void Logger::Log(LogLevel level, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mutex);

    file
        << GetTime()
        << " | "
        << LevelToString(level)
        << " | "
        << message
        << std::endl;
}
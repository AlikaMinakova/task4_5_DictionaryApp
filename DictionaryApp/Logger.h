#pragma once

#include <fstream>
#include <mutex>
#include <string>

enum class LogLevel
{
    Info,
    Warning,
    Error
};

class Logger
{
public:

    static Logger& Instance();

    void Log(LogLevel level, const std::string& message);

private:

    Logger();

    std::ofstream file;
    std::mutex mutex;

    std::string GetTime();
    std::string LevelToString(LogLevel level);
};
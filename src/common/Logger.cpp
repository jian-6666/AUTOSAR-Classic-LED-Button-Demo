#include "common/Logger.h"
#include <sstream>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::log(Level level, const std::string& module, const std::string& message) {
    std::cout << "[" << getTimestamp() << "] "
              << "[" << levelToString(level) << "] "
              << "[" << module << "] "
              << message << std::endl;
}

void Logger::debug(const std::string& module, const std::string& message) {
    log(Level::DEBUG, module, message);
}

void Logger::info(const std::string& module, const std::string& message) {
    log(Level::INFO, module, message);
}

void Logger::warning(const std::string& module, const std::string& message) {
    log(Level::WARNING, module, message);
}

void Logger::error(const std::string& module, const std::string& message) {
    log(Level::ERROR, module, message);
}

std::string Logger::getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto now_c = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_c), "%H:%M:%S") << "." << std::setw(3) << std::setfill('0') << ms.count();
    return ss.str();
}

std::string Logger::levelToString(Level level) {
    switch (level) {
        case Level::DEBUG: return "DEBUG";
        case Level::INFO: return "INFO";
        case Level::WARNING: return "WARNING";
        case Level::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
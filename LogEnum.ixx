export module Log:LogEnum;

import std;

// 1. 日志级别枚举（原有）
enum class LogLevel {
    DEBUG = 0,
    INFO,
    WARNING,
    ERROR,
    FATAL
};

// 2. 日志输出类型枚举（原有）
enum class LogType {
    CONSOLE, // 仅控制台输出
    FILE,    // 仅文件输出
    BOTH     // 控制台+文件都输出
};

// 字符串→LogLevel 映射（原有）
const std::map<std::string_view, LogLevel> LogLevelMap{
    {"DEBUG", LogLevel::DEBUG},
    {"INFO", LogLevel::INFO},
    {"WARNING", LogLevel::WARNING},
    {"ERROR", LogLevel::ERROR},
    {"FATAL", LogLevel::FATAL}
};

// 字符串→LogType 映射（原有）
const std::map<std::string_view, LogType> LogTypeMap{
    {"CONSOLE", LogType::CONSOLE},
    {"FILE", LogType::FILE},
    {"BOTH", LogType::BOTH}
};
//前向声明
std::string_view LevelToString(LogLevel level);
std::string_view TypeToString(LogType type);

// ========== LogLevel 双向转换（增强日志） ==========
const std::function<LogLevel(std::string_view)> stringToLogLevel{
    [](std::string_view Level) {
        std::println("LogEnum::stringToLogLevel lambda: 开始字符串转日志级别 - 输入='{}'", Level);

        // 查找映射
        auto it = LogLevelMap.find(Level);
        if (it != LogLevelMap.end()) {
            std::println("LogEnum::stringToLogLevel lambda: 查找成功 - 映射级别={}({})",
                        static_cast<int>(it->second), LevelToString(it->second));
            return it->second;
        }

        // 降级逻辑
        std::println("LogEnum::stringToLogLevel lambda: 警告 - 未找到'{}'对应的级别，降级为DEBUG", Level);
        return LogLevel::DEBUG;
    }
};

LogLevel StringToLevel(std::string_view Level) {
    std::println("=== LogEnum::StringToLevel: 接收字符串转日志级别请求 ===");
    LogLevel level = stringToLogLevel(Level);
    std::println("LogEnum::StringToLevel: 转换完成 - 输入='{}'，输出级别={}({})",
                Level, static_cast<int>(level), LevelToString(level));
    std::println("=== LogEnum::StringToLevel: 转换流程结束 ===");
    return level;
}

const std::function<std::string_view(LogLevel)> logLevelToString{
    [](LogLevel level) {
        std::println("LogEnum::logLevelToString lambda: 开始日志级别转字符串 - 输入级别={}", static_cast<int>(level));

        std::string_view result;
        switch (level) {
            case LogLevel::DEBUG: result = "DEBUG"; break;
            case LogLevel::INFO: result = "INFO"; break;
            case LogLevel::WARNING: result = "WARNING"; break;
            case LogLevel::ERROR: result = "ERROR"; break;
            case LogLevel::FATAL: result = "FATAL"; break;
            default:
                std::println("LogEnum::logLevelToString lambda: 警告 - 未知级别({})，降级为DEBUG", static_cast<int>(level));
                result = "DEBUG";
        }

        std::println("LogEnum::logLevelToString lambda: 转换完成 - 输出字符串='{}'", result);
        return result;
    }
};

std::string_view LevelToString(LogLevel level) {
    std::println("=== LogEnum::LevelToString: 接收日志级别转字符串请求 ===");
    std::string_view str = logLevelToString(level);
    std::println("LogEnum::LevelToString: 转换完成 - 输入级别={}，输出字符串='{}'",
                static_cast<int>(level), str);
    std::println("=== LogEnum::LevelToString: 转换流程结束 ===");
    return str;
}

// ========== LogType 双向转换（增强日志） ==========
const std::function<LogType(std::string_view)> stringToLogType{
    [](std::string_view Type) {
        std::println("LogEnum::stringToLogType lambda: 开始字符串转日志类型 - 输入='{}'", Type);

        // 查找映射
        auto it = LogTypeMap.find(Type);
        if (it != LogTypeMap.end()) {
            std::println("LogEnum::stringToLogType lambda: 查找成功 - 映射类型={}({})",
                        static_cast<int>(it->second), TypeToString(it->second));
            return it->second;
        }

        // 降级逻辑
        std::println("LogEnum::stringToLogType lambda: 警告 - 未找到'{}'对应的类型，降级为CONSOLE", Type);
        return LogType::CONSOLE;
    }
};

LogType StringToType(std::string_view Type) {
    std::println("=== LogEnum::StringToType: 接收字符串转日志类型请求 ===");
    LogType type = stringToLogType(Type);
    std::println("LogEnum::StringToType: 转换完成 - 输入='{}'，输出类型={}({})",
                Type, static_cast<int>(type), TypeToString(type));
    std::println("=== LogEnum::StringToType: 转换流程结束 ===");
    return type;
}

const std::function<std::string_view(LogType)> logTypeToString{
    [](LogType type) {
        std::println("LogEnum::logTypeToString lambda: 开始日志类型转字符串 - 输入类型={}", static_cast<int>(type));

        std::string_view result;
        switch (type) {
            case LogType::CONSOLE: result = "CONSOLE"; break;
            case LogType::FILE: result = "FILE"; break;
            case LogType::BOTH: result = "BOTH"; break;
            default:
                std::println("LogEnum::logTypeToString lambda: 警告 - 未知类型({})，降级为CONSOLE", static_cast<int>(type));
                result = "CONSOLE";
        }

        std::println("LogEnum::logTypeToString lambda: 转换完成 - 输出字符串='{}'", result);
        return result;
    }
};

std::string_view TypeToString(LogType type) {
    std::println("=== LogEnum::TypeToString: 接收日志类型转字符串请求 ===");
    std::string_view str = logTypeToString(type);
    std::println("LogEnum::TypeToString: 转换完成 - 输入类型={}，输出字符串='{}'",
                static_cast<int>(type), str);
    std::println("=== LogEnum::TypeToString: 转换流程结束 ===");
    return str;
}
export module Log:LogConfig;

import std;
import :LogEnum;

// 日志配置类（单例模式+链式调用+getter/setter双lambda+键值对配置）
export class LogConfig {
    // 配置项（私有，通过setter/getter访问）
    std::string log_level{};
    std::string log_file{};
    std::string log_type{};
    std::string max_size{};
    std::string log_format{};

    // 单例相关
    LogConfig();
    static std::function<LogConfig&()> getInstance;

    // 核心：getter lambda（负责配置获取/转换）
    std::function<LogLevel()> getLogLevel{};
    std::function<LogType()> getLogType{};
    std::function<std::string()> getLogFile{};
    std::function<std::string()> getMaxSize{};
    std::function<std::string()> getLogFormat{};

    // 核心：setter lambda（负责配置修改，依赖StringToLevel/StringToType内部降级）
    std::function<LogConfig&(const std::string&)> setLogLevel{};
    std::function<LogConfig&(const std::string&)> setLogType{};
    std::function<LogConfig&(const std::string&)> setLogFile{};
    std::function<LogConfig&(const std::string&)> setMaxSize{};
    std::function<LogConfig&(const std::string&)> setLogFormat{};

    // 私有辅助函数：确保文件目录存在（保存配置时使用）
    void ensureDirectoryExists(const std::string& filePath);

    // 私有辅助函数：修剪字符串前后空格（解析配置文件用）
    std::string trim(const std::string& str);

    // 私有辅助函数：替代isdigit（解决标红，兼容所有字符类型）
    bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }

public:
    // 禁止拷贝（单例模式）
    LogConfig(const LogConfig&) = delete;
    LogConfig& operator=(const LogConfig&) = delete;

    // Getter 方法声明
    LogLevel GetLogLevel();
    LogType GetLogType();
    std::string GetLogFile();
    std::string GetMaxSize();
    std::string GetLogFormat();

    // Setter 方法声明（返回自身引用，支持链式调用）
    LogConfig& SetLogLevel(const std::string& level);
    LogConfig& SetLogType(const std::string& type);
    LogConfig& SetLogFile(const std::string& file);
    LogConfig& SetMaxSize(const std::string& size);
    LogConfig& SetLogFormat(const std::string& format);

    // 配置持久化声明（也支持链式调用）
    LogConfig& SaveConfig(const std::string& configPath = "./log_config.txt");
    LogConfig& LoadConfig(const std::string& configPath = "./log_config.txt");

    // 单例获取接口
    static LogConfig& GetInstance();
};

// 单例初始化（带日志）
std::function<LogConfig&()> LogConfig::getInstance{
    []() -> LogConfig& {
        std::println("=== LogConfig::getInstance lambda: 开始创建单例实例 ===");
        static LogConfig instance;
        std::println("=== LogConfig::getInstance lambda: 单例实例创建完成 ===");
        return instance;
    }
};

// 私有辅助函数实现：修剪字符串前后空格
std::string LogConfig::trim(const std::string& str) {
    auto start = str.find_first_not_of(" \t\n\r");
    auto end = str.find_last_not_of(" \t\n\r");
    return (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// 私有辅助函数实现：确保文件目录存在
void LogConfig::ensureDirectoryExists(const std::string& filePath) {
    std::filesystem::path path(filePath);
    if (!std::filesystem::exists(path.parent_path())) {
        std::filesystem::create_directories(path.parent_path());
        std::println("LogConfig::ensureDirectoryExists: 创建配置文件目录 - '{}'", path.parent_path().string());
    }
}

// 构造函数（默认配置初始化 + getter/setter lambda 初始化）
LogConfig::LogConfig() :
    log_level("DEBUG"),
    log_file("app.log"),
    log_type("CONSOLE"),
    max_size("1024"),
    log_format("[%time%][%level%][%message%][%file%:%line%]")
{
    // ------------------------------ getter lambda 初始化（获取/转换）------------------------------
    getLogLevel = [this]() {
        std::println("LogConfig::getLogLevel lambda: 转换日志级别 - 字符串='{}'", log_level);
        LogLevel level = StringToLevel(log_level); // 内部已处理降级
        std::println("LogConfig::getLogLevel lambda: 转换完成 - 级别={}", LevelToString(level));
        return level;
    };

    getLogType = [this]() {
        std::println("LogConfig::getLogType lambda: 转换日志类型 - 字符串='{}'", log_type);
        LogType type = StringToType(log_type); // 内部已处理降级
        std::println("LogConfig::getLogType lambda: 转换完成 - 类型={}", TypeToString(type));
        return type;
    };

    getLogFile = [this]() {
        std::println("LogConfig::getLogFile lambda: 获取日志文件路径 - 值='{}'", log_file);
        return log_file;
    };

    getMaxSize = [this]() {
        std::println("LogConfig::getMaxSize lambda: 获取日志最大大小 - 值='{}'字节", max_size);
        return max_size;
    };

    getLogFormat = [this]() {
        std::println("LogConfig::getLogFormat lambda: 获取日志格式 - 格式串='{}'", log_format);
        return log_format;
    };

    // ------------------------------ setter lambda 初始化（直接赋值，依赖底层方法降级）------------------------------
    setLogLevel = [this](const std::string& level) -> LogConfig& {
        std::println("LogConfig::setLogLevel lambda: 设置日志级别 - 待设置值='{}'", level);
        // 直接赋值，StringToLevel内部已处理无效值降级
        log_level = level;
        std::println("LogConfig::setLogLevel lambda: 级别设置完成（底层已自动处理无效值降级）");
        return *this; // 返回自身引用，支持链式调用
    };

    setLogType = [this](const std::string& type) -> LogConfig& {
        std::println("LogConfig::setLogType lambda: 设置日志类型 - 待设置值='{}'", type);
        // 直接赋值，StringToType内部已处理无效值降级
        log_type = type;
        std::println("LogConfig::setLogType lambda: 类型设置完成（底层已自动处理无效值降级）");
        return *this;
    };

    setLogFile = [this](const std::string& file) -> LogConfig& {
        std::println("LogConfig::setLogFile lambda: 设置日志文件路径 - 待设置值='{}'", file);
        // 路径为空则用默认值，否则直接赋值
        log_file = file.empty() ? "app.log" : file;
        std::println("LogConfig::setLogFile lambda: 路径设置完成 - 最终路径='{}'", log_file);
        return *this;
    };

    setMaxSize = [this](const std::string& size) -> LogConfig& {
        std::println("LogConfig::setMaxSize lambda: 设置日志最大大小 - 待设置值='{}'", size);
        // 非空+纯数字则赋值，否则用默认1024
        if (!size.empty() && std::all_of(size.begin(), size.end(), [this](char c) { return this->isDigit(c); })) {
            max_size = size;
            std::println("LogConfig::setMaxSize lambda: 大小设置完成 - 最终大小='{}'字节", size);
        } else {
            max_size = "1024";
            std::println("LogConfig::setMaxSize lambda: 大小无效，使用默认值 - 1024字节");
        }
        return *this;
    };

    setLogFormat = [this](const std::string& format) -> LogConfig& {
        std::println("LogConfig::setLogFormat lambda: 设置日志格式 - 待设置值='{}'", format);
        // 格式为空则用默认值，否则直接赋值
        log_format = format.empty() ? "[%time%][%level%][%message%][%file%:%line%]" : format;
        std::println("LogConfig::setLogFormat lambda: 格式设置完成 - 最终格式='{}'", log_format);
        return *this;
    };

    // 构造日志
    std::println("=== LogConfig::LogConfig(): 开始初始化默认配置 ===");
    std::println("LogConfig::LogConfig(): 日志级别='{}'", log_level);
    std::println("LogConfig::LogConfig(): 日志文件='{}'", log_file);
    std::println("LogConfig::LogConfig(): 日志类型='{}'", log_type);
    std::println("LogConfig::LogConfig(): 最大大小='{}'字节", max_size);
    std::println("LogConfig::LogConfig(): 日志格式='{}'", log_format);
    std::println("=== LogConfig::LogConfig(): 默认配置+lambda初始化完成 ===");
}

// 单例获取接口（带日志）
LogConfig& LogConfig::GetInstance() {
    std::println("LogConfig::GetInstance(): 接收单例获取请求");
    LogConfig& instance = getInstance();
    std::println("LogConfig::GetInstance(): 单例获取成功");
    return instance;
}

// ------------------------------ Getter 方法（调用 getter lambda，保持原有日志）------------------------------
LogLevel LogConfig::GetLogLevel() {
    std::println("=== LogConfig::GetLogLevel(): 开始获取日志级别 ===");
    LogLevel level = getLogLevel(); // 调用lambda（内部已通过StringToLevel降级）
    std::println("LogConfig::GetLogLevel(): 获取完成 - 日志级别={}", LevelToString(level));
    std::println("=== LogConfig::GetLogLevel(): 流程结束 ===");
    return level;
}

LogType LogConfig::GetLogType() {
    std::println("=== LogConfig::GetLogType(): 开始获取日志类型 ===");
    LogType type = getLogType(); // 调用lambda（内部已通过StringToType降级）
    std::println("LogConfig::GetLogType(): 获取完成 - 日志类型={}", TypeToString(type));
    std::println("=== LogConfig::GetLogType(): 流程结束 ===");
    return type;
}

std::string LogConfig::GetLogFile() {
    std::println("=== LogConfig::GetLogFile(): 开始获取日志文件路径 ===");
    std::string file = getLogFile(); // 调用lambda
    std::println("LogConfig::GetLogFile(): 获取完成 - 路径='{}'", file);
    std::println("=== LogConfig::GetLogFile(): 流程结束 ===");
    return file;
}

std::string LogConfig::GetMaxSize() {
    std::println("=== LogConfig::GetMaxSize(): 开始获取日志最大大小 ===");
    std::string size = getMaxSize(); // 调用lambda
    std::println("LogConfig::GetMaxSize(): 获取完成 - 大小='{}'字节", size);
    std::println("=== LogConfig::GetMaxSize(): 流程结束 ===");
    return size;
}

std::string LogConfig::GetLogFormat() {
    std::println("=== LogConfig::GetLogFormat(): 开始获取日志格式 ===");
    std::string format = getLogFormat(); // 调用lambda
    std::println("LogConfig::GetLogFormat(): 获取完成 - 格式串='{}'", format);
    std::println("=== LogConfig::GetLogFormat(): 流程结束 ===");
    return format;
}

// ------------------------------ Setter 方法（调用 setter lambda，支持链式调用）------------------------------
LogConfig& LogConfig::SetLogLevel(const std::string& level) {
    std::println("=== LogConfig::SetLogLevel(): 触发级别设置 ===");
    return setLogLevel(level); // 调用lambda，返回自身引用实现链式调用
}

LogConfig& LogConfig::SetLogType(const std::string& type) {
    std::println("=== LogConfig::SetLogType(): 触发类型设置 ===");
    return setLogType(type); // 调用lambda，返回自身引用实现链式调用
}

LogConfig& LogConfig::SetLogFile(const std::string& file) {
    std::println("=== LogConfig::SetLogFile(): 触发路径设置 ===");
    return setLogFile(file); // 调用lambda，返回自身引用实现链式调用
}

LogConfig& LogConfig::SetMaxSize(const std::string& size) {
    std::println("=== LogConfig::SetMaxSize(): 触发大小设置 ===");
    return setMaxSize(size); // 调用lambda，返回自身引用实现链式调用
}

LogConfig& LogConfig::SetLogFormat(const std::string& format) {
    std::println("=== LogConfig::SetLogFormat(): 触发格式设置 ===");
    return setLogFormat(format); // 调用lambda，返回自身引用实现链式调用
}

// ------------------------------ 配置持久化：SaveConfig（键值对文件：键:值）------------------------------
LogConfig& LogConfig::SaveConfig(const std::string& configPath) {
    std::println("=== LogConfig::SaveConfig(): 开始保存配置 ===");
    std::println("LogConfig::SaveConfig(): 目标路径='{}'", configPath);

    try {
        // 确保配置文件目录存在
        ensureDirectoryExists(configPath);

        // 打开文件（覆盖写入，带注释便于人工编辑）
        std::ofstream configFile(configPath);
        if (!configFile.is_open()) {
            std::println("LogConfig::SaveConfig(): 错误 - 无法打开配置文件'{}'", configPath);
            return *this; // 失败仍返回自身，不中断链式调用
        }

        // 写入键值对（每行一对，#开头为注释）
        configFile << "# 日志配置文件（键:值格式，修改后重启生效）" << std::endl;
        configFile << "# 支持的日志级别：DEBUG/INFO/WARN/ERROR/FATAL" << std::endl;
        configFile << "# 支持的日志类型：CONSOLE/FILE/BOTH" << std::endl;
        configFile << "log_level:" << log_level << std::endl;
        configFile << "log_file:" << log_file << std::endl;
        configFile << "log_type:" << log_type << std::endl;
        configFile << "max_size:" << max_size << std::endl;
        configFile << "log_format:" << log_format << std::endl;

        configFile.close();
        std::println("LogConfig::SaveConfig(): 配置保存成功（键:值格式）");
    } catch (const std::exception& e) {
        std::println("LogConfig::SaveConfig(): 错误 - 保存失败：{}", e.what());
    }

    std::println("=== LogConfig::SaveConfig(): 流程结束 ===");
    return *this; // 返回自身引用，支持链式调用
}

// ------------------------------ 配置加载：LoadConfig（从键值对文件加载）------------------------------
LogConfig& LogConfig::LoadConfig(const std::string& configPath) {
    std::println("=== LogConfig::LoadConfig(): 开始加载配置 ===");
    std::println("LogConfig::LoadConfig(): 目标路径='{}'", configPath);

    try {
        // 检查文件是否存在，不存在则加载默认配置
        if (!std::filesystem::exists(configPath)) {
            std::println("LogConfig::LoadConfig(): 警告 - 配置文件不存在，保持当前配置");
            std::println("=== LogConfig::LoadConfig(): 流程结束 ===");
            return *this;
        }

        // 打开配置文件
        std::ifstream configFile(configPath);
        if (!configFile.is_open()) {
            std::println("LogConfig::LoadConfig(): 错误 - 无法打开配置文件'{}'", configPath);
            std::println("=== LogConfig::LoadConfig(): 流程结束 ===");
            return *this;
        }

        std::string line;
        int lineNum = 0;
        // 逐行解析键值对
        while (std::getline(configFile, line)) {
            lineNum++;
            std::string trimmedLine = trim(line);

            // 跳过空行和注释行（#开头）
            if (trimmedLine.empty() || trimmedLine.starts_with("#")) {
                continue;
            }

            // 解析分隔符（以第一个':'为界，支持值中包含':'）
            size_t colonPos = trimmedLine.find(':');
            if (colonPos == std::string::npos) {
                std::println("LogConfig::LoadConfig(): 警告 - 第{}行格式错误（无':'分隔符），跳过：{}", lineNum, line);
                continue;
            }

            // 提取键和值（修剪前后空格）
            std::string key = trim(trimmedLine.substr(0, colonPos));
            std::string value = trim(trimmedLine.substr(colonPos + 1));

            // 调用对应setter加载配置（依赖setter lambda和底层降级逻辑）
            if (key == "log_level") SetLogLevel(value);
            else if (key == "log_file") SetLogFile(value);
            else if (key == "log_type") SetLogType(value);
            else if (key == "max_size") SetMaxSize(value);
            else if (key == "log_format") SetLogFormat(value);
            else std::println("LogConfig::LoadConfig(): 警告 - 第{}行未知配置键'{}'，跳过", lineNum, key);
        }

        configFile.close();
        std::println("LogConfig::LoadConfig(): 配置加载成功");
    } catch (const std::exception& e) {
        std::println("LogConfig::LoadConfig(): 错误 - 加载失败：{}", e.what());
    }

    std::println("=== LogConfig::LoadConfig(): 流程结束 ===");
    return *this; // 返回自身引用，支持链式调用
}
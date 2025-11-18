export module Log:Logger;

import :LogConfig;
import :LogUtil;
import :LogCache;
import std; // 确保 std::mutex/std::lock_guard 可用

export class Logger {
    LogConfig* config;          // 日志配置（单例引用）
    std::mutex mutex;          // 线程安全互斥锁

    static std::function<Logger&()> getInstance; // 单例创建函数
    // 核心日志写入逻辑（保留 file_name 参数，供 LogCache 使用）
    std::function<Logger&(std::string_view level,
                          std::string_view message,
                          std::string_view file_name,
                          std::string_view line)> writeLog;

    Logger(); // 私有构造（单例模式）

public:
    static Logger& GetInstance(); // 单例获取接口
    // 日志写入对外接口（声明：返回 Logger&）
    Logger& WriteLog(std::string_view level,
                     std::string_view message,
                     std::string_view file_name,
                     int line);
};

// 单例核心逻辑（纯大括号初始化+日志）
std::function<Logger&()> Logger::getInstance{
    []() -> Logger& {
        std::println("=== Logger::getInstance lambda: 开始创建日志器单例 ===");
        static Logger instance;
        std::println("=== Logger::getInstance lambda: 日志器单例创建完成 ===");
        return instance;
    }
};

// 构造函数（删除 file_num 相关逻辑，保留核心）
Logger::Logger() :
    config(&LogConfig::GetInstance()), // 初始化配置（获取单例）
    writeLog([this](std::string_view level,
                    std::string_view message,
                    std::string_view file_name,
                    std::string_view line) -> Logger& {
        std::println("=== Logger::writeLog lambda: 开始处理日志写入 ===");
        std::println("Logger::writeLog lambda: 原始日志参数 - 级别='{}'，消息='{}'，文件='{}'，行号='{}'",
                    level, message, file_name, line);
        if (StringToLevel(level) < config->GetLogLevel()) {
            return *this;
        }
        // 线程安全锁（带日志）
        std::println("Logger::writeLog lambda: 加锁保护日志格式化流程");
        std::lock_guard<std::mutex> lock(mutex);

        // 1. 获取日志格式（带日志）
        auto fmt = this->config->GetLogFormat();
        std::println("Logger::writeLog lambda: 获取日志格式 - 原始格式='{}'", fmt);

        // 2. 格式化占位符（逐次替换+日志跟踪）
        fmt = Util::Replace(fmt, "%time%", Util::GetCurrentTime());
        std::println("Logger::writeLog lambda: 替换%time%后 - 格式='{}'", fmt);

        fmt = Util::Replace(fmt, "%level%", level);
        std::println("Logger::writeLog lambda: 替换%level%后 - 格式='{}'", fmt);

        fmt = Util::Replace(fmt, "%message%", message);
        std::println("Logger::writeLog lambda: 替换%message%后 - 格式='{}'", fmt);

        fmt = Util::Replace(fmt, "%file%", file_name);
        std::println("Logger::writeLog lambda: 替换%file%后 - 格式='{}'", fmt);

        fmt = Util::Replace(fmt, "%line%", line);
        std::println("Logger::writeLog lambda: 替换%line%后 - 最终日志='{}'", fmt);

        // 3. 加入日志缓存（带日志）
        std::println("Logger::writeLog lambda: 将格式化日志加入缓存");
        LogCache::GetInstance().AddLog(fmt);

        std::println("=== Logger::writeLog lambda: 日志处理完成 ===");
        return *this;
    })
{
    std::println("=== Logger::Logger(): 初始化日志器 ===");
    std::println("Logger::Logger(): 配置初始化完成 - 绑定 LogConfig 单例");
    std::println("Logger::Logger(): 日志写入回调函数初始化完成");
    std::println("Logger::Logger(): 线程安全互斥锁初始化完成");
    std::println("=== Logger::Logger(): 日志器初始化完成，可接收日志 ===");
}

// 日志写入对外接口（修正：添加返回类型 Logger&）
Logger& Logger::WriteLog(std::string_view level,
                         std::string_view message,
                         std::string_view file_name,
                         int line) {
    std::println("=== Logger::WriteLog: 接收日志写入请求 ===");
    std::println("Logger::WriteLog: 请求参数 - 级别='{}'，消息='{}'，文件='{}'，行号={}",
                level, message, file_name, line);

    // 参数合法性校验（带日志）
    if (file_name.empty()) {
        std::println("Logger::WriteLog: 警告 - 文件名为空，使用默认值'unknown_file'");
        file_name = "unknown_file";
    }
    if (line <= 0) {
        std::println("Logger::WriteLog: 警告 - 行号不合法（{}），使用默认值'0'", line);
        line = 0;
    }




    std::println("=== Logger::WriteLog: 日志写入请求转发完成 ===");
    // 转换行号为字符串，调用核心写入逻辑
    return writeLog(level, message, file_name, std::to_string(line));;
}

// 单例获取接口（带日志）
Logger& Logger::GetInstance() {
    std::println("=== Logger::GetInstance: 接收日志器单例获取请求 ===");
    Logger& instance = getInstance();
    std::println("=== Logger::GetInstance: 单例获取成功，返回实例 ===");
    return instance;
}
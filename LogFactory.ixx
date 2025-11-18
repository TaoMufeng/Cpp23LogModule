export module Log:LogFactory;

import :LogWriter;
import :LogConsoleWriter;
import :LogFileWriter;
import :LogEnum;
import std; // 确保 std::unique_ptr/std::make_unique 可用

class LogFactory {
    // 静态成员声明（纯大括号初始化，符合你的编码习惯）
    static std::function<std::unique_ptr<LogWriter>(std::string_view)> create;

public:
    static std::unique_ptr<LogWriter> CreateWriter(std::string_view type);
};

// 核心创建逻辑（纯大括号初始化，加详细日志）
std::function<std::unique_ptr<LogWriter>(std::string_view)> LogFactory::create{
    [](std::string_view type) -> std::unique_ptr<LogWriter> {
        std::println("=== LogFactory::create lambda: 开始创建日志写入器 ===");
        std::println("LogFactory::create lambda: 接收创建请求 - 日志类型字符串='{}'", type);

        // 类型转换（带日志跟踪）
        LogType log_type = StringToType(type);
        std::println("LogFactory::create lambda: 类型转换完成 - 转换后类型={}({})",
                    static_cast<int>(log_type), TypeToString(log_type));

        // 根据类型创建对应写入器
        std::unique_ptr<LogWriter> writer;
        switch (log_type) {
            case LogType::CONSOLE:
                std::println("LogFactory::create lambda: 创建控制台日志写入器");
                writer = std::make_unique<LogConsoleWriter>();
                break;
            case LogType::FILE:
                std::println("LogFactory::create lambda: 创建文件日志写入器");
                writer = std::make_unique<LogFileWriter>();
                break;
            case LogType::BOTH:
                std::println("LogFactory::create lambda: 警告 - 暂不支持BOTH类型，降级创建控制台写入器");
                writer = std::make_unique<LogConsoleWriter>();
                break;
            default:
                std::println("LogFactory::create lambda: 警告 - 未知日志类型，降级创建控制台写入器");
                writer = std::make_unique<LogConsoleWriter>();
                break;
        }

        std::println("LogFactory::create lambda: 日志写入器创建完成 - 实际类型={}",
                    TypeToString(log_type));
        std::println("=== LogFactory::create lambda: 创建流程结束 ===");
        return writer;
    }
};

// 对外接口（带日志转发）
std::unique_ptr<LogWriter> LogFactory::CreateWriter(std::string_view type) {
    std::println("=== LogFactory::CreateWriter: 接收日志写入器创建请求 ===");
    std::println("LogFactory::CreateWriter: 请求参数 - 日志类型='{}'", type);

    auto writer = create(type);

    std::println("LogFactory::CreateWriter: 写入器创建成功，返回实例");
    std::println("=== LogFactory::CreateWriter: 请求处理完成 ===");
    return writer;
}
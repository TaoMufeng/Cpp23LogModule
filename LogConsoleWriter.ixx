export module Log:LogConsoleWriter;

import :LogWriter;
import std;

class LogConsoleWriter : public LogWriter {
    std::function<void(std::string)> write{};

public:
    LogConsoleWriter();
    ~LogConsoleWriter() override {
        std::println("=== LogConsoleWriter::~LogConsoleWriter: 开始析构控制台日志写入器 ===");
        std::println("LogConsoleWriter::~LogConsoleWriter: 析构完成，释放控制台写入资源");
        std::println("=== LogConsoleWriter::~LogConsoleWriter: 析构流程结束 ===");
    }

    void Write(std::string log) override;
    void SetPath(std::string path) override;
};

// 构造函数（带初始化日志）
LogConsoleWriter::LogConsoleWriter() :
    write([this](std::string log) {
        std::println("LogConsoleWriter::write lambda: 执行控制台写入 - 原始日志='{}'", log);
        std::cout << log << std::endl; // 保持原有输出逻辑
        std::println("LogConsoleWriter::write lambda: 控制台写入完成");
    })
{
    std::println("=== LogConsoleWriter::LogConsoleWriter(): 初始化控制台日志写入器 ===");
    std::println("LogConsoleWriter::LogConsoleWriter(): 写入回调函数初始化完成");
    std::println("LogConsoleWriter::LogConsoleWriter(): 控制台写入器就绪，可接收日志");
    std::println("=== LogConsoleWriter::LogConsoleWriter(): 初始化流程结束 ===");
}

// 日志写入接口（带详细日志）
void LogConsoleWriter::Write(std::string log) {
    std::println("=== LogConsoleWriter::Write: 接收日志写入请求 ===");
    std::println("LogConsoleWriter::Write: 待写入日志长度={}字节", log.length());
    std::println("LogConsoleWriter::Write: 待写入日志内容='{}'", log);

    write(std::string(log)); // 调用核心写入逻辑

    std::println("=== LogConsoleWriter::Write: 日志写入请求处理完成 ===");
}

// 路径设置接口（带日志，明确控制台写入器无需路径）
void LogConsoleWriter::SetPath(std::string path) {
    std::println("=== LogConsoleWriter::SetPath: 接收路径设置请求 ===");
    std::println("LogConsoleWriter::SetPath: 传入路径='{}'", path);
    std::println("LogConsoleWriter::SetPath: 提示 - 控制台日志写入器无需文件路径，该设置仅为兼容接口");
    std::println("=== LogConsoleWriter::SetPath: 路径设置请求处理完成 ===");
}
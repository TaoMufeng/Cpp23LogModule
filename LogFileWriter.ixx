export module Log:LogFileWriter;

import :LogWriter;
import std;

class LogFileWriter : public LogWriter {
    std::ofstream logFile{}; // 文件输出流
    std::function<void(std::string)> write{}; // 核心写入逻辑
    std::function<void(std::string)> setPath{}; // 路径设置逻辑

public:
    LogFileWriter();
    ~LogFileWriter() override {
        std::println("=== LogFileWriter::~LogFileWriter: 开始析构文件日志写入器 ===");
        if (logFile.is_open()) {
            std::println("LogFileWriter::~LogFileWriter: 关闭已打开的日志文件");
            logFile.close();
        }
        std::println("LogFileWriter::~LogFileWriter: 析构完成，释放文件资源");
        std::println("=== LogFileWriter::~LogFileWriter: 析构流程结束 ===");
    }

    void Write(std::string log) override;
    void SetPath(std::string path) override;
};

// 构造函数（修正类名错误+增强日志）
LogFileWriter::LogFileWriter() :
    write([this](std::string log) {
        std::println("LogFileWriter::write lambda: 执行文件写入 - 日志内容='{}'", log);

        if (logFile.is_open()) {
            logFile << log << std::endl;
            std::println("LogFileWriter::write lambda: 文件写入成功");
        } else {
            std::println("LogFileWriter::write lambda: 警告 - 日志文件未打开，写入失败");
        }
    }),
    setPath([this](std::string path) {
        std::println("LogFileWriter::setPath lambda: 执行路径设置 - 目标路径='{}'", path);

        // 关闭已打开的文件
        if (logFile.is_open()) {
            std::println("LogFileWriter::setPath lambda: 关闭当前已打开的文件");
            logFile.close();
        }

        // 打开新文件（追加模式）
        logFile.open(path, std::ios::out | std::ios::app);
        if (logFile.is_open()) {
            std::println("LogFileWriter::setPath lambda: 文件打开成功 - 路径='{}'", path);
        } else {
            std::println("LogFileWriter::setPath lambda: 错误 - 无法打开文件，路径='{}'", path);
        }
    })
{
    std::println("=== LogFileWriter::LogFileWriter(): 初始化文件日志写入器 ===");
    std::println("LogFileWriter::LogFileWriter(): 写入/路径回调函数初始化完成");
    std::println("LogFileWriter::LogFileWriter(): 提示 - 需先调用SetPath设置文件路径，否则写入失败");
    std::println("=== LogFileWriter::LogFileWriter(): 初始化流程结束 ===");
}

// 日志写入接口（修正类名错误+增强日志）
void LogFileWriter::Write(std::string log) {
    std::println("=== LogFileWriter::Write: 接收文件日志写入请求 ===");
    std::println("LogFileWriter::Write: 待写入日志长度={}字节", log.length());
    std::println("LogFileWriter::Write: 待写入日志内容='{}'", log);
    std::println("LogFileWriter::Write: 当前文件状态 - {}", logFile.is_open() ? "已打开" : "未打开");

    write(std::string(log)); // 调用核心写入逻辑

    std::println("=== LogFileWriter::Write: 日志写入请求处理完成 ===");
}

// 路径设置接口（修正类名错误+增强日志）
void LogFileWriter::SetPath(std::string path) {
    std::println("=== LogFileWriter::SetPath: 接收文件路径设置请求 ===");
    std::println("LogFileWriter::SetPath: 待设置路径='{}'", path);

    setPath(std::string(path)); // 调用核心路径设置逻辑

    std::println("=== LogFileWriter::SetPath: 路径设置请求处理完成 ===");
}
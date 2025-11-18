export module Log:LogWriter;

import std;

// 日志写入器抽象基类（纯接口设计）
class LogWriter {
public:
    // 虚析构函数（确保子类资源正确释放）
    virtual ~LogWriter() {
        std::println("=== LogWriter::~LogWriter: 析构基类 ===");
        std::println("LogWriter::~LogWriter: 基类析构完成");
        std::println("=== LogWriter::~LogWriter: 析构结束 ===");
    }

    // 纯虚函数：强制子类实现日志写入
    virtual void Write(std::string log) = 0;

    // 纯虚函数：强制子类实现路径设置（统一接口规范）
    virtual void SetPath(std::string path) = 0;
};
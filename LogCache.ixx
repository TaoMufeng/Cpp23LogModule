export module Log:LogCache;

import std;
import :LogConfig;
import :LogUtil;
import :LogFactory;
import :LogEnum;
import <windows.h>;
class LogCache {
    LogConfig& config;
    int file_num{0};
    std::string current_day{Util::GetCurrentDate()};
    std::mutex mutex{};
    std::vector<std::string> logs{};
    std::jthread flush_thread{};
    std::atomic_bool is_running{true};

    std::function<void()> flush{};
    std::function<LogCache&(std::string_view)> addLog{};
    static std::function<LogCache&()> getInstance;

    // 新增：GBK 转 UTF-8（解决中文乱码核心！Windows 默认 GBK 环境）
    std::function<std::string(const std::string& gbk_str)> gbkToUtf8 = [this](const std::string& gbk_str) {
        try {
            // GBK 编码页：936，UTF-8 编码页：65001
            int wide_len = MultiByteToWideChar(936, 0, gbk_str.c_str(), -1, nullptr, 0);
            std::wstring wide_str(wide_len, 0);
            MultiByteToWideChar(936, 0, gbk_str.c_str(), -1, wide_str.data(), wide_len);

            int utf8_len = WideCharToMultiByte(65001, 0, wide_str.c_str(), -1, nullptr, 0, nullptr, nullptr);
            std::string utf8_str(utf8_len, 0);
            WideCharToMultiByte(65001, 0, wide_str.c_str(), -1, utf8_str.data(), utf8_len, nullptr, nullptr);

            return utf8_str;
        } catch (...) {
            std::println("LogCache::gbkToUtf8: 编码转换异常，返回原字符串");
            return gbk_str;
        }
    };

    // 确保两级回退的logs文件夹存在
    std::function<void()> createLogsDir = [this]() {
        const std::string logs_dir = "../../logs";
        try {
            if (!std::filesystem::exists(logs_dir)) {
                std::filesystem::create_directories(logs_dir);
                std::println("LogCache::createLogsDir: 已创建两级回退logs文件夹，绝对路径={}", std::filesystem::absolute(logs_dir).string());
            }
        } catch (...) {
            std::println("LogCache::createLogsDir: 创建logs文件夹异常，日志输出到当前目录");
        }
    };

    // 检查文件是否超限
    std::function<bool(const std::string&)> isFileOverLimit = [this](const std::string& filename) {
        try {
            if (!std::filesystem::exists(filename)) return false;
            int file_size = Util::TestFileSize(filename);
            int max_size = std::stoi(config.GetMaxSize());
            return file_size > max_size;
        } catch (...) {
            return false;
        }
    };

    // 生成有效文件名（两级回退logs文件夹）
    std::function<std::string()> generateValidFilename = [this]() {
        createLogsDir();
        const std::string today = Util::GetCurrentDate();
        if (today != current_day) {
            current_day = today;
            file_num = 0;
        }

        std::string filename = std::format("../../logs/{}_{}_{}", today, file_num, config.GetLogFile());
        while (isFileOverLimit(filename)) {
            file_num++;
            filename = std::format("../../logs/{}_{}_{}", today, file_num, config.GetLogFile());
        }
        return filename;
    };

    // 强制UTF-8编码写入
    std::function<void(const std::string& filename, const std::vector<std::string>& logs)> writeLogsUtf8 = [this](const std::string& filename, const std::vector<std::string>& logs) {
        try {
            std::ofstream out(filename, std::ios::app | std::ios::binary);
            if (!out.is_open()) {
                std::println("LogCache::writeLogsUtf8: 无法打开文件={}", filename);
                return;
            }

            for (const auto& log : logs) {
                // 写入转换后的UTF-8字节流
                out.write(log.data(), log.size());
                out.write("\n", 1);
            }

            out.flush();
            out.close();
            std::println("LogCache::writeLogsUtf8: {}条日志已按UTF-8编码写入", logs.size());
        } catch (...) {
            std::println("LogCache::writeLogsUtf8: 写入异常");
        }
    };

    // 私有构造：初始化lambda+后台线程
    LogCache() : config(LogConfig::GetInstance()) {
        std::println("LogCache::LogCache()");

        // 核心flush逻辑（加GBK→UTF-8转换）
        flush = [this]() {
            if (logs.empty()) return;
            try {
                const std::string log_filename = generateValidFilename();
                std::println("LogCache::flush: 开始写入日志，绝对路径={}", std::filesystem::absolute(log_filename).string());

                // 新文件添加UTF-8 BOM
                if (!std::filesystem::exists(log_filename)) {
                    std::ofstream out(log_filename, std::ios::binary);
                    if (out.is_open()) {
                        out.write("\xEF\xBB\xBF", 3);
                        out.close();
                    }
                }

                // 关键：将所有日志从GBK转为UTF-8后再写入
                std::vector<std::string> utf8_logs;
                for (const auto& log : logs) {
                    utf8_logs.emplace_back(gbkToUtf8(log));
                }

                writeLogsUtf8(log_filename, utf8_logs);
                logs.clear();
            } catch (...) {
                std::println("LogCache::flush: 全局异常，清空缓存");
                logs.clear();
            }
        };

        // addLog逻辑（保留原有逻辑）
        addLog = [this](std::string_view log) -> LogCache& {
            const std::string today = Util::GetCurrentDate();
            if (today != current_day) {
                flush();
            }
            logs.emplace_back(log);
            if (logs.size() >= 10) {
                flush();
            }
            return *this;
        };

        // 后台定时flush线程
        flush_thread = std::jthread([this](std::stop_token st) {
            std::println("LogCache::flush_thread: 后台线程启动，30秒定时flush");
            while (!st.stop_requested() && is_running) {
                try {
                    std::this_thread::sleep_for(std::chrono::seconds(30));
                    std::lock_guard<std::mutex> lock(mutex);
                    flush();
                } catch (...) {
                    std::println("LogCache::flush_thread: 线程异常，继续运行");
                }
            }
            std::println("LogCache::flush_thread: 线程退出");
        });
    }

    // 析构：最终写入（加编码转换）
    ~LogCache() {
        std::println("LogCache::~LogCache(): 开始析构");
        is_running = false;
        flush_thread.request_stop();

        std::lock_guard<std::mutex> lock(mutex);
        if (!logs.empty()) {
            std::println("LogCache::~LogCache(): 最终写入缓存日志");
            try {
                const std::string log_filename = generateValidFilename();
                if (!std::filesystem::exists(log_filename)) {
                    std::ofstream out(log_filename, std::ios::binary);
                    if (out.is_open()) {
                        out.write("\xEF\xBB\xBF", 3);
                        out.close();
                    }
                }

                // 析构时也做编码转换
                std::vector<std::string> utf8_logs;
                for (const auto& log : logs) {
                    utf8_logs.emplace_back(gbkToUtf8(log));
                }
                writeLogsUtf8(log_filename, utf8_logs);

                logs.clear();
            } catch (...) {
                std::println("LogCache::~LogCache(): 最终写入异常");
                logs.clear();
            }
        }
        std::println("LogCache::~LogCache(): 析构完成");
    }

    // 禁止拷贝赋值
    LogCache(const LogCache&) = delete;
    LogCache& operator=(const LogCache&) = delete;

public:
    static LogCache& GetInstance();
    LogCache& AddLog(std::string_view log);
    void Flush();
};

// 静态单例初始化
std::function<LogCache&()> LogCache::getInstance{[]() -> LogCache& {
    static LogCache instance;
    return instance;
}};

LogCache& LogCache::GetInstance() {
    std::println("LogCache::GetInstance()");
    return getInstance();
}

LogCache& LogCache::AddLog(std::string_view log) {
    std::println("LogCache::AddLog({})", log);
    std::lock_guard<std::mutex> lock(mutex);
    return addLog(log);
}

void LogCache::Flush() {
    std::println("LogCache::Flush()");
    std::lock_guard<std::mutex> lock(mutex);
    flush();
}
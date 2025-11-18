export module Log:LogUtil;

import <climits>; // 解决 INT_MAX
import std;

class Util {
    // 类内仅声明静态成员
    static std::function<std::string(std::string_view, std::string_view, std::string_view)> replace;
    static std::function<std::string()> getCurrentDay;
    static std::function<std::string()> getCurrentTime;
    static std::function<int(std::string_view)> testFileSize;

public:
    static int TestFileSize(std::string_view file_path);
    template <class T>
    static void SilenceWarning(T) {}
    static std::string Replace(std::string_view str, std::string_view old_str, std::string_view new_str);
    static std::string GetCurrentDate();
    static std::string GetCurrentTime();
};

// 静态成员纯大括号初始化（无重复定义）
std::function<std::string(std::string_view, std::string_view, std::string_view)> Util::replace{
    [](std::string_view str, std::string_view old_str, std::string_view new_str) -> std::string {
        std::println("=== Util::replace: 开始执行替换 ===");
        std::println("Util::replace: 输入参数 - 原字符串='{}'，待替换子串='{}'，替换为='{}'", str, old_str, new_str);

        if (str.empty()) {
            std::println("Util::replace: 警告 - 原字符串为空，直接返回空串");
            return "";
        }
        if (old_str.empty()) {
            std::println("Util::replace: 警告 - 待替换子串为空，无法替换，返回原串");
            return std::string(str);
        }
        if (old_str.length() > str.length()) {
            std::println("Util::replace: 待替换子串长度({})大于原字符串长度({})，无匹配项", old_str.length(), str.length());
            return std::string(str);
        }

        std::string re(str);
        size_t pos = 0;
        int replace_count = 0;
        const int max_replace = 100;
        const size_t max_size = 1024 * 1024;
        std::println("Util::replace: 初始化完成 - 目标字符串='{}'，起始查找位置=0，最大替换次数={}", re, max_replace);

        while (true) {
            pos = re.find(old_str, pos);
            if (pos == std::string::npos) {
                std::println("Util::replace: 查找结束 - 未找到更多'{}'子串", old_str);
                break;
            }
            if (replace_count >= max_replace) {
                std::println("Util::replace: 替换终止 - 已达到最大替换次数({})", max_replace);
                break;
            }
            if (re.size() >= max_size) {
                std::println("Util::replace: 替换终止 - 字符串长度已达上限({}MB)", max_size / 1024 / 1024);
                break;
            }

            std::println("Util::replace: 找到匹配项 - 位置={}，替换前字符串='{}'", pos, re);
            re.replace(pos, old_str.length(), new_str);
            replace_count++;
            pos += new_str.length();
            std::println("Util::replace: 替换成功 - 第{}次替换，替换后字符串='{}'，下一轮查找位置={}", replace_count, re, pos);
        }

        std::println("=== Util::replace: 替换执行完成 ===");
        std::println("Util::replace: 汇总 - 原串='{}'，最终结果='{}'，总替换次数={}", str, re, replace_count);
        return re;
    }
};

// 改用 C++20 跨平台日期获取（无 localtime_s 依赖）
std::function<std::string()> Util::getCurrentDay{
    []() -> std::string {
        std::println("Util::getCurrentDay: 执行日期获取逻辑");
        try {
            auto now = std::chrono::system_clock::now();
            auto local_time = std::chrono::current_zone()->to_local(now);
            std::stringstream ss;
            ss << std::format("{:%Y-%m-%d}", local_time); // C++20 format 安全跨平台
            std::string result = ss.str();
            std::println("Util::getCurrentDay: 日期获取完成，结果={}", result);
            return result;
        } catch (...) {
            std::println("Util::getCurrentDay: 日期获取失败，返回默认日期");
            return "2024-01-01";
        }
    }
};

// 改用 C++20 跨平台时间获取（无 localtime_s 依赖）
std::function<std::string()> Util::getCurrentTime{
    []() -> std::string {
        std::println("Util::getCurrentTime: 执行时间获取逻辑");
        try {
            auto now = std::chrono::system_clock::now();
            auto local_time = std::chrono::current_zone()->to_local(now);
            std::stringstream ss;
            ss << std::format("{:%H:%M:%S}", local_time); // C++20 format 安全跨平台
            std::string result = ss.str();
            std::println("Util::getCurrentTime: 时间获取完成，结果={}", result);
            return result;
        } catch (...) {
            std::println("Util::getCurrentTime: 时间获取失败，返回默认时间");
            return "00:00:00";
        }
    }
};

std::function<int(std::string_view)> Util::testFileSize{
    [](std::string_view file_path) {
        std::println("Util::testFileSize: 执行文件大小获取逻辑");
        try {
            std::filesystem::path path(file_path);
            std::println("Util::testFileSize: 路径转换完成 - 原始路径='{}'，filesystem路径='{}'", file_path, path.string());

            if (!std::filesystem::exists(path)) {
                std::println("Util::testFileSize: 检查结果 - 文件不存在");
                return 0;
            }
            std::println("Util::testFileSize: 检查结果 - 文件存在");

            if (!std::filesystem::is_regular_file(path)) {
                std::println("Util::testFileSize: 检查结果 - 不是普通文件（可能是目录）");
                return 0;
            }
            std::println("Util::testFileSize: 检查结果 - 是普通文件，开始获取大小");

            auto size = std::filesystem::file_size(path);
            std::println("Util::testFileSize: 大小获取成功 - 原始大小={}字节", size);

            if (size > INT_MAX) {
                std::println("Util::testFileSize: 警告 - 文件大小超过INT_MAX，返回INT_MAX({})", INT_MAX);
                return INT_MAX;
            }
            int result = static_cast<int>(size);
            std::println("Util::testFileSize: 转换完成 - 最终返回大小={}字节", result);
            return result;

        } catch (const std::filesystem::filesystem_error& e) {
            std::println("Util::testFileSize: filesystem异常 - 错误码描述='{}'，异常信息='{}'，涉及路径='{}'", e.code().message(), e.what(), e.path1().string());
        } catch (const std::exception& e) {
            std::println("Util::testFileSize: 通用异常 - 异常信息='{}'", e.what());
        } catch (...) {
            std::println("Util::testFileSize: 未知异常 - 无法获取文件大小");
        }
        return 0;
    }
};

// 成员函数实现
std::string Util::GetCurrentDate() {
    std::println("Util::GetCurrentDate: 开始获取当前日期");
    std::string date = Util::getCurrentDay();
    std::println("Util::GetCurrentDate: 获取成功，日期={}", date);
    return date;
}

std::string Util::GetCurrentTime() {
    std::println("Util::GetCurrentTime: 开始获取当前时间");
    std::string time = Util::getCurrentTime();
    std::println("Util::GetCurrentTime: 获取成功，时间={}", time);
    return time;
}

std::string Util::Replace(std::string_view str, std::string_view old_str, std::string_view new_str) {
    std::println("Util::Replace: 接收替换请求，转发到核心replace逻辑");
    std::string result = Util::replace(str, old_str, new_str);
    std::println("Util::Replace: 替换请求处理完成，返回结果");
    return result;
}

int Util::TestFileSize(std::string_view file_path) {
    std::println("=== Util::TestFileSize: 开始获取文件大小 ===");
    std::println("Util::TestFileSize: 文件路径='{}'", file_path);
    int result = Util::testFileSize(file_path);
    std::println("=== Util::TestFileSize: 获取完成，返回大小={}字节 ===", result);
    return result;
}
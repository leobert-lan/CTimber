#pragma once
#include <iostream>
#include <fstream>
#include <memory>
#include <mutex>
#include <vector>
#include <sstream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>

namespace timber {

enum class LogLevel {
    Debug,
    Info,
    Warn,
    Error
};

// 抽象Tree
class Tree {
public:
    virtual ~Tree() = default;
    virtual void log(LogLevel level, const std::string &tag, const std::string &message) = 0;
};

// ConsoleTree: 输出到 stdout
class ConsoleTree : public Tree {
public:
    void log(LogLevel level, const std::string &tag, const std::string &message) override {
        std::cout << formatLog(level, tag, message) << std::endl;
    }

private:
    static std::string formatLog(LogLevel level, const std::string &tag, const std::string &message) {
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &now);
#else
        localtime_r(&now, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%F %T");

        std::string lvl;
        switch (level) {
            case LogLevel::Debug: lvl = "D"; break;
            case LogLevel::Info:  lvl = "I"; break;
            case LogLevel::Warn:  lvl = "W"; break;
            case LogLevel::Error: lvl = "E"; break;
        }

        oss << " [" << lvl << "] " << tag << ": " << message;
        return oss.str();
    }
};

// FileTree: 写入日志文件
class FileTree : public Tree {
public:
    explicit FileTree(const std::string &filePath) : file_(filePath, std::ios::app) {}

    void log(LogLevel level, const std::string &tag, const std::string &message) override {
        if (file_.is_open()) {
            file_ << formatLog(level, tag, message) << std::endl;
        }
    }

private:
    std::ofstream file_;

    static std::string formatLog(LogLevel level, const std::string &tag, const std::string &message) {
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &now);
#else
        localtime_r(&now, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%F %T");

        std::string lvl;
        switch (level) {
            case LogLevel::Debug: lvl = "D"; break;
            case LogLevel::Info:  lvl = "I"; break;
            case LogLevel::Warn:  lvl = "W"; break;
            case LogLevel::Error: lvl = "E"; break;
        }

        oss << " [" << lvl << "] " << tag << ": " << message;
        return oss.str();
    }
};

// Timber 管理器
class Timber {
public:
    static Timber &instance() {
        static Timber inst;
        return inst;
    }

    void plant(std::shared_ptr<Tree> tree) {
        std::lock_guard<std::mutex> lock(mutex_);
        trees_.push_back(tree);
    }

    template<typename... Args>
    void log(LogLevel level, const std::string &tag, const std::string &fmt, Args... args) {
        std::ostringstream oss;
        format(oss, fmt, args...);
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto &t : trees_) {
            t->log(level, tag, oss.str());
        }
    }

    template<typename... Args>
    static void d(const std::string& tag, const std::string& fmt, Args... args) {
        instance().ld(tag, fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void i(const std::string& tag, const std::string& fmt, Args... args) {
        instance().li(tag, fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void w(const std::string& tag, const std::string& fmt, Args... args) {
        instance().lw(tag, fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void e(const std::string& tag, const std::string& fmt, Args... args) {
        instance().le(tag, fmt, std::forward<Args>(args)...);
    }

    // 自动推断 tag
#define TIMBER_TAG (std::string(__FILE__) + ":" + std::to_string(__LINE__))

    template<typename... Args>
    void ld(const std::string &tag, const std::string &fmt, Args... args) { log(LogLevel::Debug, tag, fmt, args...); }
    template<typename... Args>
    void li(const std::string &tag, const std::string &fmt, Args... args) { log(LogLevel::Info, tag, fmt, args...); }
    template<typename... Args>
    void lw(const std::string &tag, const std::string &fmt, Args... args) { log(LogLevel::Warn, tag, fmt, args...); }
    template<typename... Args>
    void le(const std::string &tag, const std::string &fmt, Args... args) { log(LogLevel::Error, tag, fmt, args...); }

private:
    std::vector<std::shared_ptr<Tree>> trees_;
    std::mutex mutex_;

    Timber() = default;
    Timber(const Timber &) = delete;
    Timber &operator=(const Timber &) = delete;

    void format(std::ostringstream &oss, const std::string &fmt) {
        oss << fmt;
    }

    template<typename T, typename... Args>
    void format(std::ostringstream &oss, const std::string &fmt, T value, Args... args) {
        size_t pos = fmt.find("%s");
        if (pos != std::string::npos) {
            oss << fmt.substr(0, pos);
            oss << value;
            format(oss, fmt.substr(pos + 2), args...);
        } else {
            oss << fmt;
        }
    }
};

} // namespace timber

#pragma once
#include <iostream>
#include <fstream>
#include <string>

namespace rasterizer {

class Logger {
public:
    static Logger& instance() {
        static Logger log("rasterizer.log");
        return log;
    }

    void info(const std::string& msg) {
        log("INFO", msg);
    }

    void error(const std::string& msg) {
        log("ERROR", msg);
    }

    void debug(const std::string& msg) {
#ifdef DEBUG
        log("DEBUG", msg);
#endif
    }

private:
    std::ofstream file_;

    Logger(const std::string& filename) : file_(filename) {
        if (!file_.is_open()) {
            std::cerr << "Failed to open log file: " << filename << std::endl;
        }
    }

    ~Logger() {
        if (file_.is_open()) {
            file_.close();
        }
    }

    void log(const std::string& level, const std::string& msg) {
        if (file_.is_open()) {
            file_ << "[" << level << "] " << msg << std::endl;
            file_.flush();
        }
        std::cout << "[" << level << "] " << msg << std::endl;
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};

}  // namespace rasterizer

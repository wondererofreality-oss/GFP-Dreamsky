#pragma once

#include <sstream>
#include <string>
#include <utility>

namespace dreamsky {

enum class LogLevel : int {
    Trace = 0,
    Info = 1,
    Warn = 2,
    Error = 3,
};

void log_message(LogLevel level, const std::string& text);

namespace detail {

void write_log_prefix(std::ostringstream& out, LogLevel level);

template <typename T>
void stream_join(std::ostringstream& out, T&& value) {
    out << std::forward<T>(value);
}

template <typename T, typename... Rest>
void stream_join(std::ostringstream& out, T&& value, Rest&&... rest) {
    out << std::forward<T>(value);
    stream_join(out, std::forward<Rest>(rest)...);
}

}  // namespace detail

template <typename... Args>
void log_trace(Args&&... args) {
    std::ostringstream out;
    detail::write_log_prefix(out, LogLevel::Trace);
    detail::stream_join(out, std::forward<Args>(args)...);
    log_message(LogLevel::Trace, out.str());
}

template <typename... Args>
void log_info(Args&&... args) {
    std::ostringstream out;
    detail::write_log_prefix(out, LogLevel::Info);
    detail::stream_join(out, std::forward<Args>(args)...);
    log_message(LogLevel::Info, out.str());
}

template <typename... Args>
void log_warn(Args&&... args) {
    std::ostringstream out;
    detail::write_log_prefix(out, LogLevel::Warn);
    detail::stream_join(out, std::forward<Args>(args)...);
    log_message(LogLevel::Warn, out.str());
}

template <typename... Args>
void log_error(Args&&... args) {
    std::ostringstream out;
    detail::write_log_prefix(out, LogLevel::Error);
    detail::stream_join(out, std::forward<Args>(args)...);
    log_message(LogLevel::Error, out.str());
}

}  // namespace dreamsky

#include "dreamsky/core/Log.hpp"

#include <cstdio>
#include <ctime>

namespace dreamsky {

namespace {

const char* level_tag(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Info: return "INFO";
        case LogLevel::Warn: return "WARN";
        case LogLevel::Error: return "ERROR";
    }
    return "?????";
}

}  // namespace

void detail::write_log_prefix(std::ostringstream& out, LogLevel level) {
    out << "[" << level_tag(level) << "] ";
}

void log_message(LogLevel level, const std::string& text) {
    std::FILE* stream = (level >= LogLevel::Warn) ? stderr : stdout;
    std::fprintf(stream, "%s\n", text.c_str());
}

}  // namespace dreamsky

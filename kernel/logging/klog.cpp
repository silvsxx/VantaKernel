#include "kernel/logging/klog.h"
#include "kt/kt.h"

static LogLevel current_min_level = KLOG_INFO;

static const char* level_str(LogLevel l) {
    switch (l) {
        case KLOG_DEBUG: return "DEBUG";
        case KLOG_INFO:  return "INFO";
        case KLOG_WARN:  return "WARN";
        case KLOG_ERROR: return "ERROR";
        case KLOG_PANIC: return "PANIC";
    }
    return "?";
}

void klog_init(void) { current_min_level = KLOG_INFO; }

void klog_set_level(LogLevel l) { current_min_level = l; }

void klog(LogLevel level, const char* message) {
    if (level < current_min_level) return;
    serial_write("[");
    serial_write(level_str(level));
    serial_write("] ");
    serial_write(message ? message : "(null)");
    serial_write("\r\n");
}

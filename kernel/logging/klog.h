#pragma once
#include "kt/kt.h"

typedef enum { KLOG_DEBUG, KLOG_INFO, KLOG_WARN, KLOG_ERROR, KLOG_PANIC } LogLevel;

void klog_init(void);
void klog(LogLevel level, const char* message);
void klog_set_level(LogLevel current_min_level);

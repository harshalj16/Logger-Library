#ifndef DEBUG_LOG_H
#define DEBUG_LOG_H

#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <time.h>
#include <string.h>

typedef enum{
    LOG_LEVEL_NONE = 0,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_WARN,
    LOG_LEVEL_INFO,
    LOG_LEVEL_DEBUG
} loglevel_t;

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_DEBUG
#endif

static FILE *log_stream = NULL;

static const char *level_colours[] = {
    "\033[0m",   // No Colour
    "\033[31m",  // ERROR - Read
    "\033[33m",  // WARN - Yellow
    "\033[032m",  // INFO - Green
    "\033[36m"   // DEBUG - Cyan
};

static inline void set_logstream(FILE *stream)
{
    log_stream = stream;
}

void log_output(const char *level, const char *file, int line, const char *fmt, ...)
{
    if(!log_stream) log_stream = stdout;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    va_list args;
    va_start(args, fmt);

    const char *colour = NULL;
    if(strcmp(level, "ERROR") == 0) colour = level_colours[LOG_LEVEL_ERROR];
    else if(strcmp(level, "WARN") == 0) colour = level_colours[LOG_LEVEL_WARN];
    else if(strcmp(level, "INFO") == 0) colour = level_colours[LOG_LEVEL_INFO];
    else if(strcmp(level, "DEBUG") == 0) colour = level_colours[LOG_LEVEL_DEBUG];

    fprintf(log_stream, "%s[%02d:%02d:%02d] [%s] %s:%d ", colour,
            t->tm_hour, t->tm_min, t->tm_sec, level, file, line);
    vfprintf(log_stream, fmt, args);
    fprintf(log_stream, "\n");

    va_end(args);
}


#define LOG_ERROR(fmt, ...) \
do { if (LOG_LEVEL >= LOG_LEVEL_ERROR) log_output("ERROR", __FILE__, __LINE__, fmt, ##__VA_ARGS__); } while(0)

#define LOG_WARN(fmt, ...) \
do { if (LOG_LEVEL >= LOG_LEVEL_WARN) log_output("WARN", __FILE__, __LINE__, fmt, ##__VA_ARGS__); } while(0)

#define LOG_INFO(fmt, ...) \
do { if (LOG_LEVEL >= LOG_LEVEL_INFO) log_output("INFO", __FILE__, __LINE__, fmt, ##__VA_ARGS__); } while(0)

#define LOG_DEBUG(fmt, ...) \
do { if (LOG_LEVEL >= LOG_LEVEL_DEBUG) log_output("DEBUG", __FILE__, __LINE__, fmt, ##__VA_ARGS__); } while(0)

#endif
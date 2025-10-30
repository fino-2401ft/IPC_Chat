#include "logger.h"
#include <stdarg.h>
#include <stdio.h>
#include <time.h>


static FILE *logFile = NULL;

void logger_init(const char *filename) {
  logFile = fopen(filename, "a");
  if (logFile)
    fprintf(logFile, "=== Log started ===\n");
}

void logger_log(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);

  // In ra console
  vprintf(fmt, args);
  printf("\n");

  // Ghi ra file (nếu có)
  if (logFile) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(logFile, "[%02d:%02d:%02d] ", t->tm_hour, t->tm_min, t->tm_sec);
    vfprintf(logFile, fmt, args);
    fprintf(logFile, "\n");
    fflush(logFile);
  }

  va_end(args);
}

void logger_close(void) {
  if (logFile) {
    fprintf(logFile, "=== Log closed ===\n");
    fclose(logFile);
    logFile = NULL;
  }
}

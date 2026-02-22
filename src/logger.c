#include "logger.h"
#include <stdarg.h>
#include <stdio.h>

void log_debug(const char *fmt, ...) {
  FILE *f = fopen("app.log", "a");
  if (!f)
    return;

  va_list args;
  va_start(args, fmt);
  vfprintf(f, fmt, args);
  fprintf(f, "\n");
  va_end(args);

  fclose(f);
}

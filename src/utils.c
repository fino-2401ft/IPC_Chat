#include "utils.h"
#include <direct.h>
#include <string.h>
#include <sys/stat.h>


void trim_newline(char *str) {
  size_t len = strlen(str);
  if (len > 0 && str[len - 1] == '\n')
    str[len - 1] = '\0';
}

void ensure_dir(const char *path) { _mkdir(path); }

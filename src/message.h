#ifndef MESSAGE_H
#define MESSAGE_H

#include <stdbool.h>

#define MAX_TEXT 256
#define MAX_NAME 64

typedef struct {
  char sender[MAX_NAME];
  char receiver[MAX_NAME];
  char text[MAX_TEXT];
  bool isGroup;
} ChatMessage;

#endif

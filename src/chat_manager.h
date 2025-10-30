#ifndef CHAT_MANAGER_H
#define CHAT_MANAGER_H

#include "message.h"
#include <stdbool.h>

typedef struct {
  char users[32][64];
  int userCount;
  char groups[32][64];
  int groupCount;
} ChatData;

void chat_manager_init(ChatData *data);
bool chat_manager_user_exists(const char *username);
bool chat_manager_group_exists(const char *groupId);
void chat_manager_show_users();
void chat_manager_show_groups(const char *username);
void chat_manager_append_message(const ChatMessage *msg);
void chat_manager_show_history(const char *username, const char *target, bool isGroup);
void chat_manager_load_users(ChatData *data, const char *path);
void chat_manager_load_groups(ChatData *data, const char *path);

#endif

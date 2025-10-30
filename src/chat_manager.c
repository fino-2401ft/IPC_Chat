#include "chat_manager.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h> // _mkdir
#else
#include <sys/stat.h> // mkdir
#include <sys/types.h>
#endif

static ChatData g_data;

static void trim_newline(char *str) {
  int len = strlen(str);
  while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
    str[len - 1] = '\0';
    len--;
  }
}

void chat_manager_load_users(ChatData *data, const char *path) {
  FILE *f = fopen(path, "r");
  if (!f) {
    logger_log("Cannot open users file: %s", path);
    return;
  }

  data->userCount = 0;
  char line[128];
  while (fgets(line, sizeof(line), f)) {
    trim_newline(line);
    if (strlen(line) == 0 || line[0] == '/')
      continue;

    char *username = strtok(line, ":");
    char *password = strtok(NULL, ":");
    if (username && password) {
      strncpy(data->users[data->userCount], username, 63);
      data->users[data->userCount][63] = '\0';
      data->userCount++;
    }
  }
  fclose(f);

  logger_log("Loaded %d users from %s", data->userCount, path);
}

void chat_manager_load_groups(ChatData *data, const char *path) {
  FILE *f = fopen(path, "r");
  if (!f) {
    logger_log("Cannot open groups file: %s", path);
    return;
  }

  data->groupCount = 0;
  char line[256];
  while (fgets(line, sizeof(line), f)) {
    trim_newline(line);
    if (strlen(line) == 0 || line[0] == '/')
      continue;

    char *groupId = strtok(line, ":");
    char *groupName = strtok(NULL, ":");
    char *members = strtok(NULL, ":");

    if (groupId && groupName && members) {
      snprintf(data->groups[data->groupCount], sizeof(data->groups[0]),
               "%s (%s): %s", groupId, groupName, members);
      data->groupCount++;
    }
  }

  fclose(f);
  logger_log("Loaded %d groups from %s", data->groupCount, path);
}

void chat_manager_init(ChatData *data) {
  chat_manager_load_users(data, "../data/users.txt");
  chat_manager_load_groups(data, "../data/groups.txt");
  g_data = *data;
}

void chat_manager_show_users() {
  printf("Users:\n");
  for (int i = 0; i < g_data.userCount; i++) {
    printf(" - %s\n", g_data.users[i]);
  }
}

void chat_manager_show_groups(const char *username) {
  printf("Groups for %s:\n", username);
  for (int i = 0; i < g_data.groupCount; i++) {
    if (strstr(g_data.groups[i], username))
      printf(" - %s\n", g_data.groups[i]);
  }
}

/**
 * 🟢 Lưu tin nhắn vào file hội thoại.
 * Với hội thoại cá nhân: conversation_<user1>_<user2>.txt
 * Với nhóm: conversation_<groupname>.txt
 */
void chat_manager_append_message(const ChatMessage *msg) {
#ifdef _WIN32
  _mkdir("conversations");
#else
  mkdir("conversations", 0755);
#endif

  char path[256];

  if (msg->isGroup) {
    snprintf(path, sizeof(path), "conversations/conversation_%s.txt",
             msg->receiver);
  } else {
    // Đảm bảo tên file hội thoại giữa 2 người luôn giống nhau
    char user1[MAX_NAME], user2[MAX_NAME];
    if (strcmp(msg->sender, msg->receiver) < 0) {
      snprintf(user1, sizeof(user1), "%s", msg->sender);
      snprintf(user2, sizeof(user2), "%s", msg->receiver);
    } else {
      snprintf(user1, sizeof(user1), "%s", msg->receiver);
      snprintf(user2, sizeof(user2), "%s", msg->sender);
    }
    snprintf(path, sizeof(path), "conversations/conversation_%s_%s.txt", user1,
             user2);
  }

  FILE *f = fopen(path, "a");
  if (!f) {
    logger_log("Cannot open conversation file: %s", path);
    return;
  }

  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  fprintf(f, "[%02d:%02d] %s: %s\n", t->tm_hour, t->tm_min, msg->sender,
          msg->text);

  fclose(f);
  //   logger_log("Appended message to %s", path);
}

/**
 * 🟢 Hiển thị lịch sử hội thoại
 */
void chat_manager_show_history(const char *username, const char *target,
                               bool isGroup) {
  char path[256];

  if (isGroup) {
    snprintf(path, sizeof(path), "conversations/conversation_%s.txt", target);
  } else {
    // Cùng quy tắc đặt tên: người có tên nhỏ hơn đứng trước
    char user1[MAX_NAME], user2[MAX_NAME];
    if (strcmp(username, target) < 0) {
      snprintf(user1, sizeof(user1), "%s", username);
      snprintf(user2, sizeof(user2), "%s", target);
    } else {
      snprintf(user1, sizeof(user1), "%s", target);
      snprintf(user2, sizeof(user2), "%s", username);
    }
    snprintf(path, sizeof(path), "conversations/conversation_%s_%s.txt", user1,
             user2);
  }

  FILE *f = fopen(path, "r");
  if (!f) {
    printf("No conversation history found with %s.\n", target);
    return;
  }

  printf("===== Conversation with %s =====\n", target);
  char line[512];
  while (fgets(line, sizeof(line), f)) {
    printf("%s", line);
  }
  printf("=================================\n");

  fclose(f);
}

/**
 * 🟢 Kiểm tra sự tồn tại người dùng & nhóm
 */
bool chat_manager_user_exists(const char *username) {
  for (int i = 0; i < g_data.userCount; i++) {
    if (strcmp(g_data.users[i], username) == 0)
      return true;
  }
  return false;
}

bool chat_manager_group_exists(const char *groupId) {
  for (int i = 0; i < g_data.groupCount; i++) {
    if (strstr(g_data.groups[i], groupId))
      return true;
  }
  return false;
}

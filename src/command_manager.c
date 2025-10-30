#include "command_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void show_menu() {
  printf("\nAvailable commands:\n");
  printf("/users     - List online users\n");
  printf("/groups    - List your groups\n");
  printf("/<username> - Start chat with a user\n");
  printf("/esc       - Exit current chat\n\n");
}

void show_users() {
  FILE *f = fopen("data/users.txt", "r");
  if (!f) {
    perror("Cannot open users file");
    return;
  }

  char line[256];
  printf("\n=== Online Users ===\n");
  while (fgets(line, sizeof(line), f)) {
    printf("%s", line);
  }
  printf("====================\n");
  fclose(f);
}

void show_groups(const char *current_user) {
  FILE *f = fopen("data/groups.txt", "r");
  if (!f) {
    perror("Cannot open groups file");
    return;
  }

  char line[512];
  printf("\n=== Your Groups ===\n");
  while (fgets(line, sizeof(line), f)) {
    if (strstr(line, current_user)) {
      printf("%s", line);
    }
  }
  printf("===================\n");
  fclose(f);
}

void leave_chat() {
  printf("\n[System] You have left the current chat.\n");
  printf("Type /menu to see commands again.\n");
}

// ---- PRIVATE CHAT ----
void open_private_chat(const char *current_user, const char *target_user) {
  char filename[256];
  snprintf(filename, sizeof(filename), "data/chats/%s_%s.txt", current_user,
           target_user);

  // Nếu chưa có file thì thử đảo ngược (phòng trường hợp user kia tạo trước)
  FILE *f = fopen(filename, "r");
  if (!f) {
    snprintf(filename, sizeof(filename), "data/chats/%s_%s.txt", target_user,
             current_user);
    f = fopen(filename, "r");
  }

  printf("\n=== Chat with %s ===\n", target_user);

  if (f) {
    char line[512];
    while (fgets(line, sizeof(line), f)) {
      printf("%s", line);
    }
    fclose(f);
  } else {
    printf("[No previous chat history.]\n");
  }

  printf("====================\n");
  printf("Type your message (or /esc to quit):\n");

  // --- Vòng chat ---
  char message[512];
  while (1) {
    printf("> ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';

    if (strcmp(message, "/esc") == 0) {
      leave_chat();
      break;
    }

    // Ghi tin nhắn vào file
    FILE *fw = fopen(filename, "a");
    if (fw) {
      fprintf(fw, "%s: %s\n", current_user, message);
      fclose(fw);
    }

    // Hiện ra luôn trên màn hình (chat cục bộ)
    printf("%s: %s\n", current_user, message);

    // TODO: Gửi qua IPC/socket cho người kia
  }
}

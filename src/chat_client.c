#include "chat_manager.h"
#include "ipc_shm.h"
#include "ipc_socket.h"
#include "logger.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Nếu chưa có trim_newline trong utils.h thì thêm tạm tại đây
void trim_newline(char *str) {
  int len = strlen(str);
  while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
    str[len - 1] = '\0';
    len--;
  }
}

int main() {
  ChatData data;

  logger_init("client.log");
  printf("=== CHAT CLIENT STARTED ===\n");

  chat_manager_init(&data);

  printf("Select mode:\n");
  printf("1) Socket\n");
  printf("2) Shared Memory\n");
  printf("Choice: ");

  int mode;
  if (scanf("%d", &mode) != 1) {
    printf("❌ Invalid input.\n");
    return 0;
  }
  getchar(); // clear newline

  char username[64], password[64];
  printf("Username: ");
  fgets(username, sizeof(username), stdin);
  trim_newline(username);
  printf("Password: ");
  fgets(password, sizeof(password), stdin);
  trim_newline(password);

  if (!chat_manager_user_exists(username)) {
    printf("❌ User not found.\n");
    logger_log("Login failed for unknown user: %s", username);
    logger_close();
    return 0;
  }

  printf("✅ Authenticated successfully as '%s'\n", username);
  logger_log("User '%s' logged in", username);

  printf("\n=== Available Users ===\n");
  chat_manager_show_users();
  printf("\n=== Your Groups ===\n");
  chat_manager_show_groups(username);

  // --- chọn mode ---
  if (mode == 1) {
    printf("\n[CLIENT] Connecting via socket...\n");
    socket_client_run("127.0.0.1", 8888, username);
  } else if (mode == 2) {
    printf("\n[CLIENT] Using shared memory...\n");
    shm_client_run(username);
  } else {
    printf("❌ Invalid mode selected.\n");
  }

  logger_close();
  printf("=== CLIENT EXITED ===\n");
  return 0;
}

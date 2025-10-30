#include "ipc_shm.h"
#include "ipc_socket.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  logger_init("server.log");
  printf("=========================================\n");
  printf("        CHAT SERVER - IPC PROJECT\n");
  printf("=========================================\n");
  printf("Select mode:\n1) Socket (TCP/IP)\n2) Shared Memory (SHM)\nChoice: ");
  int mode;
  scanf("%d", &mode);
  getchar();

  logger_log("[INFO] Starting server...");
  if (mode == 1) {
    printf("[SERVER] Started in SOCKET mode on port 8888.\n");
    socket_server_run(8888);
  } else {
    printf("[SERVER] Started in SHM mode.\n");
    shm_server_run();
  }

  logger_close();
  return 0;
}

#include "ipc_socket.h"
#include "chat_manager.h"
#include "logger.h"
#include "utils.h"
#include <process.h>
#include <stdio.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define MAX_CLIENTS 20

typedef struct {
  SOCKET sock;
  char username[64];
} ClientInfo;

ClientInfo clients[MAX_CLIENTS];
int client_count = 0;
CRITICAL_SECTION clients_lock;

void broadcast_message(ChatMessage *msg) {
  EnterCriticalSection(&clients_lock);
  for (int i = 0; i < client_count; i++) {
    if (strcmp(clients[i].username, msg->sender) != 0) {
      send(clients[i].sock, (char *)msg, sizeof(ChatMessage), 0);
    }
  }
  LeaveCriticalSection(&clients_lock);
}

void client_handler(void *arg) { // ✅ không trả về void*
  SOCKET client = (SOCKET)arg;
  ChatMessage msg;

  int bytes_read = recv(client, (char *)&msg, sizeof(msg), 0);
  if (bytes_read <= 0) {
    closesocket(client);
    _endthread();
  }

  strcpy(clients[client_count].username, msg.sender);
  clients[client_count].sock = client;
  client_count++;

  logger_log("[SERVER] %s connected.", msg.sender);
  printf("[SERVER] %s connected.\n", msg.sender);

  while (1) {
    int r = recv(client, (char *)&msg, sizeof(msg), 0);
    if (r <= 0)
      break;

    logger_log("[SOCKET] %s -> %s : %s", msg.sender, msg.receiver, msg.text);
    chat_manager_append_message(&msg);
    broadcast_message(&msg);
  }

  closesocket(client);
  logger_log("[SERVER] Client disconnected.");
  _endthread();
}

void socket_server_run(int port) {
  WSADATA wsa;
  WSAStartup(MAKEWORD(2, 2), &wsa);
  InitializeCriticalSection(&clients_lock);

  SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server, client;
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(port);

  (void)bind(s, (struct sockaddr *)&server, sizeof(server));
  listen(s, 5);

  logger_log("[SOCKET] Server listening on port %d", port);
  printf("⚡ Socket server running on port %d...\n", port);

  int c = sizeof(struct sockaddr_in);
  while (1) {
    SOCKET new_sock = accept(s, (struct sockaddr *)&client, &c);
    _beginthread(client_handler, 0, (void *)new_sock);
  }

  DeleteCriticalSection(&clients_lock);
  closesocket(s);
  WSACleanup();
}

void recv_thread(void *arg) { // ✅ không trả về void*
  SOCKET s = *(SOCKET *)arg;
  ChatMessage msg;
  while (1) {
    int r = recv(s, (char *)&msg, sizeof(msg), 0);
    if (r <= 0)
      break;
    printf("\n[%s] %s\n> ", msg.sender, msg.text);
    fflush(stdout);
  }
  _endthread();
}

void socket_client_run(const char *host, int port, const char *username) {
  WSADATA wsa;
  WSAStartup(MAKEWORD(2, 2), &wsa);
  SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(host);
  server.sin_port = htons(port);

  if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
    printf("❌ Cannot connect to server.\n");
    logger_log("Connection to %s:%d failed", host, port);
    WSACleanup();
    return;
  }

  printf("Connected to server!\n");
  logger_log("[CLIENT] Connected to server.");

  // Gửi username để đăng ký
  ChatMessage hello = {0};
  strcpy(hello.sender, username);
  strcpy(hello.text, "[HELLO]");
  send(s, (char *)&hello, sizeof(hello), 0);

  _beginthread(recv_thread, 0, (void *)&s);

  printf("Type /helps for available commands.\n");
  char input[256];
  ChatMessage msg;
  strcpy(msg.sender, username);

  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);
    trim_newline(input);

    if (strcmp(input, "/helps") == 0) {
      printf("Available commands:\n");
      printf("/helps       Show all commands\n");
      printf("/users       List all users\n");
      printf("/groups      List your groups\n");
      printf("/<username>  Chat privately\n");
      printf("/<groupId>   Chat in group\n");
      printf("/esc         Exit current chat\n");
      printf("/exit        Quit program\n");
      continue;
    } else if (strcmp(input, "/exit") == 0) {
      break;
    } else if (input[0] == '/') {
      strcpy(msg.receiver, input + 1);
      printf("Enter message: ");
      fgets(msg.text, sizeof(msg.text), stdin);
      trim_newline(msg.text);
      send(s, (char *)&msg, sizeof(msg), 0);
    } else {
      strcpy(msg.receiver, "ALL");
      strcpy(msg.text, input);
      send(s, (char *)&msg, sizeof(msg), 0);
    }
  }

  closesocket(s);
  WSACleanup();
}

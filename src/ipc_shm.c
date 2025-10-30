#include "ipc_shm.h"
#include "chat_manager.h"
#include "logger.h"
#include "utils.h"
#include <process.h>
#include <stdio.h>
#include <windows.h>

#define MAX_MSG 128

typedef struct {
  ChatMessage buffer[MAX_MSG];
  int head, tail, count;
} SharedRegion;

static HANDLE hMap, hMutex;
static SharedRegion *region;

void shm_server_run() {
  hMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0,
                           sizeof(SharedRegion), "Global\\IPC_CHAT_SHM");
  region = (SharedRegion *)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0,
                                         sizeof(SharedRegion));
  hMutex = CreateMutex(NULL, FALSE, "Global\\IPC_CHAT_MUTEX");
  memset(region, 0, sizeof(SharedRegion));
  logger_log("[SHM] Server started.");

  while (1) {
    WaitForSingleObject(hMutex, INFINITE);
    if (region->count > 0) {
      ChatMessage msg = region->buffer[region->head];
      region->head = (region->head + 1) % MAX_MSG;
      region->count--;
      logger_log("[SHM] %s -> %s : %s", msg.sender, msg.receiver, msg.text);
      chat_manager_append_message(&msg);
    }
    ReleaseMutex(hMutex);
    Sleep(100);
  }
}

void shm_client_run(const char *username) {
  hMap = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, "Global\\IPC_CHAT_SHM");
  region = (SharedRegion *)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0,
                                         sizeof(SharedRegion));
  hMutex = OpenMutex(SYNCHRONIZE, FALSE, "Global\\IPC_CHAT_MUTEX");

  printf("[SHM] Connected as %s\n", username);
  ChatMessage msg;
  strcpy(msg.sender, username);
  char receiver[64], text[256];

  while (1) {
    printf("To: ");
    fgets(receiver, 64, stdin);
    trim_newline(receiver);
    printf("Message: ");
    fgets(text, 256, stdin);
    trim_newline(text);
    strcpy(msg.receiver, receiver);
    strcpy(msg.text, text);
    msg.isGroup = false;

    WaitForSingleObject(hMutex, INFINITE);
    if (region->count < MAX_MSG) {
      region->buffer[region->tail] = msg;
      region->tail = (region->tail + 1) % MAX_MSG;
      region->count++;
    }
    ReleaseMutex(hMutex);
  }
}

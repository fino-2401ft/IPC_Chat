#ifndef IPC_SHM_H
#define IPC_SHM_H
#include "message.h"

void shm_server_run();
void shm_client_run(const char *username);

#endif

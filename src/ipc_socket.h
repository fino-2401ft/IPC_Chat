#ifndef IPC_SOCKET_H
#define IPC_SOCKET_H

#include "message.h"
#include <winsock2.h>


#pragma comment(lib, "ws2_32.lib")

// SERVER SIDE
void socket_server_run(int port);

// CLIENT SIDE
void socket_client_run(const char *server_ip, int port, const char *username);

#endif

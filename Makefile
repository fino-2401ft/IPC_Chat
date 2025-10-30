CC = gcc
CFLAGS = -Wall -O2
SRC = src
OBJ = $(SRC)/chat_manager.o $(SRC)/logger.o $(SRC)/utils.o $(SRC)/ipc_socket.o $(SRC)/ipc_shm.o

all: chat_server chat_client

chat_server: $(SRC)/chat_server.c $(OBJ)
	$(CC) $(CFLAGS) -o build/chat_server $(SRC)/chat_server.c $(OBJ) -lws2_32

chat_client: $(SRC)/chat_client.c $(OBJ)
	$(CC) $(CFLAGS) -o build/chat_client $(SRC)/chat_client.c $(OBJ) -lws2_32

clean:
	del /Q build\*.exe 2>nul
	del /Q $(SRC)\*.o 2>nul

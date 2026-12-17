CC = gcc

CFLAGS = -Wall -Wextra -O2

TARGET = server.exe

SOURCES = server.c ssl_utils.c server_socket.c client_handler.c

LIBS = -lssl -lcrypto -lws2_32

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LIBS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
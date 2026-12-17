CC = gcc

CFLAGS = -Wall -Wextra -O2

LIBS = -lssl -lcrypto -lws2_32

TARGET = server.exe

SOURCE = server.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE) $(LIBS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)
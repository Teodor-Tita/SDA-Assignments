CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGET = tema1
SRC = tema1.c

build: $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: build
	./$(TARGET)

clean:
	rm -f $(TARGET)


CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = search_index

SRCS = operations.c header.h trie_functions.c list_functions.c main.c heap_functions.c

OBJS = $(SRCS:.c=.o)

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) *.o



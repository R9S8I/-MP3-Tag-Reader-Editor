
CC = gcc
CFLAGS = -Wall -Wextra -g

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, %.o, $(SRC))

TARGET = mp3tag

$(TARGET): $(OBJ)
	$(CC) -o $@ $^

clean:
	rm -f $(OBJ) $(TARGET) a.out

.PHONY: clean

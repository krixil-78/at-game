CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = $(wildcard *.c)
TARGET = at_game.exe

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	del $(TARGET)
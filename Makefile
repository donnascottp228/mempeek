CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2 -Iinclude
TARGET = mempeek
SRC = src/main.c

all: $(TARGET)

$(TARGET): $(SRC) ; $(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean: ; rm -f $(TARGET)

.PHONY: all clean

CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = main.c board.c game.c input.c
OBJ = $(SRC:.c=.o)
TARGET = twixt

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: clean

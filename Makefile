CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

bataille: $(OBJ)
	$(CC) $(CFLAGS) -o bataille $(OBJ)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o bataille bataille.exe

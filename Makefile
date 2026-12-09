CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -g

TARGET = vault

SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c, build/%.o, $(SRCS))
DEPS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

build/%.o: src/%.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f build/*.o

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: clean fclean re
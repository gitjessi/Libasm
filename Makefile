
NAME = libasm.a
TEST = test

NASM = nasm
NASMFLAGS = -f elf64

CC = gcc
CFLAGS = -Wall -Wextra -Werror

SRCS = sources/ft_strlen.s \
       sources/ft_strcpy.s \
       sources/ft_strcmp.s \
       sources/ft_write.s \
       sources/ft_read.s \
       sources/ft_strdup.s \
	   sources/ft_calloc.s

OBJS = $(SRCS:.s=.o)

all: $(NAME) $(TEST)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

$(TEST): main.c libasm.h $(NAME)
	$(CC) $(CFLAGS) main.c -L. -lasm -o $(TEST)

sources/%.o: sources/%.s
	$(NASM) $(NASMFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(TEST)

re: fclean all

.PHONY: all clean fclean re

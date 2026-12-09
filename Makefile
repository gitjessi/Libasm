NAME = libasm.a

NASM = nasm
NASMFLAGS = -f elf64

CC = gcc
CFLAGS = -Wall -Wextra -Werror

SRCS = sources/ft_strlen.s \
       sources/ft_strcpy.s \
       sources/ft_strcmp.s \
       sources/ft_write.s \
       sources/ft_read.s \
       sources/ft_strdup.s

OBJS = $(SRCS:.s=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

sources/%.o: sources/%.s
	$(NASM) $(NASMFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
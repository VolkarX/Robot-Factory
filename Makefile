#
# EPITECH PROJECT, 2026
# G-CPE-200-MAR-2-1-robotfactory-5
# File description:
# Makefile
#

SRC = src/parsing/check_op.c \
		src/parsing/clean_line.c \
		src/parsing/add_label.c \
		src/parsing/free_lists.c \
		src/parsing/free_program.c \
		src/parsing/parse_body.c \
		src/parsing/parse_file.c \
		src/parsing/parse_header.c \
		src/main.c \
		src/utils.c \
		src/write_cor.c \
		src/op.c

OBJ = $(SRC:.c=.o)

NAME = robot-factory

CC = clang

CFLAGS = -I./include -Wall -Wextra

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f $(OBJ)
	rm -f *~
	rm -f *.pch

fclean: clean
	rm -f $(NAME)

re: fclean all

valgrind: fclean
	$(CC) $(SRC) -o $(NAME) $(CFLAGS) -g3
	valgrind --leak-check=full --track-origins=yes ./$(NAME) test/G-CPE-200_champions/abel.s

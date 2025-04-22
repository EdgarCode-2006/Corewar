##
## EPITECH PROJECT, 2024
## edgar
## File description:
## Makefile
##

SRC		=	my_str_to_word_array_n.c \
			my_strlen.c \
			add_str.c \
			my_strstr.c \
			my_free_word_array.c \
			my_strcat.c \
			my_strdup.c \
			my_strcmp_n.c \
			my_putstr.c \
			my_getnbr.c \
			my_strcmp.c \
			my_strncpy.c \
			my_put_nbr.c \
			str_is_num.c \
			my_memset.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

HEADER = my.h

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	cp $(NAME) ../../
	cp include/$(HEADER) ../../include

clean:
	rm -f $(OBJ)
	rm -f ../../$(NAME)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean

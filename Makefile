##
## EPITECH PROJECT, 2024
## edgar
## File description:
## Makefile
##

SRC 	= 	src/main.c \
			src/corewar.c	\
			src/Parser/add_champions.c \
			src/Parser/swap32.c \
			src/Parser/get_comment.c \
			src/Parser/get_prog_size.c \
			src/Parser/flag_parsing.c \
			src/add_child.c \
			src/fill_ram.c \
			src/free_vm.c \
			src/my_memset.c	\
			src/count_champs.c	\
			src/op.c	\
			src/delete_parent.c \
			src/instructions.c	\
			src/Instructions/add.c	\
			src/Instructions/get_param_values.c	\
			src/Instructions/write_bytes.c	\
			src/Instructions/aff.c	\
			src/Instructions/and.c	\
			src/Instructions/fork.c	\
			src/Instructions/get_coding_bytes.c	\
			src/Instructions/ld.c	\
			src/Instructions/ldi.c	\
			src/Instructions/lfork.c	\
			src/Instructions/live.c	\
			src/Instructions/lld.c	\
			src/Instructions/lldi.c	\
			src/Instructions/or.c	\
			src/Instructions/st.c	\
			src/Instructions/sti.c	\
			src/Instructions/sub.c	\
			src/Instructions/xor.c	\
			src/Instructions/zjmp.c	\
			bonus/display.c \
			bonus/conclusion.c \

SRC_TEST =	src/corewar.c	\
			src/Parser/add_champions.c \
			src/Parser/swap32.c \
			src/Parser/get_comment.c \
			src/Parser/get_prog_size.c \
			src/Parser/flag_parsing.c \
			src/add_child.c \
			src/fill_ram.c \
			src/free_vm.c \
			src/my_memset.c	\
			src/count_champs.c	\
			src/op.c	\
			src/delete_parent.c \
			src/instructions.c	\
			src/Instructions/add.c	\
			src/Instructions/get_param_values.c	\
			src/Instructions/write_bytes.c	\
			src/Instructions/aff.c	\
			src/Instructions/and.c	\
			src/Instructions/fork.c	\
			src/Instructions/get_coding_bytes.c	\
			src/Instructions/ld.c	\
			src/Instructions/ldi.c	\
			src/Instructions/lfork.c	\
			src/Instructions/live.c	\
			src/Instructions/lld.c	\
			src/Instructions/lldi.c	\
			src/Instructions/or.c	\
			src/Instructions/st.c	\
			src/Instructions/sti.c	\
			src/Instructions/sub.c	\
			src/Instructions/xor.c	\
			src/Instructions/zjmp.c	\
			bonus/display.c \
			bonus/conclusion.c \

OBJ		=	$(SRC:.c=.o)

OBJ_TEST = $(SRC_TEST:.c=.o)

NAME 	= 	corewar

TEST_NAME = unit_tests

CFLAGS  =   -Iinclude -g3 -Werror -Wextra

TEST_FLAGS = -lcriterion --coverage -lncurses

TEST_FILE = tests/test_corewar.c

LIB = -Lsrc/lib -lmy

all: $(NAME)


$(NAME): $(OBJ)
	$(MAKE) -C src/lib
	gcc -o $(NAME) $(OBJ) $(LIB) -lncurses

clean:
	rm -f $(OBJ) $(OBJ_TEST)

fclean: clean clean_tests
	rm -f $(NAME)
	$(MAKE) -C src/lib fclean

tests_run:
	$(MAKE) -C src/lib
	gcc -o $(TEST_NAME) $(TEST_FILE) $(SRC_TEST) $(LIB) $(CFLAGS) $(TEST_FLAGS)
	./$(TEST_NAME)

clean_tests:
	rm -f *.gcno
	rm -f *.gcda
	rm -f $(TEST_NAME)

re: fclean all

.PHONY: all clean fclean re clean_tests tests_run

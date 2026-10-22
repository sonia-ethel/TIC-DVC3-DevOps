##
## ETNA my_ls
## Makefile
## File description:
## make re all clean fclean
##

NAME    =	my_ls

SRC     =       src/main.c \
                src/my_str.c \
				src/options.c \
				src/args.c \
                src/file_list.c \
				src/my_ls_l.c \
				src/my_ls_l_fields.c \

OBJ =  $(SRC:.c=.o)

CPPFLAGS += -I./include

CFLAGS += -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: re all clean fclean

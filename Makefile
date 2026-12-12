CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = push_swap

SRC = parse/main.c parse/parse.c parse/add_node.c parse/stack_tools.c \
      tools/ft_atoi.c tools/ft_split.c sort/chunk_tools.c \
	  sort/small.c sort/indexing.c sort/large.c sort/sort.c \
	  tools/push.c tools/reverse.c tools/rotate.c \
	  tools/swap.c

OBJ = ${SRC:.c=.o}
HEADER = includes/push_swap.h

all: ${NAME}

${NAME}: ${OBJ}
	${CC} ${CFLAGS} ${OBJ} -o ${NAME}

%.o: %.c ${HEADER}
	${CC} ${CFLAGS} -c $< -o $@

clean:
	rm -f ${OBJ}

fclean: clean
	rm -f ${NAME}

re: fclean all
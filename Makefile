NAME = push_swap
BONUS_NAME = checker
CC = cc
CFLAGS = -Wall -Wextra -Werror

COMMON_SRCS = parsing.c split.c stack.c utils.c \
              swap.c push.c rotate.c reverse_rotate.c \
              smart.c index.c atoi.c

SRCS = main.c push_swap.c sort_small.c radix.c $(COMMON_SRCS)
BONUS_SRCS = bonus/checker.c $(COMMON_SRCS)

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

test: $(NAME) $(BONUS_NAME)
	python3 tools/bench_and_viz.py --test

bench: $(NAME) $(BONUS_NAME)
	python3 tools/bench_and_viz.py --bench

viz: $(NAME)
	python3 tools/bench_and_viz.py --viz 20

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus test bench viz clean fclean re

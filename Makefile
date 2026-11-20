NAME    = push_swap.a
CC      = cc
LIBFT = libft/libft.a
FT_PRINTFT = ft_printf/libftprintf.a
CFLAGS  = -Wall -Wextra -Werror -I includes -I libft -I ft_printf
AR = ar
HEADER = includes/push_swap.h
SRCS    = src/main.c \
          src/parsing/parse_args.c src/parsing/parse_flags.c \
          src/parsing/parse_validate.c src/parsing/parse_error.c \
          src/stack/stack_node.c src/stack/stack_clear.c \
          src/stack/stack_utils.c \
          src/ops/core_swap_push.c src/ops/core_rotate.c \
          src/ops/ops_swap.c src/ops/ops_push.c \
          src/ops/ops_rotate.c src/ops/ops_rrotate.c \
          src/metrics/disorder.c src/metrics/bench.c \
          src/algos/sort_stack.c src/algos/simple_sort.c \
          src/algos/medium_sort.c src/algos/complex_sort.c


OBJS = $(SRCS:%.c=%.o)


all:$(NAME)

$(NAME):$(OBJS) $(LIBFT) $(FT_PRINTFT)
	$(AR) crs $@ $^

%.o:%.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C libft

$(FT_PRINTFT):
	make -C ft_printf

clean:
	make -C libft clean
	make -C ft_printf clean
	rm -rf $(OBJS)

fclean: clean
	make -C libft fclean
	make -C ft_printf fclean
	rm -rf $(NAME)

re: fclean all
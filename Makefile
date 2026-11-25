NAME      = push_swap
CC        = cc
CFLAGS    = -Wall -Wextra -Werror -I includes -I libft -I ft_printf
LIBFT     = libft/libft.a
FT_PRINTF = ft_printf/libftprintf.a
HEADER    = includes/push_swap.h

SRCS      = src/main.c \
            src/parsing/parse_args.c src/parsing/parse_flags.c \
            src/parsing/parse_validate.c src/parsing/parse_error.c \
            src/stack/stack_node.c src/stack/stack_clear.c \
            src/stack/stack_utils.c \
            src/ops/core_swap_push.c src/ops/core_rotate.c \
            src/ops/ops_swap.c src/ops/ops_push.c \
            src/ops/ops_rotate.c src/ops/ops_rrotate.c \
            src/metrics/disorder.c src/metrics/bench.c \
            src/algos/sort_stack.c src/algos/simple_sort.c \
            src/algos/medium_sort.c src/algos/complex_sort.c \
			src/algos/helpers.c src/metrics/helpers.c src/algos/sort_three.c

OBJS      = $(SRCS:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(FT_PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(FT_PRINTF) -o $(NAME) -g

obj/%.o: src/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@ -g

$(LIBFT):
	$(MAKE) -C libft

$(FT_PRINTF):
	$(MAKE) -C ft_printf

clean:
	$(MAKE) -C libft clean
	$(MAKE) -C ft_printf clean
	rm -rf obj

fclean: clean
	$(MAKE) -C libft fclean
	$(MAKE) -C ft_printf fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
.SECONDARY: $(OBJS)

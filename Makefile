NAME       = push_swap
BONUS_NAME = checker
CC         = cc
CFLAGS     = -Wall -Wextra -Werror -I includes -I libft -I ft_printf
CFLAGS_BON = $(CFLAGS) -I bonus -I bonus/get_next_line

LIBFT      = libft/libft.a
FT_PRINTF  = ft_printf/libftprintf.a
HEADER     = includes/push_swap.h

# ---------------- mandatory ----------------
SRCS = src/main.c \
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

OBJS = $(SRCS:src/%.c=obj/%.o)

# ---------------- bonuus ----------------
# files from src/ that the checker reuses them
SRCS_SH = src/parsing/parse_validate.c src/parsing/parse_error.c \
			src/stack/stack_node.c src/stack/stack_clear.c \
			src/stack/stack_utils.c \
			src/ops/core_swap_push.c src/ops/core_rotate.c

# files that exist only in bonus folder
SRCS_BON = bonus/main_bonus.c bonus/parse_bonus.c bonus/ops_bonus.c \
			bonus/get_next_line/get_next_line.c \
			bonus/get_next_line/get_next_line_utils.c

OBJS_SH  = $(SRCS_SH:src/%.c=obj/%.o)
OBJS_BON = $(SRCS_BON:bonus/%.c=obj/bonus/%.o)

# ---------------- rules ----------------
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(FT_PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(FT_PRINTF) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(LIBFT) $(FT_PRINTF) $(OBJS_BON) $(OBJS_SH)
	$(CC) $(CFLAGS_BON) $(OBJS_BON) $(OBJS_SH) $(LIBFT) $(FT_PRINTF) -o $(BONUS_NAME)

obj/%.o: src/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

obj/bonus/%.o: bonus/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS_BON) -c $< -o $@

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
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
.SECENDARY: $(OBJS) $(OBJS_BON)

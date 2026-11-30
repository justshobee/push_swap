NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror
CINCFLAGS = -I./srcs/push_operation -I./srcs/parsing -I./srcs/math -I./srcs/stack -I./srcs/libft -I./srcs/algorithms -I./srcs/dlist -I./srcs/error_handler -I./bonus -I./includes

LIBFTPATH = srcs/libft
LIBFT = $(LIBFTPATH)/libft.a
PUSHSPLIB = pushswap.a

SRCS = srcs/push_operation/ft_pushoperation_helper.c \
		srcs/push_operation/ft_pushoperation_one.c \
		srcs/push_operation/ft_pushoperation_three.c \
		srcs/push_operation/ft_pushoperation_two.c

SRCS += srcs/dlist/ft_intnode.c \
		srcs/stack/ft_stack_one.c \
		srcs/stack/ft_stack_two.c

SRCS += srcs/algorithms/ft_push_sort_helper.c \
		srcs/algorithms/ft_push_selection_sort.c \
		srcs/algorithms/ft_push_chunk_sort_helper.c \
		srcs/algorithms/ft_push_chunk_sort.c \
		srcs/algorithms/ft_push_radix_sort.c

SRCS += srcs/math/ft_math.c

SRCS += srcs/parsing/ft_parse_args.c \
		srcs/parsing/ft_parse_error.c \
		srcs/parsing/ft_parse_flags.c \
		srcs/parsing/ft_parse_validate.c

SRCS += srcs/error_handler/ft_error_handler.c \
		srcs/benchmark/ft_benchmark.c \
		srcs/route/ft_route.c

BSRCS = bonus/ops_input/ft_input.c \
		bonus/execute_op/ft_exec_op.c \
		bonus/input_handler/ft_input_handler.c

OBJS = $(SRCS:.c=.o)
MAINPUSH = main.c
MAINCHECKER = bonus/main.c
BOBJS = $(BSRCS:.c=.o)

all: $(NAME)

$(NAME): $(PUSHSPLIB)
	$(CC) $(CFLAGS) $(CINCFLAGS) $(MAINPUSH) $(PUSHSPLIB) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BOBJS) $(PUSHSPLIB) $(MAINCHECKER)
	$(CC) $(CFLAGS) $(CINCFLAGS) $(BOBJS) $(MAINCHECKER) $(PUSHSPLIB) -o $@

$(PUSHSPLIB): $(LIBFT) $(OBJS)
	cp $(LIBFT) $@
	ar rcs $@ $(OBJS)

$(LIBFT):
	$(MAKE) -C $(LIBFTPATH)

%.o: %.c
	$(CC) $(CFLAGS) $(CINCFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFTPATH) clean
	rm -f $(OBJS) $(BOBJS) $(MAINO)

fclean: clean
	$(MAKE) -C $(LIBFTPATH) fclean
	rm -f $(PUSHSPLIB) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re

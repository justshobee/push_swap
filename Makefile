NAME = push_swap

CC = cc
CLFAGS = -Wall -Wextra -Werror
CINCFLAGS = -I. -Imath -Istack -Ilibft -Ipush_operation -Ialgorithms

PUSHSPLIB = pushswap.a
LIBFT = libft.a

LIBFTPATH = libft

SRCS = push_operation/ft_pushoperation_helper.c \
		push_operation/ft_pushoperation_one.c \
		push_operation/ft_pushoperation_three.c \
		push_operation/ft_pushoperation_two.c

SRCS += stack/ft_intnode.c \
		stack/ft_stack_one.c \
		stack/ft_stack_two.c

SRCS += algorithms/ft_push_sort_helper.c \
		algorithms/ft_push_selection_sort.c \
		algorithms/ft_push_chunk_sort_helper.c \
		algorithms/ft_push_chunk_sort.c \
		algorithms/ft_push_radix_sort.c \

SRCS += math/ft_math.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)
	$(CC) $(CLFAGS) $(CINCFLAGS) main.c $(PUSHSPLIB) -o $(NAME)

$(NAME): $(PUSHSPLIB)

$(PUSHSPLIB): $(LIBFTPATH)
	cp $(LIBFTPATH)/$(LIBFT) $@
	ar rcs $@ $(OBJS)

$(LIBFTPATH): $(OBJS)
	make -C $(LIBFTPATH)

%.o: %.c
	$(CC) $(CFLAGS) $(CINCFLAGS) -c $< -o $@

clean:
	make -C $(LIBFTPATH) clean
	rm -rf $(OBJS)

fclean: clean
	make -C $(LIBFTPATH) fclean
	rm -rf $(PUSHSPLIB)
	rm $(NAME)

re: fclean all

.PHONY: clean fclean re $(LIBFTPATH)

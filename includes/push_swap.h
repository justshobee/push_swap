/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 13:49:27 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/26 13:07:46 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"
# include "ft_printf.h"

/* strategies */
# define ADAPTIVE	0
# define SIMPLE		1
# define MEDIUM		2
# define COMPLEX	3
# define BENCH		42

/* doubly linked list */
typedef struct s_node
{
	int				data;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

/* stack */
typedef struct s_stack
{
	t_node	*head;
	t_node	*tail;
	int		size;
}	t_stack;

/* counters of all operations */
typedef struct s_state
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	total;
}	t_state;

/* ---------- parsing ---------- */
void	parse_args(t_stack *a, char **args, int *strategy,
			int *bench);
void	take_token(t_stack *s, char **list, int *strategy, int *bench);
int		is_start_minus(char *s);
int		check_flag(char *s, int *strategy, int *bench);
int		is_valid_int(char *s);
int		check_overflow(long res, int digit, int sign);
int		ft_atoi_safe(char *s, int *out);
int		has_duplicates(t_stack *s);
void	exit_error(t_stack *a, char **list);
void	free_list(char **list);

/* ---------- stack ---------- */
t_node	*ft_node_new(int data);
int		ft_check_node_new(t_stack *s, int val);
void	ft_stack_add_back(t_stack *s, t_node *newlst);
void	ft_stack_add_front(t_stack *s, t_node *newlst);
void	ft_stack_delone(t_stack *s);
void	ft_stack_clear(t_stack *s);
int		is_sorted(t_stack *a);
void	assign_indeces(t_stack *a);

/* ---------- core operations (no counting, no printing) ---------- */
void	swap(t_stack *s);
void	push(t_stack *src, t_stack *dst);
void	rotate(t_stack *s);
void	reverse_rotate(t_stack *s);

/* ---------- the 11 operations ---------- */
void	sa(t_stack *s, t_state *state);
void	sb(t_stack *s, t_state *state);
void	ss(t_stack *a, t_stack *b, t_state *state);
void	pa(t_stack *a, t_stack *b, t_state *state);
void	pb(t_stack *a, t_stack *b, t_state *state);
void	ra(t_stack *s, t_state *state);
void	rb(t_stack *s, t_state *state);
void	rr(t_stack *a, t_stack *b, t_state *state);
void	rra(t_stack *s, t_state *state);
void	rrb(t_stack *s, t_state *state);
void	rrr(t_stack *a, t_stack *b, t_state *state);

/* ---------- metrics ---------- */
void	put_stat(char *label, int value);
void	print_disorder(double disorder);
void	put_class(int kind);
void	put_strategy(int strategy, int adp_choice);
double	compute_disorder(t_stack *a);
void	adaptive_choice(double disorder, int *adp_choice);
void	print_bench(double disorder, int strategy, t_state *st,
			int adp_choice);

/* ---------- algorithms ---------- */
void	sort_stack(t_stack *a, t_stack *b, int strategy, t_state *state);
void	simple_sort(t_stack *a, t_stack *b, t_state *state);
void	medium_sort(t_stack *a, t_stack *b, t_state *state);
void	complex_sort(t_stack *a, t_stack *b, t_state *state);

/* ---------- helpers in sorting ---------- */
int		ft_sqrt(int n);
int		find_pos(t_stack *a, int index);
void	transfer_to_a(t_stack *a, t_stack *b, t_state *state);
void	bring_to_top_b(t_stack *b, t_state *state, int pos);
void	sort_small(t_stack *a, t_stack *b, t_state *st);
void	sort_three(t_stack *a, t_state *st);

#endif

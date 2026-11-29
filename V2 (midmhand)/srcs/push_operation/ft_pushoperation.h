/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushoperation.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 22:13:27 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/26 21:49:33 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSHOPERATION_H
# define FT_PUSHOPERATION_H

# include "ft_stack.h"

typedef struct s_op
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
}	t_op;

// push operation helper
double	disorder(t_stack *s);
void	ft_swap_top(t_stack *s);
void	ft_push_top(t_stack *from, t_stack *to);
void	ft_rotate(t_stack *s);
void	ft_reverse_rotate(t_stack *s);

// push operation
void	ft_sa(t_stack *a, int silence);
void	ft_sb(t_stack *b, int silence);
void	ft_ss(t_stack *a, t_stack *b, int silence);
void	ft_pa(t_stack *a, t_stack *b, int silence);
void	ft_pb(t_stack *a, t_stack *b, int silence);
void	ft_ra(t_stack *a, int silence);
void	ft_rb(t_stack *b, int silence);
void	ft_rr(t_stack *a, t_stack *b, int silence);
void	ft_rra(t_stack *a, int silence);
void	ft_rrb(t_stack *b, int silence);
void	ft_rrr(t_stack *a, t_stack *b, int silence);

#endif

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:04:34 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/26 13:04:43 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

int	run_swap_push(char *s, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(s, "sa", 3))
		swap(a);
	else if (!ft_strncmp(s, "sb", 3))
		swap(b);
	else if (!ft_strncmp(s, "ss", 3))
	{
		swap(a);
		swap(b);
	}
	else if (!ft_strncmp(s, "pa", 3))
		push(b, a);
	else if (!ft_strncmp(s, "pb", 3))
		push(a, b);
	else
		return (0);
	return (1);
}

int	run_rotate(char *s, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(s, "ra", 3))
		rotate(a);
	else if (!ft_strncmp(s, "rb", 3))
		rotate(b);
	else if (!ft_strncmp(s, "rr", 3))
	{
		rotate(a);
		rotate(b);
	}
	else
		return (0);
	return (1);
}

int	run_rrotate(char *s, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(s, "rra", 4))
		reverse_rotate(a);
	else if (!ft_strncmp(s, "rrb", 4))
		reverse_rotate(b);
	else if (!ft_strncmp(s, "rrr", 4))
	{
		reverse_rotate(a);
		reverse_rotate(b);
	}
	else
		return (0);
	return (1);
}

int	exec_op(char *s, t_stack *a, t_stack *b)
{
	return (run_swap_push(s, a, b)
		|| run_rotate(s, a, b)
		|| run_rrotate(s, a, b));
}

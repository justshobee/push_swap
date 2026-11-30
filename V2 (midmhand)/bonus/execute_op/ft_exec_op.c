/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec_op.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:29:44 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/29 18:56:12 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_checker.h"

static int	ft_is_op(char *s, char *name)
{
	return (ft_strncmp(s, name, ft_strlen(name) + 1) == 0);
}

static void	ft_exec_op(char *op, t_stack *a, t_stack *b)
{
	if (ft_is_op(op, "sa"))
		ft_sa(a, 1);
	else if (ft_is_op(op, "sb"))
		ft_sb(b, 1);
	else if (ft_is_op(op, "ss"))
		ft_ss(a, b, 1);
	else if (ft_is_op(op, "pa"))
		ft_pa(a, b, 1);
	else if (ft_is_op(op, "pb"))
		ft_pb(a, b, 1);
	else if (ft_is_op(op, "ra"))
		ft_ra(a, 1);
	else if (ft_is_op(op, "rb"))
		ft_rb(b, 1);
	else if (ft_is_op(op, "rr"))
		ft_rr(a, b, 1);
	else if (ft_is_op(op, "rra"))
		ft_rra(a, 1);
	else if (ft_is_op(op, "rrb"))
		ft_rrb(b, 1);
	else if (ft_is_op(op, "rrr"))
		ft_rrr(a, b, 1);
}

void	ft_sort_simulation(t_stack *a, t_stack *b, char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		ft_exec_op(arr[i], a, b);
		i++;
	}
}

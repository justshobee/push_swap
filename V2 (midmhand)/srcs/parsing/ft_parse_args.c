/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:24 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/27 16:48:22 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_parsing.h"

void	take_token_helper(t_stack *s, char **list, int i)
{
	t_intnode	*n;
	int			status;
	int			val;

	status = ft_atoi_safe(list[i], &val);
	if (status == 1 || ft_is_in_list(s->head, val))
		exit_error(s, list);
	n = create_intnode(val);
	if (!n)
		exit_error(s, list);
	ft_push_back(s, n);
}

void	take_token(t_stack *s, char **list, int *strategy, int *bench)
{
	int	i;

	i = 0;
	while (list[i])
	{
		if (strategy && bench && is_start_minus(list[i]))
		{
			if (!check_flag(list[i] + 2, strategy, bench))
				exit_error(s, list);
		}
		else if (is_valid_int(list[i]))
		{
			take_token_helper(s, list, i);
		}
		else
		{
			exit_error(s, list);
		}
		i++;
	}
	free_list(list);
}

void	ft_parse_args(t_stack *a, char **args, int *strategy, int *bench)
{
	int		i;
	char	**list;

	i = 1;
	while (args[i])
	{
		list = ft_split(args[i], ' ');
		if (!list || !list[0])
			exit_error(a, list);
		take_token(a, list, strategy, bench);
		i++;
	}
}

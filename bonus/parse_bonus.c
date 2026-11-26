/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:04:46 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/26 13:04:48 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	take_token_bonus(t_stack *s, char **list)
{
	int	i;
	int	val;

	i = 0;
	while (list[i])
	{
		if (!is_valid_int(list[i]) || !ft_atoi_safe(list[i], &val)
			|| !ft_check_node_new(s, val))
			exit_error(s, list);
		i++;
	}
	free_list(list);
}

void	parse_args_bonus(t_stack *a, char **args)
{
	int		i;
	char	**list;

	i = 1;
	while (args[i])
	{
		list = ft_split(args[i], ' ');
		if (!list || !list[0])
			exit_error(a, list);
		take_token_bonus(a, list);
		i++;
	}
}

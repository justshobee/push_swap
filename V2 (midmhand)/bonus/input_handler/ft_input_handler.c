/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_input_handler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:00:35 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/27 18:40:47 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_checker.h"

void	ft_input_handler(t_stack *a, t_stack *b, char **s, char ***arr)
{
	*s = ft_input();
	if (!(*s))
	{
		ft_free_stack(a);
		ft_free_stack(b);
		ft_error_handler();
	}
	*arr = ft_split(*s, ' ');
	if (!(*arr))
	{
		ft_free_stack(a);
		ft_free_stack(b);
		ft_error_handler();
	}
}

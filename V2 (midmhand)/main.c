/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 15:34:40 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/27 20:59:17 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static void	ft_free_stacks(t_stack *a, t_stack *b, int isError)
{
	if (a)
		ft_free_stack(a);
	if (b)
		ft_free_stack(b);
	if (isError)
		ft_error_handler();
}

int	main(int argc, char **argv)
{
	t_stack		*st;
	t_stack		*stb;
	t_sortopt	data;

	if (argc < 1)
		return (0);
	st = NULL;
	stb = NULL;
	st = ft_create_stack();
	if (!st)
		ft_free_stacks(st, stb, 1);
	ft_bzero(&data, sizeof(t_sortopt));
	ft_parse_args(st, argv, &data.srt_type, &data.bench);
	stb = ft_create_stack();
	if (!stb)
		ft_free_stacks(st, stb, 1);
	data.disorder = disorder(st);
	if (st->size < 2)
		return (ft_free_stacks(st, stb, 0), 0);
	ft_route(st, stb, &data);
	ft_free_stacks(st, stb, 0);
	return (0);
}

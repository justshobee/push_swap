/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:34:53 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/29 17:36:50 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_checker.h"

static void	ft_free_stacks(t_stack *a, t_stack *b, int isError)
{
	if (a)
		ft_free_stack(a);
	if (b)
		ft_free_stack(b);
	if (isError)
		ft_error_handler();
}

static void	ft_free_program(t_stack *a, t_stack *b, char **arr, char *s)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
	free(s);
	ft_free_stack(a);
	ft_free_stack(b);
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	char	*s;
	char	**arr;

	if (argc < 2)
		return (0);
	a = NULL;
	b = NULL;
	a = ft_create_stack();
	if (!a)
		ft_free_stacks(a, b, 1);
	ft_parse_args(a, argv, NULL, NULL);
	ft_input_handler(a, b, &s, &arr);
	b = ft_create_stack();
	if (!b)
		ft_free_stacks(a, b, 1);
	ft_sort_simulation(a, b, arr);
	if (!ft_is_sorted(a) || b->size != 0)
		write(1, "KO\n", 3);
	else
		write(1, "OK\n", 3);
	ft_free_program(a, b, arr, s);
	return (0);
}

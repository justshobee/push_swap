/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 15:34:40 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/22 16:41:56 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_sort.h"
// #include <stdio.h>

int main(int argc, char **argv)
{
	t_stack *st = ft_create_stack();
	t_stack *stb = ft_create_stack();

	if (argc < 1)
		return 0;

	int i = argc - 1;
	while (i > 0)
		ft_push_front(st, create_intnode(ft_atoi(argv[i--])));

	if (ft_is_sorted(st))
		return 0;

	/* ==== Uncomment one of them to use one sorting algorithms ==== */
	t_op *p = ft_push_selection_sort(st, stb);
	// t_op *p = ft_push_chunk_sort(st, stb);
	// t_op *p = ft_push_radix_sort(st, stb);


	/* ==== Uncomment this block to see the numbers after sort ==== */
	// t_intnode n = st->head;
	// while (n)
	// {
	// 	printf("%d\n", n->num);
	// 	n = n->next;
	// }

	// Make sure to free :)
	free(p);
	ft_free_stack(st);
	ft_free_stack(stb);
}

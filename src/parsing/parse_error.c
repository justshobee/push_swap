/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:35 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:21:40 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    free_list(char **list)
{
    int     i;

    if (!list)
        return ;
    i = 0;
    while (list[i])
    {
        free(list[i]);
        i++;
    }
    free(list);
}

void    exit_error(t_stack *a, char **list)
{
    free_list(list);
    if (a->head != NULL)
        ft_stack_clear(a);
    write(2, "Error\n", 6);
    exit(1);
}

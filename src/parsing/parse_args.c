/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:24 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:21:31 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    take_token(t_stack *s, char **list, int *strategy, int *bench)
{
    int i;
    int val;

    i = 0;
    while (list[i])
    {
        if (is_start_minus(list[i]))
        {
            if (!check_flag(list[i] + 2, strategy, bench))
                exit_error(s, list);
        } else if (is_valid_int(list[i]))
        {
            if (ft_atoi_safe(list[i], &val) == 1 || !ft_check_node_new(s, val))
                exit_error(s, list);
        } else
            exit_error(s, list);
        i++;
    }
    free_list(list);
}

void    parse_args(t_stack *a, int size, char **args, int *strategy, int *bench)
{
    int     i;
    char    **list;

    i = 1;
    while (i < size)
    {
        list = ft_split(args[i], ' ');
        if (!list || !list[0])
            exit_error(a, list);
        take_token(a, list, strategy, bench);
        i++;
    }
}

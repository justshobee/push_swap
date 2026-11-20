/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:48 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:21:52 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int is_start_minus(char *s)
{

    if (s[0] == '-' && s[1] == '-')
        return (1);
    return (0);
}

int check_flag(char *s, int *strategy, int *bench)
{
    if (ft_strncmp(s, "adaptive", ft_strlen("adaptive") + 1) == 0)
        *strategy = ADAPTIVE;
    else if (ft_strncmp(s, "simple", ft_strlen("simple") + 1) == 0)
        *strategy = SIMPLE;
    else if (ft_strncmp(s, "medium", ft_strlen("medium") + 1) == 0)
        *strategy = MEDIUM;
    else if (ft_strncmp(s, "complex", ft_strlen("complex") + 1) == 0)
        *strategy = COMPLEX;
    else if (ft_strncmp(s, "bench", ft_strlen("bench") + 1) == 0)
        *bench = BENCH;
    else
        return (0);
    return (1);
}

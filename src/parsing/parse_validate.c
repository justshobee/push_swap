/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_validate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:21:56 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:22:03 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int is_valid_int(char *s)
{
    int i;

    i = 0;
    if (!s || s[i] == '\0')
        return (0);
    if (s[i] == '-' || s[i] == '+')
        i++;
    if (s[i] == '\0')
        return (0);
    while (s[i])
    {
        if (!ft_isdigit(s[i]))
            return (0);
        i++;
    }
    return (1);
}

int check_overflow(long res, int digit, int sign)
{
    if (sign == 1)
    {
        if (res > (INT_MAX - digit) / 10)
            return (1);
    }
    else
    {
        if (-res < (INT_MIN + digit) / 10)
            return (1);
    }
    return (0);
}

int ft_atoi_safe(char *s, int *out)
{
    long    res;
    int     sign;
    int     i;

    i = 0;
    res = 0;
    sign = 1;
    if (s[i] == '-' || s[i] == '+')
    {
        if (s[i] == '-')
            sign = -sign;
        i++;
    }
    while (ft_isdigit(s[i]))
    {
        if (check_overflow(res, s[i] - '0', sign))
            return (1);
        res = res * 10 + (s[i++] - '0');
    }
    *out = res * sign;
    return (0);
}

int has_duplicates(t_stack *s)
{
    t_node  *curr;
    t_node  *next;

    curr = s->head;
    while (curr)
    {
        next = curr->next;
        while (next)
        {
            if (curr->data == next->data)
                return (1);
            next = next->next;
        }
        curr = curr->next;
    }
    return (0);
}

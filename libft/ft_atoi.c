/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 18:48:35 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/28 10:32:32 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_ispace(int c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

static int	skip_whitespace(const char *s)
{
	int	i;

	i = 0;
	while (ft_ispace(s[i]))
		i++;
	return (i);
}

int	ft_atoi(const char *s)
{
	int		res;
	int		sign;
	int		i;

	if (!s)
		return (0);
	res = 0;
	sign = 1;
	i = skip_whitespace(s);
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i++] == '-')
			sign = -sign;
	}
	while (ft_isdigit(s[i]))
	{
		if (res > INT_MAX / 10 || (res == INT_MAX / 10 && s[i] - '0' > 7))
		{
			if (sign == -1)
				return (INT_MIN);
			return (INT_MAX);
		}
		res = res * 10 + (s[i++] - '0');
	}
	return (res * sign);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ftoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 18:12:53 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/25 22:45:49 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static double	ft_round(double num, int precision)
{
	double	r;

	r = 0.5;
	while (precision--)
		r /= 10;
	return (num + r);
}

static void	ft_ftoa_helper(char *d, char *s, double num, int precision)
{
	size_t	slen;
	int		digit;

	slen = ft_strlen(s);
	ft_strlcpy(d, s, slen + 1);
	if (precision > 0)
		d[slen++] = '.';
	while (precision--)
	{
		num *= 10;
		digit = (int)num;
		d[slen++] = '0' + digit;
		num -= digit;
	}
}

char	*ft_ftoa(double num, int precision)
{
	char	*s;
	char	*ss;
	int		temp;
	int		neg;

	neg = (num < 0);
	if (neg)
		num = -num;
	if (precision < 0 || precision > 6)
		precision = 6;
	num = ft_round(num, precision);
	temp = num;
	s = ft_itoa(temp);
	if (!s)
		return (NULL);
	ss = ft_calloc(ft_strlen(s) + precision + neg + 2, sizeof(char));
	if (!ss)
		return (free(s), NULL);
	if (neg)
		ss[0] = '-';
	ft_ftoa_helper(ss + neg, s, num - temp, precision);
	free(s);
	return (ss);
}

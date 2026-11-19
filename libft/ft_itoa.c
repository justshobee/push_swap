/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 19:00:08 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/05 18:49:23 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static unsigned int	ft_fars(int n, char *s)
{
	unsigned int	size;
	unsigned int	i;
	int				sign;
	int				atleast;

	size = 1;
	sign = 1;
	atleast = 1;
	i = 0;
	if (n < 0)
	{
		size++;
		sign = -1;
	}
	while (n || atleast)
	{
		s[i] = '0' + ((n % 10) * sign);
		n /= 10;
		atleast = 0;
		size++;
		i++;
	}
	return (size);
}

char	*ft_itoa(int n)
{
	unsigned int	size;
	unsigned int	i;
	char			buff[11];
	char			*p;

	i = 0;
	size = ft_fars(n, buff);
	p = malloc(sizeof(char) * size);
	if (!p)
		return (NULL);
	if (n < 0)
	{
		p[i++] = '-';
		size--;
	}
	size--;
	while (size)
	{
		p[i++] = buff[size - 1];
		size--;
	}
	p[i] = '\0';
	return (p);
}

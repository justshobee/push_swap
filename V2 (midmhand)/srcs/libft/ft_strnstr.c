/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 11:03:25 by midmhand          #+#    #+#             */
/*   Updated: 2026/10/15 11:56:09 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = 0;
	k = 0;
	if (!little[0])
		return ((char *)big);
	while (i < len && big[i])
	{
		j = i;
		while (big[j] == little[k] && little[k] && i + k < len)
		{
			j++;
			k++;
		}
		if (!little[k])
			return ((char *)big + i);
		k = 0;
		i++;
	}
	return (NULL);
}

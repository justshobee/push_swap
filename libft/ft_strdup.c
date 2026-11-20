/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 11:26:19 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/18 11:43:45 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*d;
	int		size;

	if (!s)
		return (NULL);
	d = NULL;
	size = ft_strlen(s);
	d = malloc(sizeof(char) * (size + 1));
	if (!d)
		return (NULL);
	ft_memcpy(d, s, size + 1);
	return (d);
}

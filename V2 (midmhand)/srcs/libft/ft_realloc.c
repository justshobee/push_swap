/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:26:04 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/24 10:35:12 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_realloc(void **src, size_t old_size, size_t new_size)
{
	void	*p;

	if (old_size > SIZE_MAX - new_size)
		return (0);
	p = ft_calloc(old_size + new_size, sizeof(char));
	if (!p)
		return (0);
	p = ft_memcpy(p, *src, old_size);
	free(*src);
	*src = p;
	return (1);
}

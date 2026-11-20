/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 12:10:10 by mochoubi          #+#    #+#             */
/*   Updated: 2026/10/26 12:27:07 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t n, size_t size)
{
	void	*add;

	if (n == 0 || size == 0)
		return (malloc(1));
	if (n > SIZE_MAX / size)
		return (NULL);
	add = malloc(size * n);
	if (!add)
		return (NULL);
	ft_memset(add, 0, n * size);
	return (add);
}

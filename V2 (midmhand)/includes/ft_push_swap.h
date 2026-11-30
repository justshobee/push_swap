/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_swap.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 19:29:46 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/26 21:10:39 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSH_SWAP_H
# define FT_PUSH_SWAP_H

# include "ft_parsing.h"

typedef struct s_sortopt
{
	int		bench;
	int		srt_type;
	double	disorder;
}	t_sortopt;

void	ft_bechmark(t_op *op, double disorder, int srt_type);
void	ft_route(t_stack *a, t_stack *b, t_sortopt *arg);

#endif

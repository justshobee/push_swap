/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_sort.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:11:08 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/22 15:57:08 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSH_SORT_H
# define FT_PUSH_SORT_H

# include "ft_pushoperation.h"
# include "ft_math.h"

// push sort helper
t_op	*ft_op_init(void);
int		ft_is_sorted(t_stack *st);
void	ft_assign_index(t_stack *st);

// push chunk sort herlper
void	ft_pull_back(t_stack *a, t_stack *b, t_op *op);

// sort alogs
t_op	*ft_push_selection_sort(t_stack *a, t_stack *b);
t_op	*ft_push_chunk_sort(t_stack *a, t_stack *b);
t_op	*ft_push_radix_sort(t_stack *a, t_stack *b);

#endif

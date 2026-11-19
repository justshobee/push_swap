/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_sort.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:11:08 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:20:49 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSH_SORT_H
# define FT_PUSH_SORT_H

# include "ft_pushoperation.h"

// push sort helper
t_op	*ft_op_init(void);
int		ft_is_sorted(t_stack *st);

// bubble sort
t_op	*ft_push_selection_sort(t_stack *a, t_stack *b);

#endif

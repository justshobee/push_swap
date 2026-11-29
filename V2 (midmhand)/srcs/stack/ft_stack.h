/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stack.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:21:18 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:41:16 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_STACK_H
# define FT_STACK_H

# include "ft_intnode.h"

typedef struct s_stack
{
	t_intnode	*head;
	t_intnode	*tail;
	int			size;
}	t_stack;

t_stack		*ft_create_stack(void);
void		ft_push_front(t_stack *s, t_intnode *node);
void		ft_push_back(t_stack *s, t_intnode *node);
t_intnode	*ft_pop_front(t_stack *s);
t_intnode	*ft_pop_back(t_stack *s);
void		ft_free_stack(t_stack *s);

#endif

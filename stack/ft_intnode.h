/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_intnode.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: midmhand <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:50:25 by midmhand          #+#    #+#             */
/*   Updated: 2026/11/19 15:39:10 by midmhand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_INTNODE_H
# define FT_INTNODE_H

# include "libft.h"

typedef struct s_intnode
{
	struct s_intnode	*next;
	struct s_intnode	*prev;
	int					num;
}	t_intnode;

t_intnode	*create_intnode(int val);
int			ft_free_intnode(t_intnode *p);

#endif

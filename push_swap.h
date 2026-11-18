/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 13:49:27 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/16 13:49:29 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H


#include "ft_printf.h"
#include "libft.h"
#include <limits.h>
#include <stdio.h>

# define ADAPTIVE   0
# define SIMPLE     1
# define MEDIUM     2
# define COMPLEX    3
# define BENCH    	42



//double linked list
typedef struct s_node
{
	int             data;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

// stack
typedef struct s_stack
{
	t_node	*head;
	t_node	*tail;
	int		size;
} t_stack;

//state of all operation
typedef struct s_state
{
	//swap
	int sa, sb, ss;
	//push
	int	pa, pb;
	//rotate
	int	ra, rb, rr;
	//reverse
	int	rra, rrb, rrr;
	//total op
	int	total;
} t_state;


//the main context of evrything
// typedef struct s_ctx
// {
// 	//both stack
// 	//state
// 	//strategy
// 	//benchmark
// 	//disorder for bench
// 	//both size of stack
// } t_ctx ;

// typedef enum e_strategy
// {
// 	//normal = adaptive
// 	//simple
// 	//meduim
// 	//complex
// } t_strategy ;


#endif
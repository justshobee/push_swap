/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mochoubi <mochoubi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 08:22:56 by mochoubi          #+#    #+#             */
/*   Updated: 2026/11/20 08:23:08 by mochoubi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
//just for testing and check what we get in the end
void    print_test(t_stack *a, int strategy, int bench)
{
    t_node  *ptr;
    double  disorder;

    if (!a->head)
    {
            ft_printf("The stack is empty!!\n");
            return ;
    }
    ptr = a->head;
    ft_printf("------------stack------------\n");
    while (ptr)
    {
        ft_printf("data = %d | index = %d\n", ptr->data, ptr->index);
        ptr = ptr->next;
    }
    ft_printf("------------stack------------\n");
    disorder = compute_disorder(a);
    printf("Discorder (%.2f) ==> %d%%\n", disorder, (int)(disorder * 100));
    if (strategy == 0)
        ft_printf("strategy ==> ADAPTIVE\n");
    else if (strategy == 1)
        ft_printf("strategy ==> SIMPLE\n");
    else if (strategy == 2)
        ft_printf("strategy ==> MEDIUM\n");
    else if (strategy == 3)
        ft_printf("strategy ==> COMPLEX\n");
    else
        ft_printf("strategy ==> none\n");
    if (bench)
        ft_printf("benchmark mode ==> true\n");
    else
        ft_printf("benchmark mode ==> false\n");
}

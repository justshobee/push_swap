#include "push_swap.h"


// lstnew
// ft_lstadd_front
// ft_lstsize
// ft_lstlast
// ft_lstadd_back
// ft_lstdelone
// ft_lstclear

t_node	*ft_node_new(int data)
{
	t_node	*tmp;

	tmp = NULL;
	tmp = malloc(sizeof(t_node));
	if (!tmp)
		return (NULL);
	tmp->data = data;
	tmp->next = NULL;
	tmp->prev = NULL;
	return (tmp);
}

void	ft_stack_add_front(t_stack *s, t_node *newlst)
{

    if (s->head == NULL)
    {
        s->head = newlst;
        s->tail = newlst;
        s->size++;
        return ;
    }
    newlst->prev = s->tail;
    s->tail->next = newlst;
    s->tail = newlst;
    s->size++;
}

void	ft_stack_delone(t_stack *s)
{
    t_node  *next;

    if (!s->head)
        return ;
    next = s->head->next;
    free(s->head);
    if (next)
        next->prev = NULL;
    s->head = next;
    s->size--;
}

void	ft_stack_clear(t_stack *s)
{
    while (s->head)
        ft_stack_delone(s);
}


void    print_stack(t_stack s)
{
    if (!s.head)
    {
        ft_printf("The stack is empty!!\n");
        return ;
    }
    while (s.head)
    {
        ft_printf("|%p | %d | %p\n", s.head->prev, s.head->data, s.head->next);
        s.head = s.head->next;
    }

}
int main(int size, char **str)
{
    t_stack a;

    if (size < 2)
        return (0);
    int i = 1;
    while (i < size)
    {
        ft_stack_add_front(&a, ft_node_new(ft_atoi(str[i])));
        i++;
    }
    print_stack(a);
    ft_stack_clear(&a);
}
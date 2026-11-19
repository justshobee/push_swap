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
    tmp->index = 0;
	return (tmp);
}

void	ft_stack_add_back(t_stack *s, t_node *newlst)
{

    if (!s->head)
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

void	ft_stack_add_front(t_stack *s, t_node *newlst)
{
    if (!s->head)
    {
        s->head = newlst;
        s->tail = newlst;
        s->size++;
        return ;
    }
    s->head->prev = newlst;
    newlst->next = s->head;
    s->head = newlst;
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
    else
        s->tail = NULL;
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

void    swap(t_stack *s)
{
    t_node  *a;
    t_node  *b;
    t_node  *next;

    if (s->size < 2)
        return ;    
    a = s->head;
    b = a->next;
    a->prev = a->next;
    b->prev = NULL;
    next = b->next;
    if (next != NULL)
        next->prev = a;
    a->next = next;
    b->next = a;
    s->head = b;
    if (s->size == 2)
        s->tail = s->head->next;
}

void    push(t_stack *src, t_stack *dst)
{
    t_node  *tmp;

    if (!src->head)
        return ;
    tmp = src->head;
    if (tmp->next != NULL)
        tmp->next->prev = NULL;
    if (tmp->next == NULL)
        src->tail = NULL;
    src->head = tmp->next;
    src->size--;
    tmp->next = NULL;
    ft_stack_add_front(dst, tmp);
}

void    rotate(t_stack *s)
{
    t_node  *tmp;

    if (s->size < 2)
        return ;
    tmp = s->head;
    if (tmp->next != NULL)
        tmp->next->prev = NULL;
    s->head = tmp->next;
    tmp->next = NULL;
    tmp->prev = s->tail;
    s->tail->next = tmp;
    s->tail = tmp;
}

void    reverse_rotate(t_stack *s)
{
    t_node  *tmp;

    if (s->size < 2)
        return ;
    tmp = s->tail;
    s->tail = s->tail->prev;
    s->tail->next = NULL;
    tmp->prev = NULL;
    s->size--;
    ft_stack_add_front(s, tmp);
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
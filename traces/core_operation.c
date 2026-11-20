#include "push_swap.h"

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

// the main function of operation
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

// swap
void    sa(t_stack *s, t_state *state)
{
    swap(s);
    state->sa++;
    ft_printf("sa\n");
}

void    sb(t_stack *s, t_state *state)
{
    swap(s);
    state->sb++;
    ft_printf("sb\n");
}

void    ss(t_stack *a, t_stack *b, t_state *state)
{
    swap(a);
    swap(b);
    state->ss++;
    ft_printf("ss\n");
}

//push
void    pa(t_stack *a, t_stack *b, t_state *state)
{
    push(a, b);
    state->pa++;
    ft_printf("pa\n");
}

void    pb(t_stack *b, t_stack *a, t_state *state)
{
    push(b, a);
    state->pb++;
    ft_printf("pb\n");
}

//rotate
void    ra(t_stack *s, t_state *state)
{
    rotate(s);
    state->ra++;
    ft_printf("ra\n");
}

void    rb(t_stack *s, t_state *state)
{
    rotate(s);
    state->rb++;
    ft_printf("rb\n");
}

void    ss(t_stack *a, t_stack *b, t_state *state)
{
    rotate(a);
    rotate(b);
    state->rr++;
    ft_printf("ss\n");
}

//reverse rotate
void    rra(t_stack *s, t_state *state)
{
    reverse_rotate(s);
    state->rra++;
    ft_printf("rra\n");
}

void    rrb(t_stack *s, t_state *state)
{
    reverse_rotate(s);
    state->rrb++;
    ft_printf("rrb\n");
}

void    rrr(t_stack *a, t_stack *b, t_state *state)
{
    reverse_rotate(a);
    reverse_rotate(b);
    state->rrr++;
    ft_printf("rrr\n");
}
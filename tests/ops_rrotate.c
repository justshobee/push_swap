// Reverse rotate (bottom goes to top) rra, rrb, rrr => O(n)
void    reverse_rotate(node **stack)
{
    node    *ptr;
    node    *tmp;

    if (!stack || !*stack)
        exit(1);
    if ((*stack)->next == NULL) 
        return ;
    tmp = *stack;
    while (tmp->next->next)
        tmp = tmp->next;
    ptr = tmp->next;
    tmp->next = NULL;
    ptr->next = *stack;
    *stack = ptr;

}
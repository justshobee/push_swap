// Rotate top goes to bottom  (ra, rb, rr) => O(n)
void    rotate(node **stack)
{
    node    *ptr;
    node    *tmp;

    if (!stack || !*stack)
        exit(1);
    if ((*stack)->next == NULL)
        return ;
    ptr = *stack;
    *stack = (*stack)->next;
    tmp = *stack;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = ptr;
    ptr->next = NULL;
}
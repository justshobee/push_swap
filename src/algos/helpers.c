#include "push_swap.h"

int	find_pos(t_stack *a, int index)
{
	t_node	*tmp;
	int		pos;

	tmp = a->head;
	pos = 1;
	while (tmp)
	{
		if (tmp->index == index)
			return (pos);
		pos++;
		tmp = tmp->next;
	}
	return (pos);
}

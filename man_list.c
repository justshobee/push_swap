

void	ft_lstadd_front(t_list **lst, t_list *newlst)
{
	if (!newlst)
		return ;
	if (!lst)
		return ;
	newlst->next = *lst;
	*lst = newlst;
}

void	ft_lstadd_back(t_list **lst, t_list *newlst)
{
	t_list	*tmp;

	if (!newlst || !lst)
		return ;
	if (*lst == NULL)
	{
		*lst = newlst;
		return ;
	}
	tmp = *lst;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = newlst;
}

int	ft_lstsize(t_list *lst)
{
	int		count;

	if (!lst)
		return (0);
	count = 0;
	while (lst)
	{
		lst = lst->next;
		count++;
	}
	return (count);
}

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

void	ft_lstdelone(t_list *lst)
{
	if (!lst)
		return ;
	free(lst);
}

void	ft_lstclear(t_list	**lst)
{
	t_list	*next;
	t_list	*tmp;

	if (!lst || !del)
		return ;
	tmp = *lst;
	while (tmp)
	{
		next = tmp->next;
		ft_lstdelone(tmp);
		tmp = next;
	}
	*lst = NULL;
}

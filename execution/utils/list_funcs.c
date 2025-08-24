/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_funcs.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 14:58:22 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/05 18:12:38 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*p;

	p = ft_malloc(sizeof(t_list));
	if (p)
	{
		p->content = content;
		p->next = NULL;
	}
	return (p);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*p;

	if (!lst || !new)
		return ;
	if (!(*lst))
		*lst = new;
	else
	{
		p = *lst;
		while (p->next)
			p = p->next;
		p->next = new;
	}
}

size_t	ft_lstsize(t_list *lst)
{
	size_t	size;

	size = 0;
	while (lst)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}

t_env	*my_lstnew(char *key, char *value)
{
	t_env	*p;

	p = malloc(sizeof(t_env));
	if (p)
	{
		p->key = my_strdup(key);
		if (value)
			p->value = my_strdup(value);
		else
			p->value = NULL;
		p->next = NULL;
	}
	return (p);
}

void	my_lstadd_back(t_env **lst, t_env *new)
{
	t_env	*p;

	if (!lst || !new)
		return ;
	if (!(*lst))
		*lst = new;
	else
	{
		p = *lst;
		while (p->next)
			p = p->next;
		p->next = new;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 09:37:08 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/09 12:58:44 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_list	**get_garbage_ptr(void)
{
	static t_list	*head;

	return (&head);
}

static t_list	*lstnew(void *content)
{
	t_list	*p;

	p = malloc(sizeof(t_list));
	if (p)
	{
		p->content = content;
		p->next = NULL;
		return (p);
	}
	free_and_exit("malloc", EXIT_FAILURE);
	return (NULL);
}

void	*ft_malloc(size_t size)
{
	void	*p;
	t_list	*lst;
	t_list	**head;

	head = get_garbage_ptr();
	p = malloc(size);
	if (p)
	{
		lst = lstnew(p);
		if (lst)
		{
			ft_lstadd_back(head, lst);
			return (p);
		}
		free(p);
	}
	free_and_exit("malloc", EXIT_FAILURE);
	return (NULL);
}

void	free_garbage(void)
{
	t_list	*tmp;
	t_list	*head;
	t_list	**ptr;

	ptr = get_garbage_ptr();
	head = *ptr;
	while (head)
	{
		if (head->content)
			free(head->content);
		head->content = NULL;
		tmp = head->next;
		free(head);
		head = tmp;
	}
	*ptr = NULL;
}

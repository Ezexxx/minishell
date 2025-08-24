/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_funcs.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:23:51 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 15:56:35 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_list	**get_args_ptr(void)
{
	static t_list	*args;

	return (&args);
}

static char	**set_args(void)
{
	int			i;
	char		**arr;
	t_list		*head;
	t_tokens	*ptr;

	i = 0;
	head = *get_args_ptr();
	arr = ft_malloc((ft_lstsize(head) + 1) * sizeof(char *));
	while (head)
	{
		ptr = head->content;
		arr[i++] = ptr->value;
		head = head->next;
	}
	arr[i] = NULL;
	return (arr);
}

char	**get_args(t_list *cmd, int flag)
{
	t_cmd		*s_cmd;
	t_list		*head;
	t_tokens	*ptr;

	s_cmd = cmd->content;
	head = s_cmd->words;
	while (head)
	{
		ptr = head->content;
		do_expand(ptr->value, flag, WORD);
		head = head->next;
	}
	return (set_args());
}

t_list	*get_builtin_args(t_list *cmd, int flag)
{
	t_cmd		*s_cmd;
	t_list		*head;
	t_tokens	*ptr;

	s_cmd = cmd->content;
	head = s_cmd->words;
	while (head)
	{
		ptr = head->content;
		do_expand(ptr->value, flag, WORD);
		head = head->next;
	}
	return (*get_args_ptr());
}

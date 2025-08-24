/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:02:20 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/05 18:43:38 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static void	check_keys(t_tokens *token, t_env **list)
{
	t_env	*lst;

	lst = *list;
	while (lst)
	{
		if (ft_strcmp(token->value, lst->key) == 0)
		{
			delete_env_var(list, lst);
			return ;
		}
		lst = lst->next;
	}
}

void	ft_unset(t_list *words, t_env **list)
{
	t_tokens	*token;

	while (words)
	{
		token = words->content;
		check_keys(token, list);
		words = words->next;
	}
}

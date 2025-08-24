/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anlibrin < anlibrin@student.1337.ma>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:27:34 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/05 00:43:04 by anlibrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	free_env(void)
{
	t_env	**head;
	t_env	*tmp;

	head = get_env_ptr();
	while (*head)
	{
		if ((*head)->key)
			free((*head)->key);
		if ((*head)->value)
			free((*head)->value);
		tmp = (*head)->next;
		free(*head);
		*head = tmp;
	}
	*head = NULL;
}

void	free_node(t_env *new)
{
	if (new->key)
		free(new->key);
	if (new->value)
		free(new->value);
	free(new);
}

void	delete_first_node(t_env *lst, t_env **list)
{
	t_env	*tmp;

	tmp = lst->next;
	free_node(lst);
	*list = tmp;
}

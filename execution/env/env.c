/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 09:01:03 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/05 11:04:09 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_env	**get_env_ptr(void)
{
	static t_env	*my_env;

	return (&my_env);
}

void	create_my_env(char **env)
{
	int			i;
	char		*p;
	t_env		*var;

	i = 0;
	while (env[i])
	{
		p = ft_strchr(env[i], '=');
		if (p)
			my_lstadd_back(get_env_ptr(), my_lstnew(
					ft_substr(env[i], 0, p - env[i]), p + 1));
		i++;
	}
	var = ft_getenv("PWD");
	if (var)
	{
		free(var->value);
		var->value = getcwd(NULL, 0);
	}
	else
	{
		p = getcwd(NULL, 0);
		my_lstadd_back(get_env_ptr(), my_lstnew("PWD", p));
		free(p);
	}
}

char	*my_getenv(char *key)
{
	t_env	*head;

	head = *get_env_ptr();
	while (head)
	{
		if (ft_strcmp(head->key, key) == 0)
			return (head->value);
		head = head->next;
	}
	return (NULL);
}

t_env	*ft_getenv(char *key)
{
	t_env	*head;

	head = *get_env_ptr();
	while (head)
	{
		if (ft_strcmp(head->key, key) == 0)
			return (head);
		head = head->next;
	}
	return (NULL);
}

void	delete_env_var(t_env **list, t_env *new)
{
	t_env	*lst;
	t_env	*prev;
	t_env	*safe;

	lst = *list;
	prev = *list;
	safe = NULL;
	if (lst != new && lst->next)
		lst = lst->next;
	else
		return (delete_first_node(lst, list));
	while (lst && lst != new)
	{
		prev = prev->next;
		lst = lst->next;
	}
	if (lst)
	{
		safe = lst->next;
		free_node(lst);
		prev->next = safe;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:12:18 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 08:52:45 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	join_it(char *token, t_env **list, int i)
{
	char	*str;
	char	*ptr;
	t_env	*lst;

	lst = *list;
	i--;
	while (lst)
	{
		if (!ft_strcmp(ft_substr(token, 0, i), lst->key))
		{
			str = ft_strchr(token, '=');
			str++;
			ptr = join_strs(lst->value, str);
			free(lst->value);
			lst->value = ptr;
			return ;
		}
		lst = lst->next;
	}
	str = ft_strchr(token, '=') + 1;
	my_lstadd_back(list, my_lstnew(ft_substr(token, 0, i), str));
}

void	track_egal_no_val(t_list *cmd, t_env **list)
{
	int			i;
	int			flag;
	t_env		*new;
	t_tokens	*token;

	i = 0;
	flag = 0;
	token = cmd->content;
	while (token->value[i] && token->value[i] != '=')
		i++;
	if (ft_strchr(token->value, '+'))
	{
		flag = 1;
		i--;
	}
	new = my_lstnew(ft_substr(token->value, 0, i), "");
	if (!check_existance(new, list, flag))
		my_lstadd_back(list, new);
	else
		free_node(new);
}

void	print_exported(t_env **list)
{
	t_env	*args;

	args = *list;
	while (args)
	{
		printf("declare -x ");
		printf("%s", args->key);
		if (args->value)
		{
			printf("=");
			printf("\"%s\"", args->value);
		}
		printf("\n");
		args = args->next;
	}
}

int	check_existance(t_env *new, t_env **list, int flag)
{
	t_env	*lst;

	lst = *list;
	while (lst)
	{
		if (ft_strcmp(lst->key, new->key) == 0)
		{
			if (flag)
				return (1);
			free(lst->value);
			lst->value = my_strdup(new->value);
			return (1);
		}
		lst = lst->next;
	}
	return (0);
}

char	*join_strs(char const *s1, char const *s2)
{
	char	*p;
	size_t	l1;
	size_t	i;
	size_t	j;
	size_t	len;

	if (!s1 || !s2)
		return (NULL);
	l1 = ft_strlen(s1);
	len = l1 + ft_strlen(s2);
	p = malloc(len + 1);
	if (p)
	{
		i = 0;
		while (i < l1)
		{
			p[i] = s1[i];
			i++;
		}
		j = 0;
		while (i < len)
			p[i++] = s2[j++];
		p[i] = '\0';
	}
	return (p);
}

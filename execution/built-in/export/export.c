/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:06:41 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 17:45:15 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	track_no_value(t_list *cmd, t_env **list)
{
	t_env		*env;
	t_tokens	*token;

	env = *list;
	token = cmd->content;
	while (env)
	{
		if (ft_strcmp(token->value, env->key) == 0)
			return ;
		env = env->next;
	}
	my_lstadd_back(list, my_lstnew(token->value, NULL));
}

void	track_one_egal(t_list *cmd, t_env **list, char *p)
{
	int			i;
	char		*str;
	char		*ptr;
	t_env		*new;
	t_tokens	*token;

	token = cmd->content;
	if (p[1])
	{
		ptr = token->value;
		str = p + 1;
		i = str - ptr - 1;
		ptr = ft_strchr(token->value, '+');
		if (ptr && ptr < str - 1)
			return (join_it(token->value, list, i));
		new = my_lstnew(ft_substr(token->value, 0, i), str);
		if (!check_existance(new, list, 0))
			my_lstadd_back(list, new);
		else
			free_node(new);
	}
	else
		track_egal_no_val(cmd, list);
}

static int	print_err(char *token)
{
	ft_putstr_fd(my_strjoin("minishell: export: `",
			"': not a valid identifier\n", token), 2);
	set_exit_status(EXIT_FAILURE);
	return (0);
}

static int	is_valid(char *token, char *s)
{
	int	i;

	if (!ft_isalpha(token[0]) && token[0] != '_')
	{
		if (token[0] == '-' && token[1])
		{
			s[0] = token[1];
			ft_putstr_fd(my_strjoin("minishell: export: -",
					": invalid option\n", s), 2);
			set_exit_status(EXIT_FAILURE);
			return (0);
		}
		return (print_err(token));
	}
	else
	{
		i = 1;
		while (ft_isalnum(token[i]) || token[i] == '_')
			i++;
		if ((token[i] == '+' && token[i + 1] != '=') || (token[i]
				&& token[i] != '=' && token[i] != '+'))
			return (print_err(token));
	}
	return (1);
}

void	ft_export(t_list *words, t_env **list)
{
	char		*p;
	char		s[2];
	t_tokens	*token;

	if (!words)
		print_exported(list);
	else
	{
		while (words)
		{
			s[1] = '\0';
			token = words->content;
			if (!is_valid(token->value, s))
			{
				words = words->next;
				continue ;
			}
			p = ft_strchr(token->value, '=');
			if (!p)
				track_no_value(words, list);
			else
				track_one_egal(words, list, p);
			words = words->next;
		}
	}
}

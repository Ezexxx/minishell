/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 09:59:04 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/27 12:36:43 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

int	is_operator(char c)
{
	return (c == '<' || c == '>' || c == '|');
}

int	is_redirection(t_token token)
{
	return (token >= 3 && token <= 6);
}

int	get_abs(int x)
{
	if (x < 0)
		x = -x;
	return (x);
}

char	**convert_to_arr(void)
{
	int		i;
	char	**my_env;
	t_env	*env;

	my_env = NULL;
	env = *get_env_ptr();
	my_env = ft_malloc(my_lstsize(env) * sizeof(char *) + sizeof(char *));
	i = 0;
	while (env)
	{
		my_env[i++] = my_strjoin(env->key, env->value, "=");
		env = env->next;
	}
	my_env[i] = NULL;
	return (my_env);
}

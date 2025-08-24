/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:58:47 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/07 20:08:40 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static char	*get_current_pwd(void)
{
	char	*s;
	char	*p;

	s = getcwd(NULL, 0);
	if (!s)
		perror("cd: error retrieving current directory: getcwd");
	p = ft_strdup(s);
	free(s);
	return (p);
}

static void	update_pwd_vars(t_env **env)
{
	t_env	*var;
	t_env	*old_pwd;

	var = ft_getenv("PWD");
	if (var)
	{
		old_pwd = ft_getenv("OLDPWD");
		if (old_pwd)
			delete_env_var(env, old_pwd);
		free(var->key);
		var->key = my_strdup("OLDPWD");
	}
	else
	{
		old_pwd = ft_getenv("OLDPWD");
		if (old_pwd)
		{
			free(old_pwd->value);
			old_pwd->value = NULL;
		}
	}
	my_lstadd_back(env, my_lstnew("PWD", get_current_pwd()));
}

static void	cd_to_path(char *path, t_env **list)
{
	if (chdir(path))
	{
		perror(ft_strjoin("minishell: cd: ", path));
		set_exit_status(EXIT_FAILURE);
	}
	else
		update_pwd_vars(list);
}

static void	print_err(char *s)
{
	ft_putendl_fd(s, 2);
	set_exit_status(EXIT_FAILURE);
}

void	ft_cd(t_list *words, t_env **list)
{
	size_t		size;
	t_tokens	*token;
	char		*var;

	size = ft_lstsize(words);
	if (size == 1)
	{
		var = my_getenv("HOME");
		if (!var)
			print_err("minishell: cd: HOME not set");
		else
			cd_to_path(var, list);
	}
	else if (size > 2)
		print_err("cd: too many arguments");
	else
	{
		token = words->next->content;
		cd_to_path(token->value, list);
	}
}

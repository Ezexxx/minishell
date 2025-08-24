/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built-in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 15:33:47 by anlibrin          #+#    #+#             */
/*   Updated: 2025/08/13 17:33:23 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_is_builtin(t_list *cmd, int *flag)
{
	t_cmd		*s_cmd;
	t_list		*head;
	t_tokens	*token;

	s_cmd = cmd->content;
	head = s_cmd->words;
	if (head)
	{
		token = head->content;
		if (!ft_strcmp(token->value, "export"))
		{
			*flag = 2;
			return (1);
		}
		else if ((!ft_strcmp(token->value, "env") && !head->next)
			|| !ft_strcmp(token->value, "echo")
			|| !ft_strcmp(token->value, "cd")
			|| !ft_strcmp(token->value, "pwd")
			|| !ft_strcmp(token->value, "unset")
			|| !ft_strcmp(token->value, "exit"))
			return (1);
	}
	return (0);
}

static void	do_exec(t_list *words, int flag)
{
	t_tokens	*token;

	if (words)
	{
		token = words->content;
		if (!ft_strcmp(token->value, "exit"))
			ft_exit(words->next, flag);
		else
			set_exit_status(0);
		if (!ft_strcmp(token->value, "echo"))
			ft_echo(words);
		else if (!ft_strcmp(token->value, "cd"))
			ft_cd(words, get_env_ptr());
		else if (!ft_strcmp(token->value, "pwd"))
			ft_pwd();
		else if (!ft_strcmp(token->value, "export"))
			ft_export(words->next, get_env_ptr());
		else if (!ft_strcmp(token->value, "env"))
			ft_env(get_env_ptr());
		else if (!ft_strcmp(token->value, "unset"))
			ft_unset(words->next, get_env_ptr());
	}
}

void	exec_built_in(int args_flag, t_list *cmd, int do_fork, int flag)
{
	pid_t	pid;

	if (do_fork)
	{
		pid = fork();
		if (pid == ERROR)
			return (handle_exit_status("fork", EXIT_FAILURE));
		else if (pid == 0)
		{
			if (handle_redirections(cmd))
				free_and_exit(NULL, EXIT_FAILURE);
			do_exec(get_builtin_args(cmd, args_flag), 0);
			free_and_exit(NULL, EXIT_SUCCESS);
		}
		wait_child(pid);
	}
	else
	{
		if (!handle_redirections(cmd))
			do_exec(get_builtin_args(cmd, args_flag), flag);
	}
}

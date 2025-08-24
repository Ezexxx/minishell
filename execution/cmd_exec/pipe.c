/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:08:54 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 20:54:19 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	create_new_pipe(int *pipedes)
{
	if (pipe(pipedes) == ERROR)
		return (handle_failure("pipe", EXIT_FAILURE));
	if (dup2(pipedes[1], STDOUT_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	close(pipedes[1]);
	return (EXIT_SUCCESS);
}

static void	do_exec(t_list *cmd, char **env)
{
	int			flag;
	char		**args;
	t_cmd		*s_cmd;

	flag = 0;
	s_cmd = cmd->content;
	if (!s_cmd->words)
		return ;
	if (check_is_builtin(cmd, &flag))
		exec_built_in(flag, cmd, 0, 0);
	else
	{
		args = get_args(cmd, 0);
		if (args && args[0])
			do_execute(args, env);
	}
}

static void	close_fd(void)
{
	close(get_fds()[0]);
	close(get_fds()[1]);
}

void	create_child(t_list *cmd, char **env, int *pipedes)
{
	pid_t	pid;
	void	*old;

	pid = fork();
	if (pid == ERROR)
		return (handle_exit_status("fork", EXIT_FAILURE));
	else if (pid == 0)
	{
		old = save_old_handler(0, NULL, SIGINT);
		signal(SIGINT, old);
		old = save_old_handler(0, NULL, SIGQUIT);
		signal(SIGQUIT, old);
		close(pipedes[0]);
		if (handle_redirections(cmd))
			free_and_exit(NULL, EXIT_FAILURE);
		close_fd();
		do_exec(cmd, env);
		free_and_exit(NULL, EXIT_SUCCESS);
	}
	if (dup2(pipedes[0], STDIN_FILENO) == ERROR)
		return (handle_exit_status("dup2", EXIT_FAILURE));
	close(pipedes[0]);
}

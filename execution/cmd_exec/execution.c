/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:54:16 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 20:03:59 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	search_in_path(char **args, char **env, char *env_path)
{
	int			denied;
	char		*token;
	char		**path;
	char		*p_name;
	struct stat	st;

	denied = 0;
	path = ft_split(env_path, ":");
	while (*path)
	{
		p_name = my_strjoin(*path++, args[0], "/");
		if (stat(p_name, &st) == 0 && S_ISDIR(st.st_mode))
			continue ;
		if (!denied && !access(p_name, F_OK) && access(p_name, X_OK))
		{
			token = p_name;
			denied = 1;
		}
		execve(p_name, args, env);
	}
	if (denied)
		print_error(my_strjoin("minishell: ",
				": Permission denied\n", token), 126);
	print_error(ft_strjoin(args[0], ": command not found\n"), 127);
}

void	do_execute(char **args, char **env)
{
	char		*p;
	struct stat	st;

	p = my_getenv("PATH");
	if (*args && (ft_strchr(*args, '/') || !p || *p == '\0'))
	{
		if (stat(*args, &st) == 0 && S_ISDIR(st.st_mode))
		{
			ft_putstr_fd(my_strjoin("minishell: ", ": Is a directory\n",
					*args), 2);
			free_and_exit(NULL, 126);
		}
		execve(*args, args, env);
		if (errno == ENOENT)
			free_and_exit(ft_strjoin("minishell ", *args), 127);
		free_and_exit(ft_strjoin("minishell ", *args), 126);
	}
	search_in_path(args, env, p);
}

int	handle_redirections(t_list *cmd)
{
	t_cmd		*s_cmd;
	t_list		*head;
	t_tokens	*ptr;
	t_list		**h;

	s_cmd = cmd->content;
	head = s_cmd->redir;
	h = get_args_ptr();
	while (head)
	{
		ptr = head->content;
		if (check_redir_type(ptr->type, ptr->value))
			return (EXIT_FAILURE);
		*h = NULL;
		head = head->next;
	}
	return (EXIT_SUCCESS);
}

void	wait_child(pid_t pid)
{
	int	stat;

	if (waitpid(pid, &stat, 0) == ERROR)
		return (handle_exit_status("waitpid", EXIT_FAILURE));
	else if (WIFEXITED(stat))
		return (set_exit_status(WEXITSTATUS(stat)));
	if (WIFSIGNALED(stat))
	{
		set_exit_status(128 + WTERMSIG(stat));
		if (WTERMSIG(stat) >= 1 && WTERMSIG(stat) <= 18)
			save_exit_status(WTERMSIG(stat), 1);
	}
}

void	execute_simple_cmd(char **env, t_list *cmd)
{
	pid_t	pid;
	char	**args;

	pid = fork();
	if (pid == ERROR)
		return (handle_exit_status("fork", EXIT_FAILURE));
	else if (pid == 0)
	{
		signal(SIGINT, save_old_handler(0, NULL, SIGINT));
		signal(SIGQUIT, save_old_handler(0, NULL, SIGQUIT));
		close(get_fds()[0]);
		close(get_fds()[1]);
		if (handle_redirections(cmd))
			free_and_exit(NULL, EXIT_FAILURE);
		args = get_args(cmd, 0);
		if (args && args[0])
			do_execute(args, env);
		free_and_exit(NULL, EXIT_SUCCESS);
	}
	wait_child(pid);
}

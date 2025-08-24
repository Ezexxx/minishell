/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:02:17 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 17:13:32 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	do_exit(void)
{
	ft_putstr_fd("exit\n", 2);
	free_garbage();
	free_env();
	close_fds();
	exit(*get_exit_status());
}

static void	execute_cmd(t_list *cmd, char **env)
{
	int	stat;
	int	flag;
	int	pipeline;
	int	pipedes[2];

	flag = 0;
	pipeline = 0;
	while (cmd->next)
	{
		pipeline = 1;
		if (create_new_pipe(pipedes))
			return (set_exit_status(EXIT_FAILURE));
		create_child(cmd, env, pipedes);
		cmd = cmd->next->next;
	}
	if (pipeline && dup2(get_fds()[1], STDOUT_FILENO) == ERROR)
		return (handle_exit_status("dup2", EXIT_FAILURE));
	if (check_is_builtin(cmd, &flag))
		exec_built_in(flag, cmd, pipeline, !pipeline);
	else
		execute_simple_cmd(env, cmd);
	restore_io_fds(get_fds());
	while (wait(&stat) != ERROR)
		;
	get_signal_msg(save_exit_status(0, 0));
}

static void	get_line(t_list **tokens, t_list **cmd)
{
	int		r;
	char	*line;

	*cmd = NULL;
	*tokens = NULL;
	signal(SIGINT, sig_handler);
	rl_outstream = stderr;
	line = readline("minishell$> ");
	signal(SIGINT, SIG_IGN);
	if (line)
	{
		if (*line)
			add_history(line);
		if (!lexer(line, tokens))
		{
			r = command(tokens, cmd);
			if (r > 0)
				show_err(r);
			else if (!r && *cmd)
				execute_cmd(*cmd, convert_to_arr());
		}
		free(line);
	}
	else
		do_exit();
}

int	main(int ac, char **av, char **env)
{
	t_list	*cmd;
	t_list	**head;
	t_list	*tokens;

	(void)ac;
	(void)av;
	if (!isatty(STDIN_FILENO) || !isatty(STDERR_FILENO))
		exit(EXIT_FAILURE);
	save_old_handler(1, signal(SIGQUIT, SIG_IGN), SIGQUIT);
	save_old_handler(1, signal(SIGINT, sig_handler), SIGINT);
	create_my_env(env);
	save_io_fds(get_fds());
	while (1)
	{
		get_line(&tokens, &cmd);
		free_garbage();
		head = get_args_ptr();
		*head = NULL;
	}
}

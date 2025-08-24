/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handlers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 08:51:57 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/02 22:32:44 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	here_doc_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	close(save_fd(0, 0));
	close_fds();
	free_garbage();
	free_env();
	exit(130);
}

void	sig_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 1);
	rl_redisplay();
	set_exit_status(130);
}

void	get_signal_msg(int signal)
{
	static const char	*signal_messages[18] = {
		"Hangup",
		"",
		"Quit (core dumped)",
		"Illegal instruction (core dumped)",
		"Trace/breakpoint trap (core dumped)",
		"Aborted (core dumped)",
		"Bus error (core dumped)",
		"Floating point exception (core dumped)",
		"Killed",
		"User defined signal 1",
		"Segmentation fault (core dumped)",
		"User defined signal 2",
		"Broken pipe",
		"Alarm clock",
		"Terminated",
		"Stack fault",
		"Child stopped or terminated",
		"Continued",
	};

	if (signal)
		return (printf("%s\n", signal_messages[signal - 1]),
			(void)save_exit_status(0, 1));
}

void	*save_old_handler(int flag, void *old_handler, int signal)
{
	static void	*old_sigint;
	static void	*old_sigquit;

	if (!flag)
	{
		if (signal == SIGINT)
			return (old_sigint);
		return (old_sigquit);
	}
	if (signal == SIGINT)
		old_sigint = old_handler;
	else
		old_sigquit = old_handler;
	return (NULL);
}

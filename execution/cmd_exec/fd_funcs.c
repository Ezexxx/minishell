/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_funcs.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:09:52 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/27 12:47:48 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	save_fd(int fd, int flag)
{
	static int	my_fd;

	if (flag)
		my_fd = fd;
	return (my_fd);
}

int	*get_fds(void)
{
	static int	io_fds[2];

	return (io_fds);
}

int	save_io_fds(int *io_fds)
{
	io_fds[0] = dup(STDIN_FILENO);
	if (io_fds[0] == ERROR)
		return (handle_failure("dup", EXIT_FAILURE));
	io_fds[1] = dup(STDOUT_FILENO);
	if (io_fds[1] == ERROR)
		return (handle_failure("dup", EXIT_FAILURE));
	return (EXIT_SUCCESS);
}

int	restore_io_fds(int *io_fds)
{
	if (dup2(io_fds[0], STDIN_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	if (dup2(io_fds[1], STDOUT_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	return (EXIT_SUCCESS);
}

void	close_fds(void)
{
	close(get_fds()[0]);
	close(get_fds()[1]);
	close(0);
	close(1);
}

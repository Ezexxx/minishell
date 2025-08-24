/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 18:46:29 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/31 21:04:24 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	*get_exit_status(void)
{
	static int	exit_status;

	return (&exit_status);
}

void	set_exit_status(int value)
{
	int	*ptr;

	ptr = get_exit_status();
	*ptr = value;
}

void	handle_exit_status(char *s, int exit_status)
{
	perror(s);
	set_exit_status(exit_status);
}

int	save_exit_status(int fd, int flag)
{
	static int	my_fd;

	if (flag)
		my_fd = fd;
	return (my_fd);
}

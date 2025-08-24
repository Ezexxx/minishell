/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   failure_handlers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 09:07:39 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/02 17:14:43 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	handle_failure(char *s, int exit_status)
{
	perror(s);
	set_exit_status(exit_status);
	return (exit_status);
}

char	*handle_here_doc_fail(char *s, int exit_status)
{
	if (s)
		perror(s);
	set_exit_status(exit_status);
	return (NULL);
}

void	print_error(char *s, int exit_status)
{
	ft_putstr_fd(s, 2);
	free_and_exit(NULL, exit_status);
}

void	free_and_exit(char *s, int exit_status)
{
	if (s)
		perror(s);
	close_fds();
	free_garbage();
	free_env();
	exit(exit_status);
}

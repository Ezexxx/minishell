/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_funcs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 16:00:41 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 17:06:21 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	redirect_input(char *file)
{
	int	fd;

	fd = open(file, O_RDONLY, 0444);
	if (fd == ERROR)
		return (handle_failure(ft_strjoin("minishell: ", file), EXIT_FAILURE));
	if (dup2(fd, STDIN_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	close(fd);
	return (EXIT_SUCCESS);
}

static int	redirect_output(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == ERROR)
		return (handle_failure(ft_strjoin("minishell: ", file), EXIT_FAILURE));
	if (dup2(fd, STDOUT_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	close(fd);
	return (EXIT_SUCCESS);
}

static int	append_to_file(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == ERROR)
		return (handle_failure(ft_strjoin("minishell: ", file), EXIT_FAILURE));
	if (dup2(fd, STDOUT_FILENO) == ERROR)
		return (handle_failure("dup2", EXIT_FAILURE));
	close(fd);
	return (EXIT_SUCCESS);
}

static char	*check_ambiguous(char *value)
{
	size_t		size;
	char		*err_msg;
	t_list		*head;
	t_tokens	*token;

	do_expand(value, 0, 0);
	head = *get_args_ptr();
	size = ft_lstsize(head);
	if (size == 0 || size > 1)
	{
		err_msg = ": ambiguous redirect\n";
		ft_putstr_fd(my_strjoin("minishell: ", err_msg, value), 2);
		set_exit_status(EXIT_FAILURE);
		return (NULL);
	}
	token = head->content;
	return (token->value);
}

int	check_redir_type(t_token type, char *value)
{
	char	*file;

	if (type != HERE_DOC)
	{
		file = check_ambiguous(value);
		if (!file)
			return (EXIT_FAILURE);
	}
	else if (redirect_input(value))
		return (EXIT_FAILURE);
	if (type == IN_R && redirect_input(file))
		return (EXIT_FAILURE);
	else if (type == OUT_R && redirect_output(file))
		return (EXIT_FAILURE);
	else if (type == APPEND && append_to_file(file))
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

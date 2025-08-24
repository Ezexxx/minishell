/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 08:55:02 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 11:42:42 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*expand_and_write_to_file(char *delimiter, int fd)
{
	int		expand;
	char	*line;
	char	*expanded_line;

	expand = 0;
	if (ft_strchr(delimiter, '\'') || ft_strchr(delimiter, '"'))
		delimiter = remove_here_doc_qoutes(delimiter);
	else
		expand = 1;
	line = readline("> ");
	while (line && ft_strcmp(line, delimiter))
	{
		if (expand)
		{
			expanded_line = *do_expand(line, 1, HERE_DOC);
			write(fd, expanded_line, ft_strlen(expanded_line));
		}
		else
			write(fd, line, ft_strlen(line));
		free(line);
		write(fd, "\n", 1);
		line = readline("> ");
	}
	close(fd);
	return (line);
}

static char	*wait_for_child(pid_t pid, char *filename)
{
	int	stat;

	if (waitpid(pid, &stat, 0) == ERROR)
		return (handle_here_doc_fail("waitpid", EXIT_FAILURE));
	signal(SIGINT, sig_handler);
	if (WIFSIGNALED(stat))
		return (handle_here_doc_fail(NULL, 128 + WTERMSIG(stat)));
	else if (WIFEXITED(stat) && WEXITSTATUS(stat))
		return (handle_here_doc_fail(NULL, WEXITSTATUS(stat)));
	return (filename);
}

static char	*fork_child(char *filename, char *delimiter)
{
	int		fd;
	char	*line;
	pid_t	my_pid;

	my_pid = fork();
	if (my_pid == ERROR)
		return (handle_here_doc_fail("fork", EXIT_FAILURE));
	else if (my_pid == 0)
	{
		signal(SIGINT, here_doc_handler);
		fd = open(filename, O_RDWR | O_CREAT, 0644);
		if (fd == ERROR)
			free_and_exit("open", EXIT_FAILURE);
		save_fd(fd, 1);
		line = expand_and_write_to_file(delimiter, fd);
		if (line)
			free(line);
		else
			ft_putstr_fd(my_strjoin(
					"minishell: warning: here-document delimited by "
					"end-of-file (wanted `", "')\n", delimiter), 2);
		free_and_exit(NULL, EXIT_SUCCESS);
	}
	return (wait_for_child(my_pid, filename));
}

static int	read_bytes(char *buffer, int fd, size_t buffer_size)
{
	int		c;
	size_t	i;

	if (read(fd, buffer, buffer_size) > 0)
	{
		i = 0;
		while (i < buffer_size)
		{
			c = buffer[i];
			c = get_abs(c);
			if (c % 2)
				buffer[i] = 'a' + (c % 26);
			else
				buffer[i] = '0' + (c % 10);
			i++;
		}
	}
	else
		return (EXIT_FAILURE);
	close(fd);
	return (EXIT_SUCCESS);
}

char	*handle_here_doc(char *delimiter)
{
	int		fd;
	char	s[31];
	char	*filename;

	fd = open("/dev/random", O_RDONLY, 0444);
	if (fd == ERROR)
		return (handle_here_doc_fail("read", EXIT_FAILURE));
	else
	{
		s[30] = '\0';
		if (read_bytes(s, fd, 30))
			return (handle_here_doc_fail("read", EXIT_FAILURE));
		filename = ft_strjoin("/tmp/", s);
	}
	signal(SIGINT, SIG_IGN);
	return (fork_child(filename, delimiter));
}

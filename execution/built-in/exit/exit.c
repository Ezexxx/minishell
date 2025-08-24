/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:00:26 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 10:24:32 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static void	exit_with_err(char *token, int flag, int show_msg)
{
	if (show_msg)
		ft_putstr_fd("exit\n", 2);
	if (flag)
	{
		ft_putstr_fd(my_strjoin("minishell: exit: ",
				": numeric argument required\n", token), 2);
		free_and_exit(NULL, 2);
	}
	else
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		set_exit_status(EXIT_FAILURE);
	}
}

static char	*do_split(char *str)
{
	int		i;
	char	**arr;

	i = 0;
	arr = ft_split(str, " \t\v");
	while (arr[i] && i < 2)
		i++;
	if (i == 1)
		return (arr[0]);
	return (NULL);
}

static void	helper(t_list *words, int flag)
{
	int			is_err;
	char		*str;
	long		nb;
	t_tokens	*token;

	token = words->content;
	str = do_split(token->value);
	if (str)
		token->value = str;
	else
		exit_with_err(token->value, 1, flag);
	is_err = 1;
	nb = my_atoi(token->value, &is_err);
	if (nb == ERROR && is_err == 1)
		exit_with_err(token->value, 1, flag);
	else if (ft_lstsize(words) > 1)
		exit_with_err("", 0, flag);
	else
	{
		if (flag)
			ft_putendl_fd("exit", 2);
		free_and_exit(NULL, nb);
	}
}

void	ft_exit(t_list *words, int flag)
{
	if (!words)
	{
		if (flag)
			ft_putendl_fd("exit", 2);
		free_and_exit(NULL, *get_exit_status());
	}
	helper(words, flag);
}

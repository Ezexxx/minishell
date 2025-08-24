/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:51:33 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/25 12:07:07 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static int	calcul_n(t_tokens *token)
{
	int	i;

	i = 1;
	while (token->value[i])
	{
		if (token->value[i] == 'n')
			i++;
		else
			return (0);
	}
	return (1);
}

static void	check_n(t_list **ptr2, int i)
{
	t_list		*tmp;
	t_tokens	*token;
	t_tokens	*tkn;

	tmp = (*ptr2)->next;
	token = tmp->content;
	tkn = tmp->content;
	while (tmp)
	{
		token = tmp->content;
		if (ft_strncmp(token->value, tkn->value, i) == 0)
		{
			if (calcul_n(token))
			{
				tmp = tmp->next;
				(*ptr2) = tmp;
			}
			else
				return ;
		}
		else
			return ;
	}
}

static void	print_no_option(t_list *words, int flag)
{
	t_tokens	*token;
	t_list		*ptr;

	if (flag)
		ptr = words->next;
	else
		ptr = words;
	while (ptr)
	{
		token = ptr->content;
		ft_putstr_fd(token->value, 1);
		if (ptr->next)
			ft_putchar_fd(' ', 1);
		ptr = ptr->next;
	}
	if (flag)
		ft_putchar_fd('\n', 1);
}

static void	print_with_option(t_list *words)
{
	t_list		*ptr;
	t_tokens	*token;
	int			i;

	ptr = words;
	token = words->next->content;
	i = calcul_n(token);
	if (i)
		check_n(&ptr, 2);
	else
		ptr = ptr->next;
	if (ptr)
		print_no_option(ptr, 0);
	if (i == 0)
		ft_putchar_fd('\n', 1);
}

void	ft_echo(t_list *words)
{
	t_tokens	*token;

	if (!(words->next))
	{
		write(1, "\n", 1);
		return ;
	}
	else if (!(words->next->next))
	{
		token = words->next->content;
		if (ft_strcmp(token->value, "-n") == 0)
			return ;
	}
	token = words->next->content;
	if (ft_strncmp(token->value, "-n", 2) == 0)
		print_with_option(words);
	else
		print_no_option(words, 1);
}

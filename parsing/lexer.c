/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 09:38:25 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 18:48:21 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*get_token_val(t_token token)
{
	if (token == PIPE)
		return ("|");
	else if (token == IN_R)
		return ("<");
	else if (token == OUT_R)
		return (">");
	else if (token == HERE_DOC)
		return ("<<");
	else if (token == APPEND)
		return (">>");
	return ("newline");
}

void	show_err(t_token t)
{
	if (t == T_EOF)
		ft_putendl_fd("minishell: syntax error: unexpected end of file", 2);
	else
		ft_putstr_fd(my_strjoin(
				"minishell: syntax error near unexpected token `", "'\n",
				get_token_val(t)), 2);
	set_exit_status(2);
}

static int	check_quotes(char *s, int *p)
{
	int		i;
	char	*r;
	char	*msg;

	i = *p;
	if (s[i] == '"' || s[i] == '\'')
	{
		r = ft_strchr(s + i + 1, s[i]);
		if (!r)
		{
			msg = "minishell: unexpected EOF while looking for matching `";
			if (s[i] == '\'')
				ft_putstr_fd(ft_strjoin(msg, "''\n"), 2);
			else
				ft_putstr_fd(ft_strjoin(msg, "\"'\n"), 2);
			ft_putstr_fd("minishell: syntax error: unexpected end of file\n",
				2);
			set_exit_status(2);
			return (EXIT_FAILURE);
		}
		(*p) += r - (s + i);
	}
	return (0);
}

static void	helper(char *s, t_list **tokens, int *p)
{
	if (is_operator(s[*p]))
	{
		if (s[*p] == '|')
			add_new_token(PIPE, ft_strdup("|"), tokens);
		else if (s[*p] == '>')
		{
			if (s[*p + 1] == '>')
			{
				add_new_token(APPEND, ft_strdup(">>"), tokens);
				(*p)++;
			}
			else
				add_new_token(OUT_R, ft_strdup(">"), tokens);
		}
		else if (s[*p + 1] == '<')
		{
			add_new_token(HERE_DOC, ft_strdup("<<"), tokens);
			(*p)++;
		}
		else
			add_new_token(IN_R, ft_strdup("<"), tokens);
		(*p)++;
	}
}

int	lexer(char *s, t_list **tokens)
{
	int			i;
	int			j;
	int			r;
	t_token		t;

	i = 0;
	while (s[i])
	{
		t = DEFAULT;
		while (is_space(s[i]))
			i++;
		j = i;
		while (s[i] && !is_space(s[i]) && !is_operator(s[i]))
		{
			t = WORD;
			r = check_quotes(s, &i);
			if (r)
				return (r);
			i++;
		}
		if (t == WORD)
			add_new_token(WORD, ft_substr(s, j, (i - j)), tokens);
		helper(s, tokens, &i);
	}
	return (0);
}

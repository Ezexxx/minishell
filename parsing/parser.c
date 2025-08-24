/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 20:44:55 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 20:10:51 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_cmd	*init_simple_cmd(t_token type)
{
	t_cmd	*s_cmd;

	s_cmd = ft_malloc(sizeof(t_cmd));
	if (s_cmd)
	{
		s_cmd->type = type;
		s_cmd->words = NULL;
		s_cmd->redir = NULL;
	}
	return (s_cmd);
}

static t_token	check_red(t_list **tokens, t_cmd *s_cmd)
{
	t_tokens	*token;
	t_tokens	*next_token;

	if (*tokens)
	{
		token = (*tokens)->content;
		while (*tokens && is_redirection(token->type))
		{
			if ((*tokens)->next == NULL)
				return (1);
			next_token = (*tokens)->next->content;
			if (next_token->type != WORD)
				return (next_token->type);
			if (token->type == HERE_DOC)
				next_token->value = handle_here_doc(next_token->value);
			if (!(next_token->value))
				return (ERROR);
			add_new_token(token->type, next_token->value, &s_cmd->redir);
			*tokens = (*tokens)->next->next;
			if (*tokens)
				token = (*tokens)->content;
		}
	}
	return (0);
}

static t_token	simple_cmd_element(t_list **tokens, t_cmd *s_cmd)
{
	t_token		t;
	t_tokens	*token;

	t = check_red(tokens, s_cmd);
	if (t)
		return (t);
	if (!(*tokens))
		return (0);
	token = (*tokens)->content;
	if (token->type == WORD)
	{
		s_cmd->type = WORD;
		add_new_token(token->type, token->value, &(s_cmd->words));
		*tokens = (*tokens)->next;
	}
	return (0);
}

static t_token	simple_cmd(t_list **tokens, t_list **cmd, t_cmd *s_cmd)
{
	t_token		t;
	t_tokens	*token;

	t = simple_cmd_element(tokens, s_cmd);
	if (t)
		return (t);
	if (!(*tokens))
	{
		ft_lstadd_back(cmd, ft_lstnew(s_cmd));
		return (0);
	}
	token = (*tokens)->content;
	if (token->type == PIPE)
	{
		ft_lstadd_back(cmd, ft_lstnew(s_cmd));
		return (0);
	}
	return (simple_cmd(tokens, cmd, s_cmd));
}

int	command(t_list **tokens, t_list **cmd)
{
	t_token		t;
	t_cmd		*s_cmd;
	t_tokens	*token;

	if (!(*tokens))
		return (0);
	token = (*tokens)->content;
	if (token->type == PIPE)
		return (PIPE);
	s_cmd = init_simple_cmd(DEFAULT);
	t = simple_cmd(tokens, cmd, s_cmd);
	if (t)
		return (t);
	if (*tokens)
	{
		ft_lstadd_back(cmd, ft_lstnew(init_simple_cmd(PIPE)));
		*tokens = (*tokens)->next;
		if (!(*tokens))
			return (T_EOF);
	}
	return (command(tokens, cmd));
}

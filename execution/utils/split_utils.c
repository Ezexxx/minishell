/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 15:25:36 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 18:49:51 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_quote(char c, char m)
{
	if (m == '1')
	{
		if (c == '\'' || c == '"')
			return (1);
	}
	return (0);
}

void	skip_quoted_str(char *s, char *mask, size_t *i, size_t *flag)
{
	char	c;

	c = s[*i];
	(*i)++;
	while (!(is_quote(s[*i], mask[*i]) && s[*i] == c))
		(*i)++;
	*flag = 1;
}

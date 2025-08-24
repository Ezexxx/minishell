/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:39:13 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 21:51:39 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*remove_here_doc_qoutes(char *s)
{
	int		s_flag;
	int		d_flag;
	int		i;
	char	*r;

	s_flag = 0;
	d_flag = 0;
	r = "";
	i = 0;
	while (s[i])
	{
		if (s[i] == '\'' && !d_flag)
			s_flag = !s_flag;
		else if (s[i] == '"' && !s_flag)
			d_flag = !d_flag;
		else
			r = ft_strjoin(r, ft_substr(s, i, 1));
		i++;
	}
	return (r);
}

char	*remove_qoutes(char *s, char *mask)
{
	int		s_flag;
	int		d_flag;
	char	*res;

	s_flag = 0;
	d_flag = 0;
	res = "";
	while (*s)
	{
		if (*mask == '1')
		{
			if (*s == '\'' && !d_flag)
				s_flag = !s_flag;
			else if (*s == '"' && !s_flag)
				d_flag = !d_flag;
			else
				set_bit(&res, s, mask, s_flag | d_flag);
		}
		else
			set_bit(&res, s, mask, s_flag | d_flag);
		mask++;
		s++;
	}
	return (res);
}

char	*get_var_name(char *s)
{
	char	*start;

	start = s;
	while (ft_isalnum(*s) || *s == '_')
		s++;
	return (ft_substr(start, 0, s - start));
}

char	**get_heredoc_line(char *r, int flag)
{
	char	**str;

	str = ft_malloc(sizeof(char *) * 2);
	str[0] = r;
	str[1] = NULL;
	if (flag)
		add_new_token(WORD, str[0], get_args_ptr());
	return (str);
}

int	check_space(char *s)
{
	int	i;

	i = 0;
	while (s[i] && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n'))
		i++;
	if (s[i])
		return (1);
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 16:12:04 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 11:40:25 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	do_join(char **res, char **mask, char *slice, int byte)
{
	char	*new;
	size_t	len;

	len = ft_strlen(slice);
	new = ft_malloc(len + 1);
	new[len] = '\0';
	*res = ft_strjoin(*res, slice);
	*mask = ft_strjoin(*mask, ft_memset(new, byte, len));
}

void	expand_and_join(char **res, char **mask, char **start, char **s)
{
	char	*var;
	char	*value;

	do_join(res, mask, ft_substr(*start, 0, *s - (*start)), '1');
	if (*(*s + 1) == '?')
	{
		var = "?";
		value = ft_itoa(*get_exit_status());
	}
	else
	{
		var = get_var_name(*s + 1);
		value = my_getenv(var);
	}
	if (value)
		do_join(res, mask, value, '0');
	*s += ft_strlen(var);
	if (!(*var))
		*start = *s;
	else
		*start = *s + 1;
}

void	join_without_expand(char **res, char **mask, char **start, char **s)
{
	*s = ft_strchr(*s + 1, '\'');
	do_join(res, mask, ft_substr(*start, 0, *s + 1 - *start), '1');
	*start = *s + 1;
}

char	**check_flag(int flag, char *res, char *mask, t_token type)
{
	char	**arr;

	if (flag == 1)
		return (get_heredoc_line(res, 0));
	else if (flag == 2 && check_space(res))
		return (get_heredoc_line(remove_qoutes(res, mask), 1));
	arr = my_split(res, " \n\t", mask);
	if (arr)
		return (split_and_check(arr, mask, type));
	return (arr);
}

char	**do_expand(char *s, int flag, t_token type)
{
	int		d_flag;
	char	*start;
	char	*res;
	char	*mask;

	res = "";
	mask = "";
	d_flag = 0;
	start = s;
	while (*s)
	{
		if ((!flag || flag == 2) && *s == '\'' && !d_flag)
			join_without_expand(&res, &mask, &start, &s);
		else if (*s == '"')
			d_flag = !d_flag;
		else if (*s == '$')
			expand_and_join(&res, &mask, &start, &s);
		s++;
	}
	do_join(&res, &mask, ft_substr(start, 0, s - start), '1');
	return (check_flag(flag, res, mask, type));
}

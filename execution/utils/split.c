/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 12:01:41 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 17:08:44 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static size_t	count_strs(char *s, char *sep, char *mask)
{
	size_t	i;
	size_t	flag;
	size_t	count;

	i = 0;
	flag = 0;
	count = 0;
	while (s[i])
	{
		if (is_quote(s[i], mask[i]))
			skip_quoted_str(s, mask, &i, &flag);
		else if (ft_strchr(sep, s[i]))
		{
			if (flag)
				count++;
			flag = 0;
		}
		else
			flag = 1;
		i++;
	}
	if (flag)
		count++;
	return (count);
}

void	skip_qouted(char *s, char *mask, size_t *i, size_t *len)
{
	char	c;

	c = s[*i];
	(*i)++;
	while (!is_quote(s[*i], mask[*i]) || s[*i] != c)
	{
		(*i)++;
		(*len)++;
	}
	*len += 2;
}

void	add_slice(char ***arr, t_var *var, char *slice, char *str_mask)
{
	if (var->len > 0)
	{
		(*arr)[var->idx++] = remove_qoutes(slice, str_mask);
		var->len = 0;
	}
}

void	init_vars(char ***arr, size_t *i, t_var *var, size_t count)
{
	*arr = ft_malloc((sizeof(char *) * (count + 1)));
	*i = 0;
	var->idx = 0;
	var->len = 0;
}

char	**my_split(char *s, char *sep, char *mask)
{
	size_t	i;
	t_var	var;
	char	**arr;
	char	*start;

	init_vars(&arr, &i, &var, count_strs(s, sep, mask));
	start = mask;
	while (s[i])
	{
		if (is_quote(s[i], mask[i]))
			skip_qouted(s, mask, &i, &var.len);
		else if (ft_strchr(sep, s[i]))
		{
			add_slice(&arr, &var, ft_substr(s, i - var.len, var.len), start);
			start = mask + i + 1;
		}
		else
			var.len++;
		i++;
	}
	add_slice(&arr, &var, ft_substr(s, i - var.len, var.len), start);
	arr[var.idx] = NULL;
	return (arr);
}

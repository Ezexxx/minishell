/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 18:28:54 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/13 20:34:03 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	helper(char *filename, char *pattern, char **table, size_t len)
{
	size_t	i;
	size_t	j;
	size_t	p_len;

	i = 1;
	p_len = ft_strlen(pattern);
	while (i <= len)
	{
		j = 1;
		while (j <= p_len)
		{
			if (filename[i - 1] == pattern[j - 1] && table[i - 1][j - 1] == 49)
				table[i][j] = 49;
			else if (pattern[j - 1] == '*'
				&& (table[i][j - 1] == 49 || table[i - 1][j] == 49))
				table[i][j] = 49;
			j++;
		}
		i++;
	}
}

static int	check_match(char *filename, char *pattern, char *mask)
{
	size_t	i;
	size_t	j;
	size_t	len;
	size_t	p_len;
	char	**table;

	len = ft_strlen(filename);
	p_len = ft_strlen(pattern);
	table = ft_malloc((len + 1) * sizeof(char *));
	i = 0;
	while (i <= len)
	{
		table[i] = ft_malloc(p_len + 1);
		ft_memset(table[i], 48, p_len + 1);
		i++;
	}
	table[0][0] = 49;
	j = 1;
	while (j <= p_len && pattern[j - 1] == '*' && mask[j - 1] == 48)
		table[0][j++] = 49;
	helper(filename, pattern, table, len);
	if (table[len][p_len] == 49)
		return (1);
	return (0);
}

static int	match_files(char *pattern, char *mask)
{
	int				res;
	DIR				*dir;
	struct dirent	*entry;

	res = 0;
	dir = opendir(".");
	if (!dir)
		return (res);
	entry = readdir(dir);
	while (entry)
	{
		if (ft_strcmp(entry->d_name, ".") && ft_strcmp(entry->d_name, "..")
			&& check_match(entry->d_name, pattern, mask))
		{
			if (pattern[0] != '.' && entry->d_name[0] == '.')
			{
				entry = readdir(dir);
				continue ;
			}
			res = 1;
			add_new_token(WORD, ft_strdup(entry->d_name), get_args_ptr());
		}
		entry = readdir(dir);
	}
	return (closedir(dir), res);
}

char	**split_and_check(char **arr, char *mask, t_token type)
{
	int		i;
	char	*ptr;
	size_t	len;
	size_t	start;
	char	*mask_slice;

	i = 0;
	start = 0;
	while (arr[i])
	{
		ptr = ft_strchr(arr[i], '*');
		if (ptr)
		{
			len = ft_strlen(arr[i]);
			mask_slice = ft_substr(mask, start, len);
			start += len;
			if (match_files(arr[i], mask_slice))
			{
				i++;
				continue ;
			}
		}
		add_new_token(type, arr[i++], get_args_ptr());
	}
	return (arr);
}

void	set_bit(char **res, char *s, char *mask, int bit)
{
	*res = ft_strjoin(*res, ft_substr(s, 0, 1));
	*mask = bit + '0';
}

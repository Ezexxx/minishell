/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 12:01:41 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/27 12:08:09 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_strs(char const *s, char *sep)
{
	size_t	i;
	size_t	flag;
	size_t	count;

	i = 0;
	flag = 0;
	count = 0;
	while (s[i])
	{
		if (ft_strchr(sep, s[i]))
		{
			if (flag)
			{
				count++;
				flag = 0;
			}
		}
		else
			flag = 1;
		i++;
	}
	if (flag)
		count++;
	return (count);
}

static char	**helper(char const *s, char *sep, char **arr)
{
	size_t	i;
	size_t	idx;
	size_t	len;

	i = 0;
	idx = 0;
	len = 0;
	while (s[i])
	{
		if (ft_strchr(sep, s[i]))
		{
			if (len > 0)
			{
				arr[idx++] = ft_substr(s, i - len, len);
				len = 0;
			}
		}
		else
			len++;
		i++;
	}
	if (len > 0)
		arr[idx++] = ft_substr(s, i - len, len);
	arr[idx] = NULL;
	return (arr);
}

char	**ft_split(char const *s, char *sep)
{
	char	**arr;

	if (!s)
		return (NULL);
	arr = ft_malloc((sizeof(char *) * count_strs(s, sep)) + sizeof(char *));
	return (helper(s, sep, arr));
}

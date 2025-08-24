/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 11:06:13 by aakherra          #+#    #+#             */
/*   Updated: 2025/07/27 12:09:38 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	copy_and_join(char *p, char const *s1, char const *s2,
	char const *sep)
{
	size_t	j;
	size_t	i;
	size_t	s1_len;
	size_t	s2_len;
	size_t	sep_len;

	i = 0;
	j = 0;
	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	sep_len = ft_strlen(sep);
	while (j < s1_len)
		p[i++] = s1[j++];
	j = 0;
	while (j < sep_len)
		p[i++] = sep[j++];
	j = 0;
	while (j < s2_len)
		p[i++] = s2[j++];
	p[i] = '\0';
}

char	*my_strjoin(char const *s1, char const *s2, char const *sep)
{
	char	*p;
	size_t	len;

	if (!s1 || !s2 || !sep)
		return (NULL);
	len = ft_strlen(s1) + ft_strlen(s2) + ft_strlen(sep);
	p = ft_malloc(len + 1);
	if (p)
		copy_and_join(p, s1, s2, sep);
	return (p);
}

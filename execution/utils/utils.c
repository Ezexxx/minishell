/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 10:15:10 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/12 17:49:00 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static long	set_flag(int res, int sign, int *flag)
{
	if (res * sign == -1)
		*flag = 0;
	return (res * sign);
}

long	my_atoi(char *str, int *flag)
{
	int		sign;
	long	res;

	sign = 1;
	res = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if ((*str == '+' || *str == '-') && str[1])
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		if ((sign == 1 && (MAX_LONG - (*str - 48)) / 10 < res)
			|| (sign < 0 && ((ABS_MIN_LONG - (*str - 48)) / 10
					< (unsigned long)res)))
			return (ERROR);
		res = res * 10 + *str - 48;
		str++;
	}
	if (*str)
		return (ERROR);
	return (set_flag(res, sign, flag));
}

char	*my_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*p;

	len = ft_strlen(s);
	p = malloc(len + 1);
	if (p)
	{
		i = 0;
		while (i < len)
		{
			p[i] = s[i];
			i++;
		}
		p[i] = '\0';
	}
	return (p);
}

t_tokens	*add_new_token(t_token type, char *value, t_list **tokens)
{
	t_tokens	*n;

	n = ft_malloc(sizeof(t_tokens));
	if (n)
	{
		n->type = type;
		n->value = value;
		ft_lstadd_back(tokens, ft_lstnew(n));
	}
	return (n);
}

size_t	my_lstsize(t_env *lst)
{
	size_t	size;

	size = 0;
	while (lst)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}

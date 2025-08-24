/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakherra <aakherra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:05:02 by aakherra          #+#    #+#             */
/*   Updated: 2025/08/11 11:25:08 by aakherra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	ft_env(t_env **list)
{
	t_env	*lst;

	lst = *list;
	while (lst)
	{
		if (lst->value)
		{
			printf("%s", lst->key);
			printf("=");
			printf("%s", lst->value);
			printf("\n");
		}
		lst = lst->next;
	}
}

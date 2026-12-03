/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utile.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:28:26 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 17:01:52 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lstdelone(t_env *lst)
{
	if (!lst)
		return ;
	lst->key = NULL;
	free(lst->key);
	lst->value = NULL;
	free(lst->value);
}

void	ft_lstclear(t_env **lst)
{
	t_env	*swap;

	if (!lst || !(*lst))
		return ;
	while (*lst)
	{
		swap = (*lst)->next;
		ft_lstdelone(*lst);
		*lst = swap;
	}
}

int	lst_size_cmd(t_cmd *cpy)
{
	int		i;
	t_cmd	*list;

	list = cpy;
	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

int	lst_size_env(t_env *list)
{
	int	i;

	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

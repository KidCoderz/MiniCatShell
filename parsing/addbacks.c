/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   addbacks.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 20:23:12 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/07 17:00:25 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	addback_cmd(t_cmd **front, t_cmd *new)
{
	t_cmd	*tmp;

	if (!new)
		return ;
	if (!*front)
	{
		*front = new;
		(*front)->next = NULL;
		return ;
	}
	tmp = *front;
	while (tmp->next)
		tmp = tmp->next;
	new->next = NULL;
	tmp->next = new;
}

void	addback_chunk(t_chunks **front, t_chunks *new)
{
	t_chunks	*tmp;

	if (!new)
	{
		clear_lst(front);
		return ;
	}
	if (!*front)
	{
		*front = new;
		(*front)->next = NULL;
		return ;
	}
	tmp = *front;
	while (tmp->next)
		tmp = tmp->next;
	new->next = NULL;
	tmp->next = new;
}

void	addback_puts(t_in_outputs **front, t_in_outputs *new)
{
	t_in_outputs	*tmp;

	if (!new)
		return ;
	if (!*front)
	{
		*front = new;
		(*front)->next = NULL;
		return ;
	}
	tmp = *front;
	while (tmp->next)
		tmp = tmp->next;
	new->next = NULL;
	tmp->next = new;
}

void	addback_env_know(t_env **front, t_env *new)
{
	t_env	*tmp;

	if (!new)
		return ;
	if (!*front)
	{
		*front = new;
		(*front)->next = NULL;
		return ;
	}
	tmp = *front;
	while (tmp->next)
		tmp = tmp->next;
	new->next = NULL;
	tmp->next = new;
}

int	addback_env(t_env **front, t_cmd *cmd)
{
	t_env	*tmp;
	t_env	*new;

	new = ft_calloc(sizeof(t_env), 1);
	if (!new)
		return (MALLOC_ERROR);
	new->next = NULL;
	new->key = get_key(cmd->name);
	new->value = get_value(cmd->name);
	if (!*front)
	{
		*front = new;
		(*front)->next = NULL;
		return (0);
	}
	tmp = *front;
	while (tmp->next)
		tmp = tmp->next;
	new->next = NULL;
	tmp->next = new;
	return (0);
}

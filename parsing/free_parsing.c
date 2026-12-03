/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 20:14:57 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/07 17:01:18 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_cmd(t_cmd **front)
{
	t_cmd	*tmp;

	tmp = NULL;
	while (*front)
	{
		tmp = (*front)->next;
		free((*front)->name);
		free(*front);
		*front = tmp;
	}
	*front = NULL;
}

void	free_in_outputs(t_in_outputs **front)
{
	t_in_outputs	*tmp;

	tmp = NULL;
	while (*front)
	{
		tmp = (*front)->next;
		free((*front)->name);
		free(*front);
		*front = tmp;
	}
	*front = NULL;
}

void	free_chunks(t_chunks **front)
{
	t_chunks	*tmp;

	tmp = NULL;
	while (*front)
	{
		tmp = (*front)->next;
		free_cmd(&(*front)->cmd);
		free_in_outputs(&(*front)->input);
		free_in_outputs(&(*front)->output);
		free(*front);
		*front = tmp;
	}
	*front = NULL;
}

void	clear_lst(t_chunks **front)
{
	t_chunks	*tmp;

	tmp = NULL;
	while (*front)
	{
		tmp = (*front)->next;
		free(*front);
		*front = tmp;
	}
	*front = NULL;
}

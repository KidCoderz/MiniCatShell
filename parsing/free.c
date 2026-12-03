/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 10:56:43 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/17 16:22:47 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_split(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		if (arr[i])
			free(arr[i]);
		i++;
	}
	if (arr)
		free(arr);
}

void	free_env(t_env **front)
{
	t_env	*tmp;

	tmp = NULL;
	while (*front)
	{
		tmp = (*front)->next;
		free((*front)->key);
		if ((*front)->value)
			free((*front)->value);
		free(*front);
		*front = tmp;
	}
	*front = NULL;
}

void	free_return(t_data *data, int i)
{
	rl_clear_history();
	free_chunks(&data->chunks);
	free_env(&data->env);
	free(data);
	exit(i);
}

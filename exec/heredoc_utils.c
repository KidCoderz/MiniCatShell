/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:13:07 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:13:07 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	close_heredoc(t_exec_utils *utils, int ret)
{
	int	i;

	i = 0;
	if (utils->nb_of_heredoc > 0)
	{
		while (i < utils->nb_of_heredoc && utils->heredoc_name[i])
		{
			unlink(utils->heredoc_name[i]);
			free(utils->heredoc_name[i]);
			i++;
		}
		while (i > 0)
		{
			utils->nb_of_heredoc--;
			i--;
		}
		free(utils->heredoc_fd);
		free(utils->heredoc_name);
	}
	return (ret);
}

int	calc_heredoc(t_chunks *chunk)
{
	int				i;
	t_in_outputs	*cpy;

	cpy = chunk->input;
	i = 0;
	while (cpy)
	{
		if (cpy->mode == 2)
			i++;
		cpy = cpy->next;
	}
	return (i);
}

int	heredoc_generator(t_chunks *chunk, t_exec_utils *utils)
{
	int	nb_of_heredoc;

	nb_of_heredoc = calc_heredoc(chunk);
	if (nb_of_heredoc <= 0)
		return (0);
	return (heredoc_maker(utils, nb_of_heredoc));
}

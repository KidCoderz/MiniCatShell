/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_handle.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 12:08:54 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 12:08:54 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	heredoc_maker(t_exec_utils *utils, int nb_of_heredoc)
{
	int	i;

	i = 0;
	utils->nb_of_heredoc = nb_of_heredoc;
	utils->heredoc_fd = malloc(sizeof(int) * nb_of_heredoc);
	utils->heredoc_name = malloc(sizeof(char *) * nb_of_heredoc);
	if (!utils->heredoc_fd || !utils->heredoc_name)
		return (MALLOC_ERROR);
	while (nb_of_heredoc > 0)
	{
		utils->heredoc_name[i] = ft_strjoin_free(ft_itoa(i), ".tmp", 1);
		if (!utils->heredoc_name[i])
		{
			free(utils->heredoc_fd);
			return (MALLOC_ERROR);
		}
		utils->heredoc_fd[i] = open(utils->heredoc_name[i], O_CREAT | O_RDWR,
				0666);
		if (utils->heredoc_fd[i] < 0)
			return (OPEN_ERROR);
		i++;
		nb_of_heredoc--;
	}
	return (0);
}

int	heredoc_open(t_in_outputs *cpy, t_exec_utils *utils, int i, t_data *data)
{
	if (i >= 0)
	{
		is_heredoc(cpy, utils, i, data);
		if (utils->fd[2] < 0)
		{
			return (open_error("No such file or directory\n"));
			if (cpy->next == NULL)
			{
				if (utils->fd[2] < 0)
					return (OPEN_ERROR);
			}
		}
		return (0);
	}
	return (open_error("Close error, ? rare error nice\n"));
}

int	dup_fd(t_exec_utils *utils, t_chunks *chunks)
{
	(void)chunks;
	utils->fd[0] = close_and_zero(utils->fd[0]);
	if (utils->fd[3])
		if (dup2(utils->fd[3], STDOUT_FILENO) == -1)
			return (DUP_ERROR);
	utils->fd[3] = close_and_zero(utils->fd[3]);
	if (utils->fd[2])
		if (dup2(utils->fd[2], STDIN_FILENO) == -1)
			return (DUP_ERROR);
	utils->fd[2] = close_and_zero(utils->fd[2]);
	return (0);
}

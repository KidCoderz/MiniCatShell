/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 11:58:36 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/07 11:58:36 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	finish_heredoc(t_exec_utils *utils, t_chunks *chunk, t_data *data)
{
	t_in_outputs	*cpy;
	int				heredoc;

	heredoc = 0;
	cpy = chunk->input;
	heredoc_generator(chunk, utils);
	while (heredoc < calc_heredoc(chunk))
	{
		heredoc_open(cpy, utils, heredoc, data);
		heredoc++;
		cpy = cpy->next;
	}
	close_heredoc(utils, 0);
}

int	get_right_output(t_in_outputs *chunk, bool output, t_chunks *cpy)
{
	int	fd;

	fd = 0;
	if ((!cpy->output || !cpy->output->name) && output == true)
		return (OPEN_ERROR);
	if ((!cpy->input || !cpy->input->name) && output == false)
		return (OPEN_ERROR);
	if (output == true && chunk->mode == 1)
		fd = open(chunk->name, O_CREAT | O_WRONLY | O_TRUNC, 0666);
	else if (output == true && chunk->mode == 2)
		fd = open(chunk->name, O_CREAT | O_APPEND | O_WRONLY, 0666);
	if (fd < 0)
		return (OPEN_ERROR);
	if (output == false && chunk->mode == 1)
		fd = open(chunk->name, O_RDONLY);
	if (fd < 0)
		return (OPEN_ERROR);
	return (fd);
}

int	open_and_check(t_chunks *chunk, t_exec_utils *utils, t_data *data)
{
	int				prio;

	prio = chunk->priority;
	if (heredoc_generator(chunk, utils) != 0)
		return (MALLOC_ERROR);
	if (input_deal(chunk, utils, data) != 0)
	{
		if (prio == 2)
			output_deal(chunk, utils);
		ft_putstr("NOooo such file or directory\n", 2);
		close_heredoc(utils, 0);
		return (OPEN_ERROR);
	}
	if (output_deal(chunk, utils))
		return (-1);
	return (0);
}

int	output_deal(t_chunks *chunk, t_exec_utils *utils)
{
	t_in_outputs	*cpy;

	cpy = chunk->output;
	while (cpy)
	{
		if (cpy->name)
		{
			utils->fd[3] = get_right_output(cpy, true, chunk);
			if (cpy->next == NULL)
			{
				if (utils->fd[3] < 0)
					return (open_error("wtf ! PERMISSION DENIED\n"));
			}
			else if (utils->fd[3] < 0)
				return (open_error("? rare error nice\n"));
			else if (cpy->next)
				utils->fd[3] = close_and_zero(utils->fd[3]);
		}
		cpy = cpy->next;
	}
	if (chunk->next)
		read_in_pipe(utils);
	return (0);
}

int	input_deal(t_chunks *chunk, t_exec_utils *utils, t_data *data)
{
	t_in_outputs	*cpy;
	int				i;
	int				error;

	i = 0;
	error = 0;
	cpy = chunk->input;
	if (!cpy && chunk != data->first_chunk)
		put_in_pipe(utils);
	utils->fd[0] = close_and_zero(utils->fd[0]);
	while (cpy)
	{
		if (cpy->name && cpy->mode == 1 && error == 0)
		{
			utils->fd[2] = get_right_output(cpy, false, chunk);
			if (utils->fd[2] < 0)
				error = -1;
		}
		else if (cpy->name && cpy->mode == 2)
			heredoc_open(cpy, utils, i++, data);
		if (cpy->next && cpy->next)
			utils->fd[2] = close_and_zero(utils->fd[2]);
		cpy = cpy->next;
	}
	return (error);
}

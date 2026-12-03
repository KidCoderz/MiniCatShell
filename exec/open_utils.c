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

void	put_in_pipe(t_exec_utils *utils)
{
	utils->fd[2] = dup(utils->fd[0]);
}

void	read_in_pipe(t_exec_utils *utils)
{
	pipe(&utils->fd[0]);
	if (!utils->fd[3])
		utils->fd[3] = dup(utils->fd[1]);
	utils->fd[1] = close_and_zero(utils->fd[1]);
}

int	open_error(char *s)
{
	ft_putstr(s, 2);
	return (OPEN_ERROR);
}

int	close_and_zero(int fd)
{
	if (fd == 0 || fd == 1)
		return (0);
	close(fd);
	return (0);
}

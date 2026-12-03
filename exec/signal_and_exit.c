/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_and_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <marvin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 03:16:51 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/09 03:16:51 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	wait_sys(int nb, t_data *data)
{
	int	i;
	int	exit_status;
	int	status;
	int	options;

	i = 0;
	status = 0;
	exit_status = data->last_code;
	options = 0;
	while (i <= nb)
	{
		waitpid(-1, &status, options);
		if (WIFSIGNALED(status))
		{
			if (WTERMSIG(status) == SIGINT)
				exit_status = 130;
			else if (WTERMSIG(status) == SIGQUIT)
				exit_status = 131;
		}
		if (status == 256)
			exit_status = 1;
		data->last_code = exit_status;
		i++;
	}
	return (g_pid = 0, 0);
}

int	exit_check_arg(t_chunks *chunks, t_data *data)
{
	if (chunks->cmd->next)
	{
		if (chunks->cmd->next->next)
		{
			ft_putstr("exit : too many arg\n", 2);
			data->last_code = 1;
			return (-1);
		}
	}
	return (0);
}

void	exit_all(t_chunks *chunks, t_data *data)
{
	char	*cmd;
	int		nb;

	nb = data->error_code;
	if (chunks->cmd->next)
	{
		cmd = chunks->cmd->next->name;
		if (chunks->cmd->next->next)
		{
			ft_putstr("\nexit : too many arg\n", 2);
			data->last_code = 1;
			return ;
		}
		else if (is_char(cmd) == 1)
		{
			ft_putstr("exit : ", 2);
			ft_putstr(cmd, 2);
			ft_putstr(" numeric arg required\n", 2);
			data->last_code = 2;
			nb = 2;
		}
		else if (is_char(cmd) == 0)
			nb = ft_atoi(cmd);
	}
	free_exit_built(data, nb);
}

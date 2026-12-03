/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 16:36:40 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/17 20:04:42 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	signal_put(t_data *data)
{
	(void)data;
	signal(SIGINT, exit_child_signal);
	signal(SIGQUIT, SIG_IGN);
}

void	exit_child_signal(int signum)
{
	if (signum == 2)
	{
		if (g_pid == 1)
			write(1, "\n", 1);
		if (g_pid != 1 && g_pid != 2 && g_pid != 124)
		{
			write(1, "\n", 1);
			rl_replace_line("", 0);
			rl_on_new_line();
			rl_redisplay();
		}
		if (g_pid == 2)
		{
			g_pid = 3;
			write(1, "\n", 1);
			rl_replace_line("", 0);
			rl_on_new_line();
			rl_redisplay();
		}
		g_pid = 12;
	}
}

void	free_exit_built(t_data *data, int nb)
{
	ft_putstr("exit\n", 2);
	if (g_pid != 0)
		kill(g_pid, SIGKILL);
	data->last_code = nb;
	free(*data->line);
	rl_clear_history();
	free_chunks(&data->chunks);
	free_env(&data->env);
	free(data);
	exit(nb);
}

int	start_exec(t_chunks *chunk, t_exec_utils *utils, t_data *data)
{
	int	pid_initial;

	pid_initial = fork();
	g_pid = 1;
	if (pid_initial == 0)
		if (dup_fd(utils, chunk) != 0)
			return (ERROR);
	if (pid_initial == 0)
		return (exec_line(chunk, data, utils));
	else if (chunk->cmd && pid_initial != 0 && chunk->cmd->built_in == true)
		built_parent(pid_initial, chunk, data, utils);
	utils->fd[3] = close_and_zero(utils->fd[3]);
	utils->fd[2] = close_and_zero(utils->fd[2]);
	utils->fd[1] = close_and_zero(utils->fd[1]);
	return (0);
}

int	is_heredoc(t_in_outputs *chunk, t_exec_utils *utils, int i, t_data *data)
{
	char	*line;

	line = NULL;
	(void)data;
	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
		{
			ft_putstr("warning: here-document delimited by end-of-file\n", 2);
			break ;
		}
		else if (ft_strcmp(line, chunk->name) == 0)
			break ;
		line = parse_heredoc(line, chunk, &data);
		write(utils->heredoc_fd[i], line, ft_strlen(line));
		write(utils->heredoc_fd[i], "\n", 1);
		free(line);
		g_pid = 2;
	}
	close(utils->heredoc_fd[i]);
	utils->fd[2] = open(utils->heredoc_name[i], O_RDWR, 0666);
	if (utils->fd[2] < 0)
		return (free(line), -1);
	return (free(line), 0);
}

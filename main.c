/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 14:43:18 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/17 20:06:17 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_pid;

int	exec_loop(t_data *data, t_chunks *new, t_exec_utils *utils)
{
	int		error_code;
	int		mini;

	utils->fd[3] = 0;
	utils->fd[2] = 0;
	if (open_and_check(new, utils, data) == 0)
	{
		mini = minicat(data, new, utils);
		if (mini == 0)
		{
			error_code = start_exec(new, utils, data);
			if (error_code != 0 && error_code != MALLOC_ERROR)
			{
				ft_putstr("perm denied or no such file\n", 2);
				return (close_heredoc(utils, 0), data->last_code = 126, 1);
			}
		}
		else if (mini != 2 && check_exist_input(data, new) == -51)
			return (close_heredoc(utils, 0), -51);
		else
			return (close_heredoc(utils, 0), 1);
	}
	else
		data->last_code = 1;
	return (close_heredoc(utils, 0));
}

int	*exec_suite(char *line, t_data *data)
{
	if (!line || g_pid == 12)
	{
		if (g_pid == 12)
			data->error_code = 130;
		else
			return (free(line), free_return(data, data->error_code), NULL);
	}
	return (0);
}

void	*run(t_data *data, int pars)
{
	char	*line;

	data->line = &line;
	while (1)
	{
		data->error_code = data->last_code;
		data->last_code = 0;
		signal_put(data);
		if (init_chunk(data) == MALLOC_ERROR)
			ft_putstr("error during memory allocation\n", 2);
		data->first_chunk = data->chunks;
		line = readline("minishell $> ");
		exec_suite(line, data);
		if (ft_strcmp(line, "") != 0 && line)
			add_history(line);
		pars = parsing(line, data);
		data->error_code = data->last_code;
		if (pars == MALLOC_ERROR)
			ft_putstr("error during memory allocation\n", 2);
		if (pars == 0)
			exec_init(data);
		free_chunks(&data->chunks);
		free(line);
	}
}

void	*minishell(char **envp)
{
	t_data	*data;
	int		pars;

	pars = 0;
	data = ft_calloc(sizeof(t_data), 1);
	if (data == NULL)
	{
		ft_putstr("error during memory allocation\n", 2);
		free_return(data, 127);
	}
	if (init_data(envp, &data) == MALLOC_ERROR)
	{
		ft_putstr("error during memory allocation\n", 2);
		free_return(data, 127);
	}
	data->last_code = 0;
	run(data, pars);
	free_return(data, 0);
	return (NULL);
}

int	main(int argc, char **argv, char **envp)
{
	(void)argv;
	(void)envp;
	g_pid = 0;
	if (argc != 1)
		return (ft_putstr("Error", 2), 1);
	printf("     ∧,,,∧\n");
	printf("    (• ⩊ •)\n");
	printf("   |￣U U￣￣￣￣￣￣￣￣￣|\n");
	printf("   |         \033[34;5mminishell\033[0m\033     |\n");
	printf("    ￣￣￣￣￣￣￣￣￣￣￣￣\n");
	minishell(envp);
	return (0);
}

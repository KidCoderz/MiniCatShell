/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_four.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <marvin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 03:35:16 by marvin            #+#    #+#             */
/*   Updated: 2025/06/09 03:35:16 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_putstr(char *str, int i)
{
	while (*str != '\0')
	{
		write(i, str, 1);
		str++;
	}
}

int	write_error(char *directory, t_cmd *dir, t_data *data)
{
	write(2, "cannot access ", 15);
	data->last_code = 1;
	write(2, directory, ft_strlen(directory));
	write(2, "\n", 1);
	if (dir->next == NULL)
		free(directory);
	return (1);
}

bool	check_arg_no_equal(char *name)
{
	int	i;

	i = 0;
	while (name[i])
	{
		if (name[i] == '=' && i != 0)
		{
			if (i == 0)
				return (false);
			return (true);
		}
		i++;
	}
	return (false);
}

int	check_exist_input(t_data *data, t_chunks *new)
{
	data->first_chunk = new->next;
	if (new->next && new->next->cmd && new->next->cmd->name)
		if (ft_strcmp(new->next->cmd->name, "cat") == 0
			|| ft_strcmp(new->next->cmd->name, "grep") == 0
			|| ft_strcmp(new->next->cmd->name, "rev") == 0)
			return (-51);
	return (0);
}

int	multiple_close(t_exec_utils *utils)
{
	utils->fd[2] = close_and_zero(utils->fd[2]);
	utils->fd[1] = close_and_zero(utils->fd[1]);
	utils->fd[0] = close_and_zero(utils->fd[0]);
	utils->fd[3] = close_and_zero(utils->fd[3]);
	return (0);
}

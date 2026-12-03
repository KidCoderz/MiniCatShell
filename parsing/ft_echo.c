/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 13:17:05 by awarlamo          #+#    #+#             */
/*   Updated: 2025/06/10 12:55:07 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	only_n(char *av)
{
	int	i;

	i = 0;
	i++;
	while (av[i])
	{
		if (av[i] != 'n')
		{
			if (av[i] == ' ')
				return (0);
			else
				return (1);
		}
		i++;
	}
	return (0);
}

int	ft_echo(t_chunks *arg)
{
	t_cmd	*new;
	bool	is_arg;

	is_arg = false;
	new = arg->cmd;
	if (!new)
		return (-1);
	if (!new->next)
		return (ft_putstr("\n", 1), 0);
	new = new->next;
	while (new && new->name[0] == '-' && only_n(new->name) == 0)
	{
		new = new->next;
		is_arg = true;
	}
	while (new)
	{
		ft_putstr(new->name, 1);
		new = new->next;
		if (new)
			ft_putstr(" ", 1);
	}
	if (is_arg == false)
		ft_putstr("\n", 1);
	return (0);
}

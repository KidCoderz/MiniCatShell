/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 20:31:55 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/09 21:28:18 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_unset(char *name)
{
	int	i;

	i = 0;
	while (name[i])
	{
		if ((name[i] < 65 || (name[i] > 90 && name[i] < 97) || name[i] > 122))
			if (name[i] != '_')
				return (1);
		i++;
	}
	if (i < 1)
		return (1);
	return (0);
}

int	supp_unset(t_env **current, t_cmd *cmd)
{
	t_env	*swap;

	if (ft_strcmp((*current)->next->key, cmd->name) == 0)
	{
		swap = (*current)->next;
		(*current)->next = swap->next;
		free(swap->key);
		free(swap->value);
		free(swap);
	}
	return (0);
}

int	unset(t_env **debut, t_chunks *minilst)
{
	t_env	*current;
	t_cmd	*cmd;

	cmd = minilst->cmd;
	if (!(*debut) || !cmd || !cmd->name || !cmd->next)
		return (0);
	cmd = cmd->next;
	current = *debut;
	while (cmd)
	{
		if (check_unset(cmd->name) != 0)
			ft_putstr("unset : invalid identifier\n", 2);
		else
		{
			while (current && current->next)
			{
				supp_unset(&current, cmd);
				current = current->next;
			}
		}
		cmd = cmd->next;
	}
	return (0);
}

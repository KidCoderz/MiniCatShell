/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:23:15 by marvin            #+#    #+#             */
/*   Updated: 2025/06/16 15:59:11 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_print_env(t_env *env, int j)
{
	t_env	*cpy;

	cpy = env;
	(void)j;
	while (cpy)
	{
		ft_putstr(cpy->key, 1);
		ft_putstr("=", 1);
		if (cpy->value)
			ft_putstr(cpy->value, 1);
		ft_putstr("\n", 1);
		cpy = cpy->next;
	}
}

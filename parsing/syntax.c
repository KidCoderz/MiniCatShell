/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awarlamo <awarlamo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 13:05:27 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/16 18:22:18 by awarlamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_last_quote(int *i, char *av, int count1)
{
	count1++;
	*i = guillemets(av, *i);
	if (av[*i])
		count1++;
	return (count1);
}

int	count_guillemets(char *av, int i)
{
	int	count1;
	int	count2;

	count1 = 0;
	count2 = 0;
	i = 0;
	while (av[i])
	{
		if (av[i] == 34)
			count1 = get_last_quote(&i, av, count1);
		if (av[i] == 39)
			count2 = get_last_quote(&i, av, count2);
		if (av[i])
			i++;
	}
	if (count1 % 2 != 0 || count2 % 2 != 0)
		return (ft_putstr("syntax error near unclosed quotes\n", 2), 1);
	return (0);
}

int	redirect_syntax(char *av, int i, t_data *data)
{
	int	mode;

	mode = 0;
	if (av[i + 1] == av[i])
	{
		i++;
		mode = 1;
	}
	i++;
	while (av[i] == ' ')
		i++;
	if (!av[i])
		ft_putstr("syntax error next to unexpexted token 'newline'\n", 2);
	else if (av[i] == '<' || av[i] == '>' || av[i] == '|')
	{
		if (mode == 0)
			ft_putstr("syntax error\n", 2);
		else
			ft_putstr("syntax error\n", 2);
	}
	else
		return (0);
	data->last_code = 2;
	return (1);
}

int	pipe_syntax(char *av, int i, t_data *data)
{
	int	j;

	j = i;
	i++;
	if (j > 0)
		j--;
	while (av && av[j] && av[j] == ' ' && j > 0)
		j--;
	while (av && av[i] && av[i] == ' ')
		i++;
	if (j <= 0)
		ft_putstr("syntax error near unexpected token '|'\n", 2);
	else if (!av[i])
		ft_putstr("syntax error near unexpected token '|'\n", 2);
	else if (!av[i] || av[i] == '|')
		ft_putstr("syntax error near unexpected token '|'\n", 2);
	else
		return (0);
	data->last_code = 2;
	return (1);
}

int	syntax_check(char *av, t_data *data)
{
	int	i;

	i = -1;
	if (count_guillemets(av, -1) != 0)
	{
		data->last_code = 2;
		return (1);
	}
	while (av[++i])
	{
		if (av[i] == 34 || av[i] == 39)
			i = guillemets(av, i);
		if (av[i] == '|')
		{
			if (pipe_syntax(av, i, data) != 0)
				return (1);
		}
		if (av[i] == '<' || av[i] == '>')
		{
			if (redirect_syntax(av, i, data) != 0)
				return (1);
		}
	}
	return (0);
}

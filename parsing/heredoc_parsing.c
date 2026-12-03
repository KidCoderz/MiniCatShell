/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_parsing.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 13:13:04 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/10 15:12:14 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*parse_heredoc(char *line, t_in_outputs *chunk, t_data **data)
{
	int		i;
	char	*res;

	i = 0;
	res = ft_calloc(sizeof(char), 1);
	while (line[i])
	{
		if (line[i] == '$' && line[i + 1] && chunk->quotes == 0)
			i = expand_vars(line, i, data, &res);
		else
			res = join_char(res, line[i]);
		i++;
	}
	free(line);
	return (res);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cabarrou <cabarrou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 10:49:55 by cabarrou          #+#    #+#             */
/*   Updated: 2025/06/17 19:33:59 by cabarrou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	parsing(char *av, t_data *data)
{
	int	res;

	if (empty(av) != 0)
	{
		data->last_code = data->error_code;
		return (1);
	}
	if (all_spaces(av) == 0)
		return (1);
	if (syntax_check(av, data) != 0)
		return (1);
	res = tokenization(av, &data);
	if (res == MALLOC_ERROR)
	{
		ft_putstr("error during memory allocation\n", 2);
		return (MALLOC_ERROR);
	}
	else if (res != 0)
		return (1);
	return (0);
}
//tmp = data->chunks;
//while(tmp)
//{
//    printf("\nChunk\n");
//    printf("inputs : \n");
//    while(tmp->input)
//    {
//        printf("name .%s., mode : %i\n", tmp->input->name, tmp->input->mode);
//        tmp->input = tmp->input->next;
//    }
//    printf("outputs : \n");
//    while(tmp->output)
//    {
//        printf("name .%s., mode : %i\n", tmp->output->name,
//		tmp->output->mode);
//        tmp->output = tmp->output->next;
//    }
//    printf("cmd : \n");
//    while(tmp->cmd)
//    {
//        printf("name .%s.\n", tmp->cmd->name);
//        tmp->cmd = tmp->cmd->next;
//    }
//    tmp = tmp->next;
//}
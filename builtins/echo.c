/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:05:37 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/20 18:10:52 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

int	verif_flags_n(char *arg)
{
	int	i;

	i = 1;
	if (arg[0] != '-')
		return (0);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

void	manage_echo(t_cmd *cmd, t_general *g, int i, int flag)
{
	if (!cmd->args[1])
	{
		printf("\n");
		return ;
	}
	while (cmd->args[i] && verif_flags_n(cmd->args[i])) //a retest tous les cas
	{
		i++;
		flag = 1;
	}
	while (cmd->args[i])
	{
		printf("%s", cmd->args[i]);
		if (cmd->args[i + 1])
			printf(" ");
		i++;
	}
	if (flag != 1)
		printf("\n");
	g->status = 0;
}

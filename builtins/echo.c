/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:05:37 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/23 17:58:41 by nsmail           ###   ########.fr       */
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
		write(1, "\n", 1);
		return ;
	}
	while (cmd->args[i] && verif_flags_n(cmd->args[i]))
	{
		i++;
		flag = 1;
	}
	while (cmd->args[i])
	{
		write(1, cmd->args[i], ft_strlen(cmd->args[i]));
		if (cmd->args[i + 1])
			write(1, " ", 1);
		i++;
	}
	if (flag != 1)
		write(1, "\n", 1);
	g->status = 0;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:49:51 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/20 18:03:20 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

void	freeandexit(t_general *g, unsigned char n)
{
	g->status = n;
	free_all_final(g);
	exit(n);
}

void	manage_exit(t_cmd *cmd, t_general *g)
{
	t_satoi	res;

	if (!cmd->args[1])
		freeandexit(g, 0);
	res = ps_atoi(cmd->args[1]);
	if (ft_isalpha(cmd->args[1][0]) || res.err_code == -1)
	{
		ft_putstr_fd("exit\nbash: exit: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		freeandexit(g, 2);
	}
	if (res.err_code != -1)
	{
		if (cmd->args[2])
		{
			ft_putstr_fd("exit\nbash: exit: too many argument\n", 2);
			g->status = 1;
			return ;
		}
		else
			freeandexit(g, (unsigned char)res.val % 256);
	}
}

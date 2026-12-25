/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 18:09:45 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/23 18:42:13 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

void	exec_built_in(t_cmd *cmd, t_general *g)
{
	if (!ft_strcmp(cmd->args[0], "pwd"))
		print_pwd(cmd, g);
	if (!ft_strcmp(cmd->args[0], "env"))
		print_env(cmd, g);
	if (!ft_strcmp(cmd->args[0], "exit"))
		manage_exit(cmd, g);
	if (!ft_strcmp(cmd->args[0], "echo"))
		manage_echo(cmd, g, 1, 0);
	if (!ft_strcmp(cmd->args[0], "cd"))
		move_cd(cmd, g, 0);
	if (!ft_strcmp(cmd->args[0], "export"))
		do_export(cmd, g);
	if (!ft_strcmp(cmd->args[0], "unset"))
		do_unset(cmd, g);
	restore_std(g);
	return ;
}

void	save_std(t_cmd *cmd, t_general *g)
{
	if (!is_built_in(cmd))
		return ;
	g->ft_in = dup(STDIN_FILENO);
	g->ft_out = dup(STDOUT_FILENO);
}

void	restore_std(t_general *g)
{
	if (g->ft_in != -1)
	{
		dup2(g->ft_in, STDIN_FILENO);
		close(g->ft_in);
		g->ft_in = -1;
	}
	if (g->ft_out != -1)
	{
		dup2(g->ft_out, STDOUT_FILENO);
		close(g->ft_out);
		g->ft_out = -1;
	}
}

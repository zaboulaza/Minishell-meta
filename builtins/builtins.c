/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 18:09:45 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/20 18:35:48 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"


void	exec_built_in(t_cmd *cmd, t_general *g)
{

	if (!ft_strcmp(cmd->args[0], "pwd"))
		print_pwd(cmd);
	if (!ft_strcmp(cmd->args[0], "env"))
		print_env(cmd, g);
	if (!ft_strcmp(cmd->args[0], "exit"))
		manage_exit(cmd, g);
	if (!ft_strcmp(cmd->args[0], "echo"))
		manage_echo(cmd);
	if (!ft_strcmp(cmd->args[0], "cd"))
		move_cd(cmd, g);
	if (!ft_strcmp(cmd->args[0], "export"))
		do_export(cmd, g);
	if (!ft_strcmp(cmd->args[0], "unset"))
		do_unset(cmd, g);
	dup2(g->ft_in, STDIN_FILENO);
	dup2(g->ft_out, STDOUT_FILENO);
	return ;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_verif_parent.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 20:58:24 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/22 17:41:09 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

int	last_verif_parent(t_cmd *cmd)
{
	t_cmd	*cmd_;
	char	*old;

	cmd_ = cmd;
	while (cmd_)
	{
		if (cmd_->next && cmd_->type == CMD && cmd_->next->type == SUBSHELL)
		{
			ft_putstr_fd("error: CMD cannot be followed by SUBSHELL\n", 2);
			return (1);
		}
		else if (cmd_->next && cmd_->type == SUBSHELL
			&& cmd_->next->type == CMD)
			return (printf("error: SUBSHELL cannot be followed by CMD\n"), 1);
		if (cmd_->type == SUBSHELL)
		{
			old = cmd_->args[0];
			cmd_->args[0] = ft_substr(old, 0, ft_strlen(old) - 1);
			free(old);
		}
		cmd_ = cmd_->next;
	}
	return (0);
}

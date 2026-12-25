/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:53:49 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/22 16:16:35 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

char	*get_env_value(t_general *g, const char *key)
{
	t_env	*tmp;

	tmp = g->envlst;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

void	print_env(t_cmd *cmds, t_general *g)
{
	t_env	*current;

	if (cmds->args[1] && ft_strcmp(cmds->args[1], "env"))
	{
		ft_putstr_fd("env: ", 2);
		ft_putstr_fd(cmds->args[1], 2);
		ft_putstr_fd(": no such file or directory\n", 2);
		g->status = 127;
		return ;
	}
	current = g->envlst;
	while (current)
	{
		if (current->key && current->value)
		{
			ft_putstr_fd(current->key, 1);
			ft_putchar_fd('=', 1);
			ft_putendl_fd(current->value, 1);
		}
		current = current->next;
	}
	g->status = 0;
}

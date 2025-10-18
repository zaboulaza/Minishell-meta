/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:53:49 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/18 22:49:36 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

void	print_env(t_cmd *cmds, t_general *g)
{
	t_env	*current;

	if (cmds->args[1] && ft_strcmp(cmds->args[1], "env"))
	{
		ft_putstr_fd("env: ", 2);
		ft_putstr_fd(cmds->args[1], 2);
		ft_putstr_fd(": no such file or directory\n", 2);
		//return (127);
		return ;
	}
	current = g->envlst;
	while (current) {
		if (current->key && current->value) {
			printf("%s=%s\n", current->key, current->value);	
			current = current->next;
		}
	}
}
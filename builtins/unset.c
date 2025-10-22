/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:47:10 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/21 18:43:55 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

int	unset_one(t_env **envlst, const char *key, t_general *g)
{
	t_env	*cur;
	t_env	*prev;

	if (!envlst || !*envlst || !key)
		return (-1);
	cur = *envlst;
	prev = NULL;
	while (cur)
	{
		if (ft_strcmp(cur->key, key) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				*envlst = cur->next;
			g->status = 0;
			return (free(cur->key), free(cur->value), free(cur), 0);
		}
		prev = cur;
		cur = cur->next;
	}
	ft_putstr_fd((char *)key, 2);
	ft_putstr_fd(": not a valid identifier\n", 2);
	return (g->status = 1, 1);
}

void	do_unset(t_cmd *cmd, t_general *g)
{
	int	i;

	if (!cmd || !cmd->args || !g || !g->envlst)
		return ;
	i = 1;
	while (cmd->args[i])
	{
		unset_one(&g->envlst, cmd->args[i], g);
		i++;
	}
}

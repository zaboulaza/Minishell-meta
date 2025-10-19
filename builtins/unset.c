/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:47:10 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/19 06:47:15 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

static void	unset_one(t_env **envlst, const char *key)
{
	t_env	*cur;
	t_env	*prev;

	if (!envlst || !*envlst || !key)
		return ;
	cur = *envlst;
	prev = NULL;
	while (cur)
	{
		if (strcmp(cur->key, key) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				*envlst = cur->next;
			free(cur->key);
			free(cur->value);
			free(cur);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
	ft_putstr_fd((char *)key, 2);
	ft_putstr_fd(": not a valid identifier\n", 2);
}

void	do_unset(t_cmd *cmd, t_general *g)
{
	int	i;

	if (!cmd || !cmd->args || !g || !g->envlst)
		return ;
	i = 1;
	while (cmd->args[i])
	{
		unset_one(&g->envlst, cmd->args[i]);
		i++;
	}
}

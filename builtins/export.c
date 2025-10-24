/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:48:24 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/24 18:39:18 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

t_env	*new_exp_node(const char *key, const char *value)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	node->value = NULL;
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
			return (free(node->key), free(node), NULL);
	}
	node->next = NULL;
	return (node);
}

t_env	*find_env(t_env *envlst, const char *key)
{
	while (envlst)
	{
		if (ft_strcmp(envlst->key, key) == 0)
			return (envlst);
		envlst = envlst->next;
	}
	return (NULL);
}

int	set_env_var(t_env **envlst, const char *key, const char *value)
{
	t_env	*found;
	t_env	*tmp;

	found = find_env(*envlst, key);
	if (found)
	{
		free(found->value);
		found->value = NULL;
		if (value)
		{
			found->value = ft_strdup(value);
			if (!found->value)
				return (1);
		}
		return (0);
	}
	tmp = new_exp_node(key, value);
	if (!tmp)
		return (1);
	tmp->next = *envlst;
	*envlst = tmp;
	return (0);
}

int	check_arg(const char *arg)
{
	if (arg[0] >= '0' && arg[0] <= '9')
	{
		ft_putstr_fd("export: ", 2);
		ft_putstr_fd((char *)arg, 2);
		ft_putstr_fd(": not a valid identifier\n", 2);
		return (1);
	}
	if (ft_strchr(arg + 1, '-') || ft_strchr(arg + 1, '_'))
	{
		ft_putstr_fd("export: ", 2);
		ft_putstr_fd((char *)arg, 2);
		ft_putstr_fd(": not a valid identifier\n", 2);
		return (1);	
	}
	return (0);
}

int	parse_export_arg(const char *arg, char **key, char **value)
{
	char	*eq;

	if (check_arg(arg))
		return (1);
	eq = ft_strchr(arg, '=');
	if (eq)
	{
		*key = ft_strndup(arg, eq - arg);
		if (!*key)
			return (1);
		*value = ft_strdup(eq + 1);
		if (!*value)
			return (free(*key), 1);
	}
	else
	{
		*key = ft_strdup(arg);
		if (!*key)
			return (1);
		*value = NULL;
	}
	return (0);
}

void	do_export(t_cmd *cmd, t_general *g)
{
	int		i;
	char	*key;
	char	*value;

	if (!cmd || !cmd->args || !g)
		return ;
	if (!cmd->args[1])
		print_export(g->envlst);
	i = 1;
	while (cmd->args[i])
	{
		key = NULL;
		value = NULL;
		if (!parse_export_arg(cmd->args[i], &key, &value))
		{
			set_env_var(&g->envlst, key, value);
			free(key);
			free(value);
			g->status = 0;
		}
		else
			g->status = 1;
		i++;
	}
}

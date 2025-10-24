/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 13:20:13 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/24 18:26:29 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

void	err_cd(t_cmd *cmd, t_general *g, int flag)
{
	if (flag == 1)
	{
		if (!g->pwd->prev)
		{
			g->status = 1;
			ft_putstr_fd("cd: OLDPWD not set\n", 2);
		}
		else
			perror("cd");
	}
	else
	{
		g->status = 1;
		ft_putstr_fd("cd: no such file or directory: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd("\n", 2);
	}
}

void	change_cd(t_general *g, int flag)
{
	if (flag == 1)
	{
		printf("%s\n", g->pwd->prev);
		if (g->pwd->prev)
			free(g->pwd->prev);
		g->pwd->prev = g->pwd->tmp;
		g->pwd->tmp = NULL;
		if (g->pwd->new)
			free(g->pwd->new);
		g->pwd->new = ft_strdup(g->pwd->prev);
		g->status = 0;
	}
	if (flag == 2)
	{
		if (g->pwd->prev)
			free(g->pwd->prev);
		g->pwd->prev = g->pwd->tmp;
		g->pwd->tmp = NULL;
		if (g->pwd->new)
			free(g->pwd->new);
		g->pwd->new = getcwd(NULL, 0);
		g->status = 0;
	}
}

void	cd_home(t_general *g)
{
	char	*home;

	home = get_env_value(g, "HOME");
	if (!home)
	{
		ft_putstr_fd("cd: HOME not set\n", 2);
		if (g->pwd->tmp)
			free(g->pwd->tmp);
		(1 && (g->pwd->tmp = NULL, g->status = 1));
		return ;
	}
	if (chdir(home) != 0)
	{
		perror("cd");
		if (g->pwd->tmp)
			free(g->pwd->tmp);
		(1 && (g->pwd->tmp = NULL, g->status = 1));
		return ;
	}
	if (g->pwd->prev)
		free(g->pwd->prev);
	(1 && (g->pwd->prev = g->pwd->tmp, g->pwd->tmp = NULL, g->status = 0));
	if (g->pwd->new)
		free(g->pwd->new);
	g->pwd->new = ft_strdup(g->pwd->prev);
}

void	cd_change_dir(t_cmd *cmd, t_general *g, int i)
{
	if (i == 2)
	{
		if (!chdir(cmd->args[1]))
			change_cd(g, i);
		else
		{
			err_cd(cmd, g, i);
			if (g->pwd->tmp)
				free(g->pwd->tmp);
			g->pwd->tmp = NULL;
		}
	}
	if (i == 1)
	{
		if (g->pwd->prev && !chdir(g->pwd->prev))
			change_cd(g, i);
		else
		{
			err_cd(cmd, g, i);
			if (g->pwd->tmp)
				free(g->pwd->tmp);
			g->pwd->tmp = NULL;
		}
	}
}

void	move_cd(t_cmd *cmd, t_general *g, int i)
{
	while (cmd->args[i])
		i++;
	if (i > 2)
	{
		ft_putstr_fd("cd: too many arguments\n", 2);
		g->status = 1;
		return ;
	}
	if (!g->pwd)
	{
		g->pwd = malloc(sizeof(t_pwd));
		if (!g->pwd)
			return ;
		ft_memset(g->pwd, 0, sizeof(t_pwd));
	}
	g->pwd->tmp = getcwd(NULL, 0);
	if (!g->pwd->tmp)
		return ;
	if (i == 1 || !ft_strcmp(cmd->args[1], "--") || !ft_strcmp(cmd->args[1],
			"~"))
		cd_home(g);
	else if (i <= 2 && !ft_strcmp(cmd->args[1], "-"))
		cd_change_dir(cmd, g, 1);
	else if (i <= 2)
		cd_change_dir(cmd, g, 2);
}

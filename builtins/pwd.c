/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:50:20 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/22 16:17:15 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

char	has_option(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] == '-')
		i++;
	if (ft_isalpha(line[i]) && i == 1)
		return (line[i]);
	else if (i > 1)
		return ('-');
	return (0);
}

int	print_pwd(t_cmd *cmd, t_general *g)
{
	char	*pwd;
	char	result;

	result = has_option(cmd->args[1]);
	if (!result)
	{
		pwd = getcwd(NULL, 0);
		if (!pwd)
			return (perror("pwd"), g->status = 1, 0);
		ft_putendl_fd(pwd, 1);
		return (free(pwd), g->status = 0, 0);
	}
	else
	{
		ft_putstr_fd("pwd: bad option: -", 2);
		ft_putchar_fd(result, 2);
		ft_putstr_fd("\n", 2);
		g->status = 2;
	}
	return (0);
}

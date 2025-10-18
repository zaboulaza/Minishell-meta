/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:05:37 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/18 21:16:21 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

 #include "../mini.h"

int	verif_flags_n(char *arg)
{
	int	i;

	i = 1;
	if (arg[0] != '-')
		return (0);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	manage_echo(t_cmd *cmd)
{
	int	i;
	int	flag;

	flag = 0;
	i = 1;
	if (!cmd->args[1])
		return (printf("\n"), 0);
	if (verif_flags_n(cmd->args[1]))
	{
		i++;
		flag = 1;
	}
	// if (!cmd->args[i])
	// 	return (0);
	while (cmd->args[i])
	{
		printf("%s", cmd->args[i]);
		if (cmd->args[i + 1])
			printf(" ");
		i++;
	}
	if (flag != 1)
		printf("\n");
	return (0);
}

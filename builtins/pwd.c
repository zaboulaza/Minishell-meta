/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 06:50:20 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/19 06:52:18 by nsmail           ###   ########.fr       */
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

int	print_pwd(t_cmd *cmd)
{
	char	*pwd;
	char	result;

	result = has_option(cmd->args[1]);
	if (!result)
	{
		pwd = getcwd(NULL, 0);
		printf("%s\n", pwd);
		free(pwd);
		return (0);
	}
	else
		return (printf("pwd: bad option: -%c\n", result), 2);
	return (0);
}

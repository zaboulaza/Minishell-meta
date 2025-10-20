/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 17:21:10 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/20 16:12:24 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

t_satoi	ps_atoi(char *str)
{
	t_satoi	res;
	int		i;
	int		sign;

	res = (t_satoi){0};
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (res.err_code = -1, res);
		res.val *= 10;
		res.val += str[i] - '0';
		i++;
	}
	if ((res.val * sign) > LLONG_MAX || (res.val * sign) < LLONG_MIN)
		return (res.err_code = -1, res);
	return (res.val *= sign, res);
}

void	print_export(t_env *env)
{
	while (env)
	{
		printf("export %s", env->key);
		if (env->value)
			printf("=\"%s\"", env->value);
		printf("\n");
		env = env->next;
	}
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((int)((unsigned char)s1[i] - (unsigned char)s2[i]));
}

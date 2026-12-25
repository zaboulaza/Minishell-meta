/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 17:21:10 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/24 18:46:57 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

char	*ft_strndup(const char *s, size_t size)
{
	size_t	i;
	char	*sdup;

	i = 0;
	sdup = malloc(size + 1);
	if (!sdup)
		return (NULL);
	while (i < size)
	{
		sdup[i] = s[i];
		i++;
	}
	sdup[i] = '\0';
	return (sdup);
}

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
		ft_putstr_fd("export ", 1);
		ft_putstr_fd(env->key, 1);
		if (env->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(env->value, 1);
			ft_putchar_fd('"', 1);
		}
		ft_putchar_fd('\n', 1);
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

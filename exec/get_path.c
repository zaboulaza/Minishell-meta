/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 16:29:54 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/22 16:15:59 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

int	ft_envsize(t_env *lst)
{
	int	compt;

	if (lst == NULL)
		return (0);
	compt = 0;
	while (lst->next != 0)
	{
		lst = lst->next;
		compt++;
	}
	return (compt);
}

char	*ft_strjoin3(const char *s1, const char *s2, const char *s3)
{
	char	*res;
	size_t	len1;
	size_t	len2;
	size_t	len3;

	if (!s1 || !s2 || !s3)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	len3 = ft_strlen(s3);
	res = malloc(len1 + len2 + len3 + 1);
	if (!res)
		return (NULL);
	ft_strlcpy(res, s1, len1 + 1);
	ft_strlcat(res, s2, (len1 + len2 + 1));
	ft_strlcat(res, s3, (len1 + len2 + len3 + 1));
	return (res);
}

char	**lst_to_envp(t_env *lst)
{
	int		i;
	int		size;
	char	**envp;

	i = 0;
	size = ft_envsize(lst);
	envp = malloc(sizeof(char *) * (size + 2));
	if (!envp)
		return (NULL);
	while (lst)
	{
		envp[i] = ft_strjoin3(lst->key, "=", lst->value);
		lst = lst->next;
		i++;
	}
	envp[i] = NULL;
	return (envp);
}

void	get_path(t_general *g, int i)
{
	char	**paths;
	t_env	*current;

	current = g->envlst;
	g->path = NULL;
	while (current != NULL)
	{
		if (ft_strcmp(current->key, "PATH") == 0)
			break ;
		current = current->next;
	}
	if (!current || !current->value)
		return ;
	paths = ft_split(current->value, ':');
	i = -1;
	while (paths[++i])
		paths[i] = ft_strjoin(paths[i], "/");
	g->path = paths;
}

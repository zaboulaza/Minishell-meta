/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 13:24:27 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/24 14:31:58 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

volatile sig_atomic_t	g_signal_status = 0;

static void	print_quit(t_general *g)
{
	if (g->signaled == 128 + SIGQUIT)
		ft_putstr_fd("Quit (core dumped)\n", 2);
	if (g->signaled == 128 + SIGINT)
		ft_putstr_fd("\n", 2);
}

int	main_norme(t_general *g)
{
	(1 && (g->node = NULL, g->cmd = NULL, g->signaled = 0,
			g_signal_status = 0));
	(1 && (ft_signal(), g->one_line = readline("\033[34;01mmini ✗\033[00m ")));
	if (g_signal_status != 0)
	{
		g->status = g_signal_status;
		free(g->one_line);
		g->one_line = NULL;
		return (1);
	}
	return (0);
}

int	main_norme1(t_general *g, int ac, char **av, char **env)
{
	(1 && (creat_struct(g, ac, av, env), g->envlst = env_to_envlst(env)));
	if (!g->envlst)
		return (1);
	return (0);
}

int	main(int ac, char **av, char **env)
{
	t_general	g;

	if (main_norme1(&g, ac, av, env) == 1)
		return (perror("env_to_envlst"), 1);
	while (1)
	{
		if (main_norme(&g))
			continue ;
		if (!g.one_line)
			return (printf("exit\n"), free_all_final(&g), 0);
		if (is_blank_line(g.one_line))
		{
			free_all(&g);
			continue ;
		}
		add_history(g.one_line);
		if (parsing_general(&g, &g.tmp) || (!g.cmd
				|| exec(init_ast(g.cmd, false), &g)))
		{
			free_all(&g);
			continue ;
		}
		(print_quit(&g), free_all(&g));
	}
	return (0);
}

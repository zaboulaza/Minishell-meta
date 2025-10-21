/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 13:24:27 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/21 16:24:12 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

volatile sig_atomic_t g_signal_status = 0;

static void print_quit(t_general *g)
{
	if (g->signaled == 128 + SIGQUIT)
		ft_putstr_fd("Quit (core dumped)\n", 2);
	if (g->signaled == 128 + SIGINT)
		ft_putstr_fd("\n", 2);
}

int main(int ac, char **av, char **env)
{
	t_general g;

	(1 && (creat_struct(&g, ac, av, env), g.envlst = env_to_envlst(env)));
	if (!g.envlst)
		return (perror("env_to_envlst"), 1);
	while (1)
	{
		printf("g->status 1 = %d\n", g.status);
		g.ft_out = dup(STDOUT_FILENO);
		g.ft_in = dup(STDIN_FILENO);
		(1 && (g.node = NULL, g.cmd = NULL, g.signaled = 0));
		g_signal_status = 0;
		(1 && (ft_signal(), g.one_line = readline("mini ✗ ")));
		printf("g->status 4 = %d\n", g.status);
		g.status = g_signal_status;
		if (!g.one_line)
			return (printf("exit\n"), free_all_final(&g), 0);
		if (is_blank_line(g.one_line))
		{
			free_all(&g);
			continue;
		}
		add_history(g.one_line);
		printf("g->status 4 = %d\n", g.status);
		if (parsing_general(&g, &g.tmp) || exec(init_ast(g.cmd, false), &g))
			return (free_all_final(&g), 1);
		print_quit(&g);
		free_all(&g);
		printf("g->status 2 = %d\n", g.status);
	}
	return (0);
}

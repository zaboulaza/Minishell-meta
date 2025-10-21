/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 13:24:27 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/21 17:51:26 by nsmail           ###   ########.fr       */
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

static void	init_loop(t_general *g)
{
	(1 && (g->ft_out = dup(STDOUT_FILENO), g->ft_in = dup(STDIN_FILENO)));
	(1 && (g->node = NULL, g->cmd = NULL, g->signaled = 0));
	g_signal_status = 0;
}

static int	process_line(t_general *g)
{
	if (g_signal_status != 0)
		return (g->status = g_signal_status, 0);
	if (!g->one_line)
		return (printf("exit\n"), free_all_final(g), 1);
	if (is_blank_line(g->one_line))
		return (free_all(g), 0);
	add_history(g->one_line);
	if (parsing_general(g, &g->tmp) || exec(init_ast(g->cmd, false), g))
		return (free_all_final(g), 1);
	return (print_quit(g), free_all(g), 0);
}

int	main(int ac, char **av, char **env)
{
	t_general	g;

	(1 && (creat_struct(&g, ac, av, env), g.envlst = env_to_envlst(env)));
	if (!g.envlst)
		return (perror("env_to_envlst"), 1);
	while (1)
	{
		init_loop(&g);
		(1 && (ft_signal(), g.one_line = readline("mini ✗ ")));
		if (process_line(&g))
			return (1);
	}
	return (0);
}

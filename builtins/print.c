/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 16:54:01 by lchapot           #+#    #+#             */
/*   Updated: 2025/10/18 22:50:15 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

 #include "../mini.h"

void print_export(t_env *env)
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


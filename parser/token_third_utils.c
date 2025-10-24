/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_third_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchapot <lchapot@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:14:29 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/24 14:01:21 by lchapot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

t_node	*next_step_norm_cmd(t_node *node)
{
	int	count;

	count = 1;
	node = node->next;
	while (node && count > 0)
	{
		if (node->type == OPEN_PAREN)
			count++;
		else if (node->type == CLOSE_PAREN)
			count--;
		node = node->next;
	}
	while (node && (node->type >= REDIR_IN && node->type <= HEREDOC))
		node = node->next->next;
	return (node);
}

int	find_cmd_type(t_node *node)
{
	if (node->type == WORD)
		return (CMD);
	else if (node->type == OPEN_PAREN)
		return (SUBSHELL);
	else if (node->type == PIPE)
		return (PIPE);
	else if (node->type == OR)
		return (OR);
	else if (node->type == AND)
		return (AND);
	return (100);
}

// char	**find_arg(t_cmd *cmd, t_node *node, t_tmp **tmp)
// {
// 	char	**arg;
// 	t_tmp	*cur;

// 	if (node->type >= REDIR_IN && node->type <= HEREDOC)
// 	{
// 		while (node && (node->type >= REDIR_IN && node->type <= HEREDOC))
// 		{
// 			if (add_to_tmp_liste(node, tmp))
// 				return (NULL);
// 			node = node->next->next;
// 			cur = *tmp;
// 		}
// 		if (!node || (node->type >= PIPE && node->type <= AND))
// 			find_arg_norm3(cmd, tmp, cur);
// 	}
// 	else if (cmd->type != CMD && cmd->type != SUBSHELL)
// 		return (NULL);
// 	else if (node->type == WORD)
// 	{
// 		arg = find_arg_norm(cmd, node, tmp);
// 		return (arg);
// 	}
// 	else if (cmd->type == SUBSHELL)
// 		return (find_arg_norm_parent(node, cmd, tmp));
// 	return (NULL);
// }

bool	is_operator_type(int type)
{
	return (type == PIPE || type == OR || type == AND);
}

char	**find_arg(t_cmd *cmd, t_node *node)
{
	return (find_arg_norm(cmd, node));
}

char	**find_arg_norm_parent(t_node *node, t_cmd *cmd, t_tmp **tmp)
{
	char	**arg;
	int		count;

	count = find_arg_norm_parent2(node);
	arg = malloc(sizeof(char *) * 2);
	arg[0] = ft_strdup("");
	if (tmp)
		handle_tmp_and_set_type(cmd, tmp);
	node = process_parent_content(node, arg, count);
	arg[1] = NULL;
	while (node && (node->type >= REDIR_IN && node->type <= HEREDOC))
	{
		if (add_to_files_liste(cmd, node))
			return (free(arg[0]), free(arg), NULL);
		node = node->next->next;
	}
	return (arg);
}

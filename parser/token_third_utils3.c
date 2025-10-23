/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_third_utils3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsmail <nsmail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 23:48:31 by nsmail            #+#    #+#             */
/*   Updated: 2025/10/24 00:05:19 by nsmail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mini.h"

int	add_to_files_liste(t_cmd *cmd, t_node *node)
{
	t_files	*new;
	t_files	*tmp;

	new = new_files(node);
	if (!new)
		return (1);
	if (cmd->files == NULL)
		cmd->files = new;
	else
	{
		tmp = cmd->files;
		while (tmp->next != NULL)
			tmp = tmp->next;
		tmp->next = new;
	}
	return (0);
}

t_files	*new_files(t_node *node)
{
	t_files	*file;

	file = malloc(sizeof(t_files));
	if (!file)
		return (NULL);
	ft_bzero(file, sizeof(t_files));
	file->mode = node->type;
	file->path = ft_strdup(node->next->content);
	if (node->type == HEREDOC)
	{
		file->heredoc_content = heredoc_content(node->next->content);
		if (!file->heredoc_content)
		{
			free(file->path);
			free(file);
			return (NULL);
		}
	}
	file->next = NULL;
	return (file);
}

char	**find_arg_norm(t_cmd *cmd, t_node *node)
{
	char	*tmp;

	tmp = ft_strdup("");
	while (node != NULL && is_operator_type(node->type) == false)
	{
		if (node->type == WORD) {	
			tmp = ft_strjoin_(tmp, node->content);
			node = node->next;
		}
		else if (node->type >= REDIR_IN && node->type <= HEREDOC) {
			if (add_to_files_liste(cmd, node) == EXIT_FAILURE)
				return (free(tmp), NULL);
			node = node->next->next;
		}
		else
		{
			ft_putstr_fd("minishell: syntax error ", STDERR_FILENO);
			ft_putstr_fd("near unexpected token `('", STDERR_FILENO);
			return (free(tmp), NULL);
		}
	}
	cmd->args = ft_split_(tmp, ' ');
	if (!cmd->args)
		return (free(tmp), NULL);
	free(tmp);
	return (cmd->args);
}

int	add_to_tmp_liste(t_node *node, t_tmp **tmp)
{
	t_tmp	*new;
	t_tmp	*temp;

	new = new_tmp(node);
	if (!new)
		return (1);
	if (*tmp == NULL)
		*tmp = new;
	else
	{
		temp = *tmp;
		while (temp->next != NULL)
			temp = temp->next;
		temp->next = new;
	}
	return (0);
}

t_tmp	*new_tmp(t_node *node)
{
	t_tmp	*file;

	file = malloc(sizeof(t_tmp));
	if (!file)
		return (NULL);
	ft_bzero(file, sizeof(t_tmp));
	file->mode = node->type;
	file->path = ft_strdup(node->next->content);
	if (node->type == HEREDOC)
	{
		file->heredoc_content = heredoc_content(node->next->content);
		if (!file->heredoc_content)
		{
			free(file->path);
			free(file);
			return (NULL);
		}
	}
	file->next = NULL;
	return (file);
}

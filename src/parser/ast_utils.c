/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 14:08:21 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:31 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redir	*create_redir(t_type type, char *file, int quote)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = type;
	redir->file = file;
	redir->quote = quote;
	redir->next = NULL;
	return (redir);
}

void	add_redir(t_ast *node, t_redir *redir)
{
	t_redir	*cur;

	if (!node || !redir)
		return ;
	if (!node->redirs)
	{
		node->redirs = redir;
		return ;
	}
	cur = node->redirs;
	while (cur->next)
		cur = cur->next;
	cur->next = redir;
}

/*
** Reallocates args array for each addition (O(n) per call)
** Consider pre-counting args for better performance on large inputs
*/
void	add_arg(t_ast *node, char *arg)
{
	char	**new_args;
	int		count;

	if (!node || !arg)
		return ;
	count = 0;
	while (node->args && node->args[count])
		count++;
	new_args = malloc(sizeof(char *) * (count + 2));
	if (!new_args)
		return ;
	if (node->args)
		ft_memcpy(new_args, node->args, sizeof(char *) * count);
	new_args[count] = arg;
	new_args[count + 1] = NULL;
	free(node->args);
	node->args = new_args;
}

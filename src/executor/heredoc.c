/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 12:23:51 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:38 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Create pipe, read heredoc content into write end
** Return read end fd (or -1 on interrupt/error)
*/
static int	process_heredoc(char *delimiter, int quote, t_myshella *shell)
{
	int	pipefd[2];
	int	result;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (-1);
	}
	g_signal_status = 0;
	setup_signals_heredoc();
	result = read_heredoc_content(delimiter, pipefd[1], !quote, shell);
	close(pipefd[1]);
	setup_signals_interactive();
	if (result == -1 || g_signal_status != 0)
	{
		close(pipefd[0]);
		return (-1);
	}
	return (pipefd[0]);
}

/*
** Replace heredoc delimiter with pipe fd in redir->file
*/
static int	process_cmd_heredocs(t_ast *node, t_myshella *shell)
{
	t_redir	*redir;
	int		heredoc_fd;

	if (!node || node->type != NODE_CMD)
		return (0);
	redir = node->redirs;
	while (redir)
	{
		if (redir->type == DREDIR_IN)
		{
			heredoc_fd = process_heredoc(redir->file, redir->quote, shell);
			if (heredoc_fd == -1)
				return (-1);
			free(redir->file);
			redir->file = ft_itoa(heredoc_fd);
		}
		redir = redir->next;
	}
	return (0);
}

int	process_all_heredocs(t_ast *ast, t_myshella *shell)
{
	if (!ast)
		return (0);
	if (ast->type == NODE_PIPE)
	{
		if (process_all_heredocs(ast->left, shell) == -1)
			return (-1);
		if (process_all_heredocs(ast->right, shell) == -1)
			return (-1);
		return (0);
	}
	return (process_cmd_heredocs(ast, shell));
}

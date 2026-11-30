/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 14:00:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:35 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_heredoc_warning(char *delimiter)
{
	ft_putstr_fd("myshella: warning: here-document ", 2);
	ft_putstr_fd("delimited by end-of-file (wanted `", 2);
	ft_putstr_fd(delimiter, 2);
	ft_putendl_fd("')", 2);
}

static int	process_line_content(char *line, int write_fd, int expand,
		t_myshella *shell)
{
	char	*expanded_line;

	if (expand)
	{
		expanded_line = expand_vars_only(line, shell);
		if (expanded_line)
		{
			ft_putendl_fd(expanded_line, write_fd);
			free(expanded_line);
		}
		else
			ft_putendl_fd(line, write_fd);
	}
	else
		ft_putendl_fd(line, write_fd);
	free(line);
	return (0);
}

/*
** Read lines until delimiter or Ctrl+D (EOF)
** Expand variables if delimiter was not quoted
*/
int	read_heredoc_content(char *delimiter, int write_fd, int expand,
		t_myshella *shell)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (g_signal_status != 0)
		{
			if (line)
				free(line);
			return (-1);
		}
		if (!line)
		{
			print_heredoc_warning(delimiter);
			break ;
		}
		if (ft_strncmp(line, delimiter, ft_strlen(delimiter) + 1) == 0)
		{
			free(line);
			break ;
		}
		process_line_content(line, write_fd, expand, shell);
	}
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 18:23:55 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:48 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_redir_in(char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd("myshella: ", 2);
		perror(file);
		return (-1);
	}
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		close(fd);
		perror("dup2");
		return (-1);
	}
	close(fd);
	return (0);
}

static int	handle_redir_out(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		ft_putstr_fd("myshella: ", 2);
		perror(file);
		return (-1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		close(fd);
		perror("dup2");
		return (-1);
	}
	close(fd);
	return (0);
}

static int	handle_dredir_out(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		ft_putstr_fd("myshella: ", 2);
		perror(file);
		return (-1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		close(fd);
		perror("dup2");
		return (-1);
	}
	close(fd);
	return (0);
}

/*
** Heredoc: file field contains the pipe fd as string
*/
static int	handle_heredoc(char *fd_str)
{
	int	fd;

	fd = ft_atoi(fd_str);
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		close(fd);
		perror("dup2");
		return (-1);
	}
	close(fd);
	return (0);
}

int	apply_redirections(t_redir *redir)
{
	while (redir)
	{
		if (redir->type == REDIR_IN)
		{
			if (handle_redir_in(redir->file) == -1)
				return (-1);
		}
		else if (redir->type == REDIR_OUT)
		{
			if (handle_redir_out(redir->file) == -1)
				return (-1);
		}
		else if (redir->type == DREDIR_OUT)
		{
			if (handle_dredir_out(redir->file) == -1)
				return (-1);
		}
		else if (redir->type == DREDIR_IN)
		{
			if (handle_heredoc(redir->file) == -1)
				return (-1);
		}
		redir = redir->next;
	}
	return (0);
}

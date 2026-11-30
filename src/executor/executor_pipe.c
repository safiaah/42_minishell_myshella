/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_pipe.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 03:22:46 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:27 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_left_child(t_ast *node, int *pipefd, t_myshella *shell)
{
	int	status;

	shell->is_subshell = 1;
	setup_signals_child();
	close(pipefd[0]);
	dup2(pipefd[1], STDOUT_FILENO);
	close(pipefd[1]);
	status = execute(node->left, shell);
	clean_exit(shell, status);
}

static void	exec_right_child(t_ast *node, int *pipefd, t_myshella *shell)
{
	int	status;

	shell->is_subshell = 1;
	setup_signals_child();
	close(pipefd[1]);
	dup2(pipefd[0], STDIN_FILENO);
	close(pipefd[0]);
	status = execute(node->right, shell);
	clean_exit(shell, status);
}

static void	print_pipe_signals(int st_l, int st_r)
{
	if ((WIFSIGNALED(st_l) && WTERMSIG(st_l) == SIGINT)
		|| (WIFEXITED(st_l) && WEXITSTATUS(st_l) == 130)
		|| (WIFSIGNALED(st_r) && WTERMSIG(st_r) == SIGINT)
		|| (WIFEXITED(st_r) && WEXITSTATUS(st_r) == 130))
		write(1, "\n", 1);
	else if ((WIFSIGNALED(st_l) && WTERMSIG(st_l) == SIGQUIT)
		|| (WIFEXITED(st_l) && WEXITSTATUS(st_l) == 131)
		|| (WIFSIGNALED(st_r) && WTERMSIG(st_r) == SIGQUIT)
		|| (WIFEXITED(st_r) && WEXITSTATUS(st_r) == 131))
		write(1, "Quit (core dumped)\n", 19);
	else if (WIFSIGNALED(st_l) && WTERMSIG(st_l) == SIGPIPE)
		ft_putstr_fd("Broken pipe\n", 2);
}

/*
** Return right child status (pipe exit code = last command)
*/
static int	wait_pipe_children(pid_t left, pid_t right, t_myshella *shell)
{
	int	status_left;
	int	status_right;

	waitpid(left, &status_left, 0);
	waitpid(right, &status_right, 0);
	setup_signals_interactive();
	if (shell->is_subshell == 0)
		print_pipe_signals(status_left, status_right);
	if (WIFSIGNALED(status_right))
		return (128 + WTERMSIG(status_right));
	if (WIFEXITED(status_right))
		return (WEXITSTATUS(status_right));
	return (1);
}

int	execute_pipe(t_ast *node, t_myshella *shell)
{
	int		pipefd[2];
	pid_t	pid_left;
	pid_t	pid_right;

	if (pipe(pipefd) == -1)
		return (perror("pipe"), 1);
	setup_signals_exec();
	pid_left = fork();
	if (pid_left == -1)
		return (perror("fork"), 1);
	if (pid_left == 0)
		exec_left_child(node, pipefd, shell);
	pid_right = fork();
	if (pid_right == -1)
		return (perror("fork"), 1);
	if (pid_right == 0)
		exec_right_child(node, pipefd, shell);
	close(pipefd[0]);
	close(pipefd[1]);
	return (wait_pipe_children(pid_left, pid_right, shell));
}

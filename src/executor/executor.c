/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 11:41:08 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:32 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Save/restore stdin/stdout around builtin execution
** to avoid modifying parent shell's file descriptors
*/
static int	exec_builtin_with_redir(t_ast *node, t_myshella *shell)
{
	int	saved_stdin;
	int	saved_stdout;
	int	ret;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	if (apply_redirections(node->redirs) != 0)
	{
		dup2(saved_stdin, STDIN_FILENO);
		dup2(saved_stdout, STDOUT_FILENO);
		close(saved_stdin);
		close(saved_stdout);
		return (1);
	}
	if (node->args && node->args[0])
		ret = execute_builtin(node->args, shell);
	else
		ret = 0;
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return (ret);
}

static void	exec_child(t_ast *node, t_myshella *shell)
{
	char	*cmd_path;

	shell->is_subshell = 1;
	setup_signals_child();
	if (apply_redirections(node->redirs) != 0)
		clean_exit(shell, 1);
	cmd_path = find_command_path(node->args[0], shell);
	if (!cmd_path)
	{
		print_cmd_error(node->args[0], shell->envp);
		clean_exit(shell, get_cmd_error_code(node->args[0]));
	}
	execve(cmd_path, node->args, shell->envp);
	perror("execve");
	free(cmd_path);
	clean_exit(shell, 126);
}

/*
** Convert wait status to shell exit code (128+sig if signaled)
** Print newline for SIGINT, "Quit" message for SIGQUIT
*/
static int	wait_child(pid_t pid, t_myshella *shell)
{
	int	status;

	waitpid(pid, &status, 0);
	setup_signals_interactive();
	if (shell->is_subshell == 0)
	{
		if ((WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
			|| (WIFEXITED(status) && WEXITSTATUS(status) == 130))
			write(1, "\n", 1);
		else if ((WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
			|| (WIFEXITED(status) && WEXITSTATUS(status) == 131))
			write(1, "Quit (core dumped)\n", 19);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

static int	execute_cmd(t_ast *node, t_myshella *shell)
{
	pid_t	pid;

	if (!node)
		return (0);
	if ((!node->args || !node->args[0]) && !node->redirs)
		return (0);
	if ((!node->args || !node->args[0]) || is_builtin(node->args[0]))
		return (exec_builtin_with_redir(node, shell));
	setup_signals_exec();
	pid = fork();
	if (pid == -1)
		return (perror("fork"), 1);
	if (pid == 0)
		exec_child(node, shell);
	return (wait_child(pid, shell));
}

int	execute(t_ast *ast, t_myshella *shell)
{
	if (!ast)
		return (0);
	if (ast->type == NODE_PIPE)
		return (execute_pipe(ast, shell));
	return (execute_cmd(ast, shell));
}

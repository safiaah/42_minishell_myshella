/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 12:13:53 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:55 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Pipeline: lexer -> expander -> parser -> heredocs -> executor
** Exit codes: 2 (syntax error), 130 (heredoc interrupted by SIGINT)
*/
static void	process_line(char *line, t_myshella *shell)
{
	t_token	*tokens;
	t_ast	*ast;

	if (has_unclosed_quote(line))
	{
		shell->last_exit_status = 2;
		return ;
	}
	tokens = lexer(line);
	shell->current_tokens = tokens;
	expand_tokens(tokens, shell);
	ast = parse(tokens);
	shell->current_ast = ast;
	if (ast && process_all_heredocs(ast, shell) == 0)
		shell->last_exit_status = execute(ast, shell);
	else if (ast)
		shell->last_exit_status = 130;
	else if (tokens)
		shell->last_exit_status = 2;
	free_ast(ast);
	free_tokens(tokens);
	shell->current_tokens = NULL;
	shell->current_ast = NULL;
}

static void	handle_signal_status(t_myshella *shell)
{
	if (g_signal_status != 0)
	{
		shell->last_exit_status = g_signal_status;
		g_signal_status = 0;
	}
}

static void	shell_loop(t_myshella *shell)
{
	char	*line;

	while (1)
	{
		setup_signals_interactive();
		line = readline("myshella$> ");
		handle_signal_status(shell);
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		if (*line)
		{
			add_history(line);
			process_line(line, shell);
		}
		free(line);
	}
}

/*
** Option -c: execute command string directly (e.g., ./minishell -c "ls -la")
** default_path: internal PATH used when shell started without environment
*/
int	main(int argc, char **argv, char **envp)
{
	t_myshella	myshella;

	(void)argc;
	(void)argv;
	myshella.last_exit_status = 0;
	myshella.envp = copy_env(envp);
	myshella.is_subshell = 0;
	myshella.current_tokens = NULL;
	myshella.current_ast = NULL;
	if (!envp || !*envp)
		myshella.default_path = ft_strdup("/usr/local/sbin:/usr/local/bin:"
				"/usr/sbin:/usr/bin:/sbin:/bin");
	else
		myshella.default_path = NULL;
	if (!myshella.envp)
		return (1);
	if (argc >= 3 && !ft_strncmp(argv[1], "-c", 3))
		process_line(argv[2], &myshella);
	else
		shell_loop(&myshella);
	rl_clear_history();
	free(myshella.default_path);
	free_env(myshella.envp);
	return (myshella.last_exit_status);
}

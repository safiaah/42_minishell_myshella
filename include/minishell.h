/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 11:19:28 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:57:07 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_parsing_state
{
	NORMAL,
	IN_SINGLE_QUOTE,
	IN_DOUBLE_QUOTE
}								t_parsing_state;

typedef enum e_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	DREDIR_IN,
	DREDIR_OUT
}								t_type;

typedef struct s_token
{
	char						*value;
	t_type						type;
	int							quote;
	struct s_token				*next;
}								t_token;

typedef enum e_node_type
{
	NODE_CMD,
	NODE_PIPE
}								t_node_type;

typedef struct s_redir
{
	t_type						type;
	char						*file;
	int							quote;
	struct s_redir				*next;
}								t_redir;

typedef struct s_ast
{
	t_node_type					type;
	char						**args;
	t_redir						*redirs;
	struct s_ast				*left;
	struct s_ast				*right;
}								t_ast;

typedef struct s_myshella
{
	int							last_exit_status;
	char						**envp;
	char						*default_path;
	int							is_subshell;
	t_token						*current_tokens;
	t_ast						*current_ast;
}								t_myshella;

typedef struct s_expand_ctx
{
	char						*result;
	int							*j;
	t_myshella					*shell;
}								t_expand_ctx;

extern volatile sig_atomic_t	g_signal_status;

/* Signal Functions */
void							sigint_handler(int signum);
void							sigint_heredoc_handler(int signum);
void							setup_signals_interactive(void);
void							setup_signals_exec(void);
void							setup_signals_child(void);
void							setup_signals_heredoc(void);

/* Token Functions */
t_token							*create_token(char *value, t_type type);
void							append_token(t_token **tokens,
									t_token *new_token);
void							free_tokens(t_token *tokens);

/* Lexer Functions */
t_token							*lexer(char *input);
t_parsing_state					get_quote_state(char c,
									t_parsing_state current);
int								has_unclosed_quote(char *input);
int								is_operator(char c);
int								handle_double_op(t_token **tokens, char *input,
									int i);
void							handle_single_op(t_token **tokens, char c);

/* Expander Functions */
void							expand_tokens(t_token *tokens,
									t_myshella *shell);
char							*expand_vars_only(char *str, t_myshella *shell);
int								get_variable_len(char *str);
int								expand_and_append(char *str, int i,
									t_expand_ctx *ctx);
char							*retrieve_value(char *var_name,
									t_myshella *shell);
int								is_expansion_variable(char *str, int i);
int								expanded_var_len(char *str, int i,
									t_myshella *shell);
void							append_var_value(char **result, int *j,
									char *var_value);
void							process_token_expansion(t_token *tok,
									t_myshella *shell);
void							handle_word_expansion(t_token **cur_ptr,
									t_myshella *shell);
void							handle_tilde_expansion(t_token *cur,
									t_myshella *shell);
int								is_valid_var_char(char c);
int								calc_result_len(char *str, t_myshella *shell);
void							build_result(char *src, char *result,
									t_myshella *shell);
int								should_expand(char *str, int i,
									t_parsing_state state);
int								is_quote_char(char c, t_parsing_state state);
int								is_dollar_before_quote(char *s, int i,
									t_parsing_state state);
char							*remove_quotes(char *str);

/* Executor Functions */
int								execute(t_ast *ast, t_myshella *shell);
int								execute_pipe(t_ast *node, t_myshella *shell);
void							print_cmd_error(char *cmd, char **envp);
int								get_cmd_error_code(char *cmd);

/* Redirection Functions */
int								apply_redirections(t_redir *redir);

/* Heredoc Functions */
int								process_all_heredocs(t_ast *ast,
									t_myshella *shell);
int								read_heredoc_content(char *delimiter,
									int write_fd, int expand,
									t_myshella *shell);

/* Path Functions */
char							*find_command_path(char *cmd,
									t_myshella *shell);
char							*get_env_value(char *name, char **envp);
void							free_split(char **arr);

/* Builtin Functions */
int								is_builtin(char *cmd);
int								execute_builtin(char **args, t_myshella *shell);
int								builtin_echo(char **args);
int								builtin_cd(char **args, t_myshella *shell);
int								builtin_pwd(char **args, t_myshella *shell);
int								builtin_export(char **args, t_myshella *shell);
int								builtin_unset(char **args, t_myshella *shell);
int								builtin_env(t_myshella *shell);
int								builtin_exit(char **args, t_myshella *shell);

/* Environment Functions */
char							**copy_env(char **envp);
void							free_env(char **envp);
int								env_count(char **envp);
int								set_env_var(char *arg, t_myshella *shell);
int								is_valid_identifier(char *arg);
int								find_env_index(char **envp, char *name);

/* Cleanup Functions */
void							clean_exit(t_myshella *shell, int exit_code);
void							free_redir(t_redir *redir);
void							free_ast(t_ast *ast);

/* Parser Functions */
t_ast							*parse(t_token *tokens);
t_ast							*parse_pipeline(t_token **tokens);
t_ast							*parse_command(t_token **tokens);
int								syntax_error(t_token *tokens);
int								is_redir_type(t_type type);

/* AST Functions */
t_ast							*create_cmd_node(void);
t_ast							*create_pipe_node(t_ast *left, t_ast *right);
t_redir							*create_redir(t_type type, char *file,
									int quote);
void							add_redir(t_ast *node, t_redir *redir);
void							add_arg(t_ast *node, char *arg);

#endif

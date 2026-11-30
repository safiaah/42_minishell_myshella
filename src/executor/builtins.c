/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 02:09:21 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:22 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_colon_cmd(char *cmd)
{
	return (cmd && cmd[0] == ':' && cmd[1] == '\0');
}

static int	is_bang_cmd(char *cmd)
{
	return (cmd && cmd[0] == '!' && cmd[1] == '\0');
}

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (is_colon_cmd(cmd) || is_bang_cmd(cmd))
		return (1);
	if (ft_strncmp(cmd, "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd, "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd, "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd, "unset", 6) == 0)
		return (1);
	if (ft_strncmp(cmd, "env", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "exit", 5) == 0)
		return (1);
	return (0);
}

int	execute_builtin(char **args, t_myshella *shell)
{
	if (is_colon_cmd(args[0]))
		return (0);
	if (is_bang_cmd(args[0]))
		return (1);
	if (ft_strncmp(args[0], "echo", 5) == 0)
		return (builtin_echo(args));
	if (ft_strncmp(args[0], "cd", 3) == 0)
		return (builtin_cd(args, shell));
	if (ft_strncmp(args[0], "pwd", 4) == 0)
		return (builtin_pwd(args, shell));
	if (ft_strncmp(args[0], "export", 7) == 0)
		return (builtin_export(args, shell));
	if (ft_strncmp(args[0], "unset", 6) == 0)
		return (builtin_unset(args, shell));
	if (ft_strncmp(args[0], "env", 4) == 0)
		return (builtin_env(shell));
	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (builtin_exit(args, shell));
	return (1);
}

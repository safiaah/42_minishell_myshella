/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_pwd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/25 15:30:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:16 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Print PWD env first (preserves symlinks like bash)
** Fallback to getcwd if PWD is unset or invalid
*/
int	builtin_pwd(char **args, t_myshella *shell)
{
	char	cwd[4096];
	char	*pwd_env;

	if (args && args[1] && args[1][0] == '-')
	{
		ft_putstr_fd("minishell: pwd: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": invalid option", 2);
		return (2);
	}
	pwd_env = get_env_value("PWD", shell->envp);
	if (pwd_env)
	{
		ft_putendl_fd(pwd_env, 1);
		return (0);
	}
	if (getcwd(cwd, sizeof(cwd)))
	{
		ft_putendl_fd(cwd, 1);
		return (0);
	}
	ft_putstr_fd("pwd: error retrieving current directory: getcwd: "
		"cannot access parent directories: No such file or directory\n", 2);
	return (1);
}

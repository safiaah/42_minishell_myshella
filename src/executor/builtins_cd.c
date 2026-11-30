/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_cd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 18:30:59 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:00 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_getcwd_error(t_myshella *shell)
{
	char	cwd[4096];
	char	*temp;

	ft_putendl_fd("cd: error retrieving current directory: getcwd: "
		"cannot access parent directories: No such file or directory", 2);
	temp = get_env_value("PWD", shell->envp);
	if (temp)
	{
		cwd[0] = '\0';
		ft_strlcat(cwd, temp, sizeof(cwd));
		if (cwd[ft_strlen(cwd) - 1] != '/')
			ft_strlcat(cwd, "/", sizeof(cwd));
		ft_strlcat(cwd, "..", sizeof(cwd));
		temp = ft_strjoin("PWD=", cwd);
		set_env_var(temp, shell);
		free(temp);
	}
}

static void	update_pwd_vars(t_myshella *shell, char *oldpwd)
{
	char	cwd[4096];
	char	*temp;

	temp = ft_strjoin("OLDPWD=", oldpwd);
	set_env_var(temp, shell);
	free(temp);
	if (getcwd(cwd, sizeof(cwd)))
	{
		temp = ft_strjoin("PWD=", cwd);
		set_env_var(temp, shell);
		free(temp);
	}
	else
		handle_getcwd_error(shell);
}

static char	*get_cd_path(char **args, t_myshella *shell)
{
	char	*path;

	if (!args[1])
	{
		path = get_env_value("HOME", shell->envp);
		if (!path)
			ft_putendl_fd("myshella: cd: HOME not set", 2);
		return (path);
	}
	if (args[2])
	{
		ft_putendl_fd("myshella: cd: too many arguments", 2);
		return (NULL);
	}
	return (args[1]);
}

int	builtin_cd(char **args, t_myshella *shell)
{
	char	*path;
	char	oldpwd[4096];

	if (!getcwd(oldpwd, sizeof(oldpwd)))
		ft_strlcpy(oldpwd, "", sizeof(oldpwd));
	path = get_cd_path(args, shell);
	if (!path)
		return (1);
	if (!args[1] && *path == '\0')
		return (0);
	if (chdir(path) == -1)
	{
		ft_putstr_fd("myshella: cd: ", 2);
		perror(path);
		return (1);
	}
	update_pwd_vars(shell, oldpwd);
	return (0);
}

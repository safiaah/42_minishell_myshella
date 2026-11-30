/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 23:30:16 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:30 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Print appropriate error: directory, permission denied,
** no such file, or command not found (if PATH exists)
*/
void	print_cmd_error(char *cmd, char **envp)
{
	struct stat	st;

	ft_putstr_fd("myshella: ", 2);
	ft_putstr_fd(cmd, 2);
	if (ft_strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && S_ISDIR(st.st_mode))
			ft_putendl_fd(": Is a directory", 2);
		else if (stat(cmd, &st) == 0)
			ft_putendl_fd(": Permission denied", 2);
		else
			ft_putendl_fd(": No such file or directory", 2);
	}
	else if (!get_env_value("PATH", envp))
		ft_putendl_fd(": No such file or directory", 2);
	else
		ft_putendl_fd(": command not found", 2);
}

/*
** 126: permission denied / is directory, 127: not found
*/
int	get_cmd_error_code(char *cmd)
{
	struct stat	st;

	if (ft_strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0)
			return (126);
		return (127);
	}
	return (127);
}

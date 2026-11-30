/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 15:08:34 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:42 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*check_direct_path(char *cmd)
{
	struct stat	st;

	if (ft_strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && !S_ISDIR(st.st_mode)
			&& (st.st_mode & S_IXUSR))
			return (ft_strdup(cmd));
		return (NULL);
	}
	return (NULL);
}

static char	*build_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*full_path;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full_path = ft_strjoin(tmp, cmd);
	free(tmp);
	return (full_path);
}

static char	*search_in_paths(char **paths, char *cmd)
{
	int			i;
	char		*full_path;
	struct stat	st;

	i = -1;
	while (paths[++i])
	{
		full_path = build_path(paths[i], cmd);
		if (full_path && stat(full_path, &st) == 0 && (st.st_mode & S_IXUSR))
			return (free_split(paths), full_path);
		free(full_path);
	}
	free_split(paths);
	return (NULL);
}

char	*find_command_path(char *cmd, t_myshella *shell)
{
	char	*path_env;
	char	**paths;
	char	*full_path;

	if (!cmd || !*cmd)
		return (NULL);
	full_path = check_direct_path(cmd);
	if (full_path || ft_strchr(cmd, '/'))
		return (full_path);
	path_env = get_env_value("PATH", shell->envp);
	if (!path_env && shell->default_path)
		path_env = shell->default_path;
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	return (search_in_paths(paths, cmd));
}

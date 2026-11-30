/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 17:03:43 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:54:50 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_env_index(char **envp, char *name)
{
	int	i;
	int	len;

	len = ft_strlen(name);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], name, len) == 0 && (envp[i][len] == '='
			|| envp[i][len] == '\0'))
			return (i);
		i++;
	}
	return (-1);
}

static int	add_new_env(char *arg, t_myshella *shell)
{
	char	**new_env;
	int		count;
	int		i;

	count = env_count(shell->envp);
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return (1);
	i = -1;
	while (shell->envp[++i])
		new_env[i] = shell->envp[i];
	new_env[i] = ft_strdup(arg);
	new_env[i + 1] = NULL;
	free(shell->envp);
	shell->envp = new_env;
	return (0);
}

static int	update_env_var(char *arg, int idx, t_myshella *shell)
{
	if (ft_strchr(arg, '='))
	{
		free(shell->envp[idx]);
		shell->envp[idx] = ft_strdup(arg);
	}
	return (0);
}

int	set_env_var(char *arg, t_myshella *shell)
{
	int		idx;
	char	*name;
	char	*eq_pos;

	eq_pos = ft_strchr(arg, '=');
	if (eq_pos)
		name = ft_substr(arg, 0, eq_pos - arg);
	else
		name = ft_strdup(arg);
	idx = find_env_index(shell->envp, name);
	free(name);
	if (idx >= 0)
		return (update_env_var(arg, idx, shell));
	return (add_new_env(arg, shell));
}

int	is_valid_identifier(char *arg)
{
	int	i;

	if (!arg || (!ft_isalpha(arg[0]) && arg[0] != '_'))
		return (0);
	i = 1;
	while (arg[i] && arg[i] != '=')
	{
		if (!ft_isalnum(arg[i]) && arg[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 17:03:43 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:54:57 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_current_dir(void)
{
	char	cwd[1024];

	if (getcwd(cwd, sizeof(cwd)))
		return (ft_strdup(cwd));
	return (ft_strdup("."));
}

/*
** Create a default environment when none is provided
** Sets PWD, SHLVL=1, _=/usr/bin/env
** Note: PATH is stored separately in shell->default_path (not exported)
*/
static char	**create_default_env(void)
{
	char	**new_env;
	char	*cwd;
	char	*temp;

	new_env = malloc(sizeof(char *) * 4);
	if (!new_env)
		return (NULL);
	cwd = get_current_dir();
	temp = ft_strjoin("PWD=", cwd);
	new_env[0] = temp;
	free(cwd);
	new_env[1] = ft_strdup("SHLVL=1");
	new_env[2] = ft_strdup("_=/usr/bin/env");
	new_env[3] = NULL;
	return (new_env);
}

static int	copy_env_entries(char **new_env, char **envp, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		new_env[i] = ft_strdup(envp[i]);
		if (!new_env[i])
		{
			while (--i >= 0)
				free(new_env[i]);
			free(new_env);
			return (0);
		}
		i++;
	}
	return (1);
}

/*
** Increment SHLVL each time the shell is launched
** Special cases: if lvl < 0, reset to 0 then increment to 1
** If lvl >= 1000, display a warning and reset to 1 (bash behavior)
*/
static void	increment_shlvl(char **envp)
{
	int		i;
	int		lvl;
	char	*temp;

	i = -1;
	while (envp[++i])
	{
		if (ft_strncmp(envp[i], "SHLVL=", 6) == 0)
		{
			lvl = ft_atoi(envp[i] + 6);
			if (lvl < 0)
				lvl = -1;
			if (lvl++ >= 999)
			{
				printf("myshella: warning: shell level (%d) too high, "
					"resetting to 1\n", lvl);
				lvl = 1;
			}
			temp = ft_itoa(lvl);
			free(envp[i]);
			envp[i] = ft_strjoin("SHLVL=", temp);
			free(temp);
			return ;
		}
	}
}

char	**copy_env(char **envp)
{
	int		count;
	char	**new_env;

	if (!envp || !*envp)
		return (create_default_env());
	count = 0;
	while (envp[count])
		count++;
	new_env = malloc(sizeof(char *) * (count + 1));
	if (!new_env)
		return (NULL);
	if (!copy_env_entries(new_env, envp, count))
		return (NULL);
	new_env[count] = NULL;
	increment_shlvl(new_env);
	return (new_env);
}

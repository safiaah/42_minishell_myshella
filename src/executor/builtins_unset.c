/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 02:17:31 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:19 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	remove_env_at(char **envp, int idx)
{
	int	j;

	free(envp[idx]);
	j = idx;
	while (envp[j + 1])
	{
		envp[j] = envp[j + 1];
		j++;
	}
	envp[j] = NULL;
}

static void	print_unset_error(char *arg)
{
	ft_putstr_fd("minishell: unset: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
}

static void	unset_var(char *arg, t_myshella *shell)
{
	int	idx;

	if (ft_strncmp(arg, "PATH", 5) == 0 && shell->default_path)
	{
		free(shell->default_path);
		shell->default_path = NULL;
	}
	idx = find_env_index(shell->envp, arg);
	if (idx >= 0)
		remove_env_at(shell->envp, idx);
}

int	builtin_unset(char **args, t_myshella *shell)
{
	int	i;
	int	ret;

	ret = 0;
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]) || ft_strchr(args[i], '='))
		{
			print_unset_error(args[i]);
			ret = 1;
		}
		else if (ft_strncmp(args[i], "_", 2) != 0)
			unset_var(args[i], shell);
		i++;
	}
	return (ret);
}

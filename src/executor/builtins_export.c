/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 14:34:08 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:13 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	env_count(char **envp)
{
	int	count;

	count = 0;
	while (envp[count])
		count++;
	return (count);
}

static void	sort_env(char **sorted, int count)
{
	int		i;
	int		j;
	char	*temp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (ft_strncmp(sorted[j], sorted[j + 1], ft_strlen(sorted[j])) > 0)
			{
				temp = sorted[j];
				sorted[j] = sorted[j + 1];
				sorted[j + 1] = temp;
			}
			j++;
		}
		i++;
	}
}

static void	print_one_export(char *var_str)
{
	char	*eq_pos;
	char	*name;
	char	*value;

	if (ft_strncmp(var_str, "_=", 2) == 0)
		return ;
	ft_putstr_fd("export ", 1);
	eq_pos = ft_strchr(var_str, '=');
	if (eq_pos)
	{
		name = ft_substr(var_str, 0, eq_pos - var_str);
		value = ft_strdup(eq_pos + 1);
		ft_putstr_fd(name, 1);
		ft_putstr_fd("=\"", 1);
		ft_putstr_fd(value, 1);
		ft_putendl_fd("\"", 1);
		free(name);
		free(value);
	}
	else
		ft_putendl_fd(var_str, 1);
}

static void	print_export(t_myshella *shell)
{
	int		count;
	char	**sorted;
	int		i;

	count = env_count(shell->envp);
	sorted = malloc(sizeof(char *) * (count + 1));
	if (!sorted)
		return ;
	i = -1;
	while (++i < count)
		sorted[i] = shell->envp[i];
	sorted[count] = NULL;
	sort_env(sorted, count);
	i = -1;
	while (++i < count)
		print_one_export(sorted[i]);
	free(sorted);
}

int	builtin_export(char **args, t_myshella *shell)
{
	int	i;
	int	ret;

	if (!args[1])
	{
		print_export(shell);
		return (0);
	}
	ret = 0;
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			ft_putstr_fd("myshella: export: `", 2);
			ft_putstr_fd(args[i], 2);
			ft_putendl_fd("': not a valid identifier", 2);
			ret = 1;
		}
		else if (set_env_var(args[i], shell) != 0)
			ret = 1;
		i++;
	}
	return (ret);
}

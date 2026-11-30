/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_measure.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 17:30:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:57 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Returns length of variable name (handles $1, $HOME, $USER_1, etc.)
*/
int	get_variable_len(char *str)
{
	int	len;

	if (str[0] && ft_isdigit(str[0]))
		return (1);
	len = 0;
	while (str[len] && is_valid_var_char(str[len]))
		len++;
	return (len);
}

/*
** Returns allocated string of variable value ($? returns exit status)
** For PATH: falls back to default_path if not in envp (bash --posix behavior)
*/
char	*retrieve_value(char *var_name, t_myshella *shell)
{
	char	*value;

	if (!var_name)
		return (NULL);
	if (ft_strncmp(var_name, "?", 2) == 0)
		return (ft_itoa(shell->last_exit_status));
	value = get_env_value(var_name, shell->envp);
	if (value)
		return (ft_strdup(value));
	if (ft_strncmp(var_name, "PATH", 5) == 0 && shell->default_path)
		return (ft_strdup(shell->default_path));
	return (NULL);
}

int	expanded_var_len(char *str, int i, t_myshella *shell)
{
	int		var_len;
	char	*var_name;
	char	*var_value;
	int		result_len;

	if (str[i] == '?')
		var_len = 1;
	else
		var_len = get_variable_len(&str[i]);
	var_name = ft_substr(str, i, var_len);
	var_value = retrieve_value(var_name, shell);
	free(var_name);
	result_len = 0;
	if (var_value)
	{
		result_len = ft_strlen(var_value);
		free(var_value);
	}
	return (result_len);
}

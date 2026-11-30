/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_tilde.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 16:00:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:03 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_home_dir(t_myshella *shell)
{
	char	*home;

	home = get_env_value("HOME", shell->envp);
	if (home)
		return (ft_strdup(home));
	return (NULL);
}

/*
** Expands ~ or ~/path to $HOME or $HOME/path (only at start, unquoted)
*/
void	handle_tilde_expansion(t_token *cur, t_myshella *shell)
{
	char	*home;
	char	*new_val;

	if (!cur || !cur->value || cur->quote)
		return ;
	if (cur->value[0] != '~')
		return ;
	if (cur->value[1] == '\0' || cur->value[1] == '/')
	{
		home = get_home_dir(shell);
		if (!home)
			return ;
		new_val = ft_strjoin(home, cur->value + 1);
		free(home);
		if (new_val)
		{
			free(cur->value);
			cur->value = new_val;
		}
	}
}

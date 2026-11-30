/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 21:00:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:07 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

int	is_expansion_variable(char *str, int i)
{
	return (str[i] == '$' && str[i + 1] && (str[i + 1] == '?'
			|| is_valid_var_char(str[i + 1])));
}

void	append_var_value(char **result, int *j, char *var_value)
{
	int	k;

	if (!var_value)
		return ;
	k = 0;
	while (var_value[k])
	{
		(*result)[*j] = var_value[k];
		(*j)++;
		k++;
	}
}

/*
** Detects $"..." or $'...' which should skip the $ in bash
*/
int	is_dollar_before_quote(char *s, int i, t_parsing_state state)
{
	if (!s)
		return (0);
	return (state == NORMAL && s[i] == '$' && (s[i + 1] == '"' || s[i
				+ 1] == '\''));
}

/*
** Expands token value; sets value to NULL if result is empty and unquoted
*/
void	process_token_expansion(t_token *cur, t_myshella *shell)
{
	char	*expanded;
	int		had_quotes;
	int		len;

	if (!cur || cur->type != WORD || !cur->value)
		return ;
	had_quotes = (ft_strchr(cur->value, '"') || ft_strchr(cur->value, '\''));
	if (had_quotes)
		cur->quote = 1;
	len = calc_result_len(cur->value, shell);
	expanded = malloc(sizeof(char) * (len + 1));
	if (!expanded)
		return ;
	build_result(cur->value, expanded, shell);
	if (expanded[0] == '\0' && !had_quotes)
	{
		free(cur->value);
		free(expanded);
		cur->value = NULL;
	}
	else
	{
		free(cur->value);
		cur->value = expanded;
	}
}

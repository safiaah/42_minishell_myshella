/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 14:21:44 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:00 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	should_expand(char *str, int i, t_parsing_state state)
{
	if (state == IN_SINGLE_QUOTE)
		return (0);
	return (is_expansion_variable(str, i));
}

int	is_quote_char(char c, t_parsing_state state)
{
	if (c == '\'' && (state == NORMAL || state == IN_SINGLE_QUOTE))
		return (1);
	if (c == '"' && (state == NORMAL || state == IN_DOUBLE_QUOTE))
		return (1);
	return (0);
}

/*
** Expands variable at position i and appends value to result
** Returns number of characters consumed from source string
*/
int	expand_and_append(char *str, int i, t_expand_ctx *ctx)
{
	int		var_len;
	char	*var_name;
	char	*var_value;

	i++;
	if (str[i] == '?')
		var_len = 1;
	else
		var_len = get_variable_len(&str[i]);
	var_name = ft_substr(str, i, var_len);
	var_value = retrieve_value(var_name, ctx->shell);
	free(var_name);
	if (var_value)
	{
		append_var_value(&ctx->result, ctx->j, var_value);
		free(var_value);
	}
	return (var_len + 1);
}

/*
** Splits token value on spaces and inserts new tokens into the list
** Used for field splitting after variable expansion (e.g., $VAR="a b c")
*/
static t_token	*split_token_value(t_token *cur, char **split)
{
	t_token	*new_token;
	t_token	*next_save;
	int		i;

	if (!split)
		return (cur);
	if (!split[0])
	{
		free(cur->value);
		cur->value = NULL;
		return (cur);
	}
	free(cur->value);
	cur->value = ft_strdup(split[0]);
	next_save = cur->next;
	i = 1;
	while (split[i])
	{
		new_token = create_token(ft_strdup(split[i]), WORD);
		new_token->next = next_save;
		cur->next = new_token;
		cur = new_token;
		i++;
	}
	return (cur);
}

/*
** Expands word token and performs field splitting if unquoted
*/
void	handle_word_expansion(t_token **cur_ptr, t_myshella *shell)
{
	t_token	*cur;
	char	**split;
	int		had_quotes;

	cur = *cur_ptr;
	had_quotes = 0;
	if (cur->value)
		if (ft_strchr(cur->value, '"') || ft_strchr(cur->value, '\''))
			had_quotes = 1;
	process_token_expansion(cur, shell);
	if (!had_quotes && cur->value && ft_strchr(cur->value, ' '))
	{
		split = ft_split(cur->value, ' ');
		if (split)
		{
			*cur_ptr = split_token_value(cur, split);
			free_split(split);
		}
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_build.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 18:23:01 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:51 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_expand_len(char *str, int i, int *len, t_myshella *shell)
{
	int	var_len;

	*len += expanded_var_len(str, i + 1, shell);
	if (str[i + 1] == '?')
		var_len = 1;
	else
		var_len = get_variable_len(&str[i + 1]);
	return (var_len + 1);
}

int	calc_result_len(char *str, t_myshella *shell)
{
	int				len;
	int				i;
	t_parsing_state	state;

	len = 0;
	i = 0;
	state = NORMAL;
	while (str[i])
	{
		if (is_quote_char(str[i], state))
		{
			state = get_quote_state(str[i], state);
			i++;
		}
		else if (is_dollar_before_quote(str, i, state))
			i++;
		else if (should_expand(str, i, state))
			i += handle_expand_len(str, i, &len, shell);
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

/*
** Builds result with expansion and quote removal
** Single quotes: literal copy | Double quotes: expand vars | Normal: expand
*/
void	build_result(char *src, char *result, t_myshella *shell)
{
	int				i;
	int				j;
	t_parsing_state	state;
	t_expand_ctx	ctx;

	i = 0;
	j = 0;
	state = NORMAL;
	ctx.result = result;
	ctx.j = &j;
	ctx.shell = shell;
	while (src[i])
	{
		if (is_quote_char(src[i], state))
			state = get_quote_state(src[i++], state);
		else if (is_dollar_before_quote(src, i, state))
			i++;
		else if (should_expand(src, i, state))
			i += expand_and_append(src, i, &ctx);
		else
			result[j++] = src[i++];
	}
	result[j] = '\0';
}

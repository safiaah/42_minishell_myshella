/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 15:25:03 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:21 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** State machine for quote tracking.
** Transitions between NORMAL, IN_SINGLE_QUOTE and IN_DOUBLE_QUOTE.
*/
t_parsing_state	get_quote_state(char c, t_parsing_state current)
{
	if (c == '\'' && current == NORMAL)
		return (IN_SINGLE_QUOTE);
	if (c == '\'' && current == IN_SINGLE_QUOTE)
		return (NORMAL);
	if (c == '\"' && current == NORMAL)
		return (IN_DOUBLE_QUOTE);
	if (c == '\"' && current == IN_DOUBLE_QUOTE)
		return (NORMAL);
	return (current);
}

int	has_unclosed_quote(char *input)
{
	int				i;
	t_parsing_state	state;

	i = 0;
	state = NORMAL;
	while (input[i])
	{
		state = get_quote_state(input[i], state);
		i++;
	}
	if (state != NORMAL)
	{
		ft_putstr_fd("myshella: syntax error: unclosed quote\n", 2);
		return (1);
	}
	return (0);
}

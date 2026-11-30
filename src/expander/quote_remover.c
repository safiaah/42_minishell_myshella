/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_remover.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/14 00:48:23 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:14 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_quote_boundary(char c, t_parsing_state state)
{
	if (c == '\'' && (state == NORMAL || state == IN_SINGLE_QUOTE))
		return (1);
	if (c == '\"' && (state == NORMAL || state == IN_DOUBLE_QUOTE))
		return (1);
	return (0);
}

/*
** Removes quote delimiters from string: "'hello'" -> "hello"
** Handles nested quotes: "he'llo'\"world\"" -> "helloworld"
*/
char	*remove_quotes(char *str)
{
	char			*result;
	int				i;
	int				j;
	t_parsing_state	state;

	if (!str)
		return (NULL);
	result = malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	state = NORMAL;
	while (str[i])
	{
		if (is_quote_boundary(str[i], state))
			state = get_quote_state(str[i++], state);
		else
			result[j++] = str[i++];
	}
	result[j] = '\0';
	return (result);
}

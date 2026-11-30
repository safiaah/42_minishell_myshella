/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 22:05:26 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:24 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	skip_spaces(char *input, int i)
{
	while (input[i] && ft_isspace(input[i]))
		i++;
	return (i);
}

static int	scan_word(char *input, int i, int *quote_found)
{
	t_parsing_state	state;

	state = NORMAL;
	*quote_found = 0;
	while (input[i])
	{
		state = get_quote_state(input[i], state);
		if (state == IN_SINGLE_QUOTE || state == IN_DOUBLE_QUOTE)
			*quote_found = 1;
		if (state == NORMAL && (ft_isspace(input[i]) || is_operator(input[i])))
			break ;
		i++;
	}
	return (i);
}

static int	read_word(char *input, int start, t_token **tokens)
{
	int		i;
	int		quote_found;
	char	*word;
	t_token	*new_token;

	i = scan_word(input, start, &quote_found);
	if (i > start)
	{
		word = ft_substr(input, start, i - start);
		new_token = create_token(word, WORD);
		new_token->quote = quote_found;
		append_token(tokens, new_token);
	}
	return (i - start);
}

static int	process_operator(t_token **tokens, char *input, int i)
{
	int	advance;

	advance = handle_double_op(tokens, input, i);
	if (advance == 0)
	{
		handle_single_op(tokens, input[i]);
		advance = 1;
	}
	return (advance);
}

/*
** Converts a command line into a linked list of tokens.
** Handles spaces, operators (|, <, >, <<, >>) and words (with quotes).
*/
t_token	*lexer(char *input)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (input[i])
	{
		i = skip_spaces(input, i);
		if (!input[i])
			break ;
		if (is_operator(input[i]))
			i += process_operator(&tokens, input, i);
		else
			i += read_word(input, i, &tokens);
	}
	return (tokens);
}

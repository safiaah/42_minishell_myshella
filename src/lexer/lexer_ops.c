/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 00:49:12 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:17 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

/*
** Returns 2 if double operator (<< or >>), 0 otherwise.
*/
int	handle_double_op(t_token **tokens, char *input, int i)
{
	if (input[i] == '<' && input[i + 1] == '<')
	{
		append_token(tokens, create_token(ft_strdup("<<"), DREDIR_IN));
		return (2);
	}
	if (input[i] == '>' && input[i + 1] == '>')
	{
		append_token(tokens, create_token(ft_strdup(">>"), DREDIR_OUT));
		return (2);
	}
	return (0);
}

void	handle_single_op(t_token **tokens, char c)
{
	if (c == '|')
		append_token(tokens, create_token(ft_strdup("|"), PIPE));
	else if (c == '<')
		append_token(tokens, create_token(ft_strdup("<"), REDIR_IN));
	else if (c == '>')
		append_token(tokens, create_token(ft_strdup(">"), REDIR_OUT));
}

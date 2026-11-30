/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 22:23:10 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:38 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_redir_type(t_type type)
{
	return (type == REDIR_IN || type == REDIR_OUT
		|| type == DREDIR_IN || type == DREDIR_OUT);
}

static void	print_syntax_error(char *token)
{
	ft_putstr_fd("myshella: syntax error near unexpected token `", 2);
	ft_putstr_fd(token, 2);
	ft_putstr_fd("'\n", 2);
}

static int	check_pipe_syntax(t_token *cur)
{
	if (cur->type != PIPE)
		return (0);
	if (!cur->next || cur->next->type == PIPE)
		return (print_syntax_error("|"), 1);
	return (0);
}

/*
** Handles edge case: "< >" shows "newline" error only if at start
** Otherwise shows the actual unexpected token
*/
static int	check_redir_syntax(t_token *head, t_token *cur)
{
	if (!is_redir_type(cur->type))
		return (0);
	if (!cur->next)
		return (print_syntax_error("newline"), 1);
	if (cur->next->type != WORD)
	{
		if (is_redir_type(cur->next->type) && !cur->next->next)
		{
			if (cur == head)
				return (print_syntax_error("newline"), 1);
			return (print_syntax_error(cur->next->value), 1);
		}
		return (print_syntax_error(cur->next->value), 1);
	}
	return (0);
}

int	syntax_error(t_token *tokens)
{
	t_token	*cur;

	if (!tokens)
		return (0);
	if (tokens->type == PIPE)
		return (print_syntax_error("|"), 1);
	cur = tokens;
	while (cur)
	{
		if (check_pipe_syntax(cur) || check_redir_syntax(tokens, cur))
			return (1);
		cur = cur->next;
	}
	return (0);
}

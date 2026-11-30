/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 22:26:22 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:42 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_redir(t_token *tok)
{
	if (!tok)
		return (0);
	return (is_redir_type(tok->type));
}

static int	parse_redir(t_token **tokens, t_ast *node)
{
	t_type	redir_type;
	char	*file;
	int		quote;

	redir_type = (*tokens)->type;
	*tokens = (*tokens)->next;
	if (!*tokens || (*tokens)->type != WORD)
		return (0);
	file = ft_strdup((*tokens)->value);
	if (!file)
		return (0);
	quote = (*tokens)->quote;
	add_redir(node, create_redir(redir_type, file, quote));
	*tokens = (*tokens)->next;
	return (1);
}

/*
** Builds NODE_CMD from tokens until PIPE or end
** Ex: "ls -l > file" -> args=["ls", "-l"], redir=REDIR_OUT("file")
*/
t_ast	*parse_command(t_token **tokens)
{
	t_ast	*node;

	node = create_cmd_node();
	if (!node)
		return (NULL);
	while (*tokens && (*tokens)->type != PIPE)
	{
		if (is_redir(*tokens))
		{
			if (!parse_redir(tokens, node))
			{
				free_ast(node);
				return (NULL);
			}
		}
		else if ((*tokens)->type == WORD)
		{
			if ((*tokens)->value)
				add_arg(node, ft_strdup((*tokens)->value));
			*tokens = (*tokens)->next;
		}
		else
			break ;
	}
	return (node);
}

/*
** Recursive descent: right-associative pipe tree
** Ex: "a | b | c" -> PIPE(a, PIPE(b, c))
*/
t_ast	*parse_pipeline(t_token **tokens)
{
	t_ast	*left;
	t_ast	*right;

	left = parse_command(tokens);
	if (!left)
		return (NULL);
	if (*tokens && (*tokens)->type == PIPE)
	{
		*tokens = (*tokens)->next;
		if (!*tokens)
		{
			free_ast(left);
			return (NULL);
		}
		right = parse_pipeline(tokens);
		if (!right)
		{
			free_ast(left);
			return (NULL);
		}
		return (create_pipe_node(left, right));
	}
	return (left);
}

t_ast	*parse(t_token *tokens)
{
	t_token	*cur;

	if (!tokens)
		return (NULL);
	if (syntax_error(tokens))
		return (NULL);
	cur = tokens;
	return (parse_pipeline(&cur));
}

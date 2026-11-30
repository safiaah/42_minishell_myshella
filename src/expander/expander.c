/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 14:21:44 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:11 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_var_len_calc(char *str, int *i, int *len, t_myshella *shell)
{
	int		v_len;
	char	*v_name;
	char	*v_val;

	if (str[*i + 1] == '?')
		v_len = 1;
	else
		v_len = get_variable_len(&str[*i + 1]);
	v_name = ft_substr(str, *i + 1, v_len);
	v_val = retrieve_value(v_name, shell);
	free(v_name);
	if (v_val)
	{
		*len += ft_strlen(v_val);
		free(v_val);
	}
	*i += 1 + v_len;
}

static int	calc_expand_vars_len(char *str, t_myshella *shell)
{
	int		i;
	int		len;

	i = 0;
	len = 0;
	while (str[i])
	{
		if (is_expansion_variable(str, i))
			handle_var_len_calc(str, &i, &len, shell);
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

static void	build_vars_only(char *str, char *res, t_myshella *shell)
{
	int				i;
	int				j;
	t_expand_ctx	ctx;

	i = 0;
	j = 0;
	ctx.result = res;
	ctx.j = &j;
	ctx.shell = shell;
	while (str[i])
	{
		if (is_expansion_variable(str, i))
			i += expand_and_append(str, i, &ctx);
		else
			res[j++] = str[i++];
	}
	res[j] = '\0';
}

/*
** Expands variables without removing quotes (used for heredocs)
*/
char	*expand_vars_only(char *str, t_myshella *shell)
{
	char	*result;
	int		len;

	len = calc_expand_vars_len(str, shell);
	result = malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	build_vars_only(str, result, shell);
	return (result);
}

/*
** Expands WORD tokens: tilde, variables, quote removal
** Skips expansion for heredoc delimiters (DREDIR_IN)
*/
void	expand_tokens(t_token *tokens, t_myshella *shell)
{
	t_token	*cur;
	t_token	*prev;
	char	*tmp;

	cur = tokens;
	prev = NULL;
	while (cur)
	{
		if (prev && prev->type == DREDIR_IN)
		{
			tmp = cur->value;
			cur->value = remove_quotes(tmp);
			free(tmp);
		}
		else if (cur->type == WORD)
		{
			handle_tilde_expansion(cur, shell);
			handle_word_expansion(&cur, shell);
		}
		prev = cur;
		cur = cur->next;
	}
}

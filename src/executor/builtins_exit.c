/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 13:07:52 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:55:11 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	skip_spaces(char *str, int i)
{
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	return (i);
}

static int	process_digits(char *str, int *i, long long *val, int sign)
{
	unsigned long long	res;
	int					digit;

	res = 0;
	while (ft_isdigit(str[*i]))
	{
		digit = str[*i] - '0';
		if (res > 922337203685477580ULL)
			return (0);
		if (res == 922337203685477580ULL)
			if ((sign == 1 && digit > 7) || (sign == -1 && digit > 8))
				return (0);
		res = res * 10 + digit;
		(*i)++;
	}
	if (sign == 1)
		*val = (long long)res;
	else if (res == 9223372036854775808ULL)
		*val = (-9223372036854775807LL - 1);
	else
		*val = -(long long)res;
	return (1);
}

/*
** Parse string to long long with overflow detection
** Handles LLONG_MIN edge case (-9223372036854775808)
*/
static int	check_overflow_and_parse(char *str, long long *val)
{
	int	i;
	int	sign;

	i = skip_spaces(str, 0);
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!ft_isdigit(str[i]))
		return (0);
	if (!process_digits(str, &i, val, sign))
		return (0);
	if (str[skip_spaces(str, i)])
		return (0);
	return (1);
}

static void	exit_numeric_error(char *arg)
{
	ft_putstr_fd("myshella: exit: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd(": numeric argument required", 2);
}

int	builtin_exit(char **args, t_myshella *shell)
{
	long long	val;

	if (shell->is_subshell == 0)
		ft_putendl_fd("exit", 1);
	if (args[1])
	{
		if (!check_overflow_and_parse(args[1], &val))
		{
			exit_numeric_error(args[1]);
			clean_exit(shell, 2);
		}
		if (args[2])
		{
			ft_putendl_fd("myshella: exit: too many arguments", 2);
			return (1);
		}
		clean_exit(shell, (unsigned char)val);
	}
	clean_exit(shell, shell->last_exit_status);
	return (0);
}

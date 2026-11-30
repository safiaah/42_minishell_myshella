/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 17:01:04 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/25 19:56:49 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Global variable to store signal status
** Only used for signal handling
*/
volatile sig_atomic_t	g_signal_status = 0;

/*
** Handler for SIGINT in interactive mode (prompt displayed)
*/
void	sigint_handler(int signum)
{
	(void)signum;
	g_signal_status = 130;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

/*
** Handler for SIGINT during heredoc
*/
void	sigint_heredoc_handler(int signum)
{
	(void)signum;
	g_signal_status = 130;
	write(1, "\n", 1);
	rl_done = 1;
}

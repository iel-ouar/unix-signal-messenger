/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 15:39:46 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/03/12 22:11:43 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_vars	g_vars;

void	decode(int signum)
{
	if (signum == SIGUSR1)
		g_vars.c |= (1 << g_vars.count);
}

void	handler(int signum, siginfo_t *info, void *unused)
{
	(void)unused;
	if (g_vars.client_pid == -1)
		g_vars.client_pid = info->si_pid;
	else if (info->si_pid == g_vars.client_pid)
	{
		decode(signum);
		if (!g_vars.count)
		{
			if (!g_vars.c)
				ft_printf("\n");
			else
				ft_printf("%c", g_vars.c);
			g_vars.c = '\0';
			g_vars.count = 7;
		}
		else
			g_vars.count--;
	}
	else
	{
		g_vars.c = '\0';
		g_vars.count = 7;
		g_vars.client_pid = info->si_pid;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(int ac, char **av)
{
	struct sigaction	action;

	(void)av;
	if (ac != 1)
		return (1);
	action.sa_flags = SA_SIGINFO;
	action.sa_sigaction = handler;
	sigaction(SIGUSR1, &action, NULL);
	sigaction(SIGUSR2, &action, NULL);
	g_vars.client_pid = -1;
	g_vars.count = 7;
	g_vars.c = '\0';
	ft_printf("Server PID = %d\n", getpid());
	while (1)
		pause();
}

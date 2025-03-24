/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 15:40:14 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/03/12 08:14:04 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_vars	g_vars;

int	ft_atoi(char *s)
{
	long (i), (res);
	i = ((res = 0), 0);
	while (s[i] == ' ' || s[i] == '\t')
		i++;
	if (s[i] == '+')
		i++;
	while (s[i])
	{
		if (s[i] >= '0' && s[i] <= '9')
		{
			res = res * 10 + s[i] - 48;
			if (res > 2147483647)
				exit (1);
			i++;
		}
		else
			exit (1);
	}
	return (res);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] != '\0')
		i++;
	return (i);
}

void	handler(int signum)
{
	(void)signum ;
	if (g_vars.tmp <= g_vars.s + ft_strlen(g_vars.s))
	{
		if (g_vars.count >= 0)
		{
			if ((*g_vars.tmp >> g_vars.count) % 2 == 0)
				kill(g_vars.server_pid, SIGUSR2);
			else
				kill(g_vars.server_pid, SIGUSR1);
			g_vars.count--;
		}
		else
		{
			g_vars.count = 7;
			g_vars.tmp++;
			handler(1);
		}
	}
	else
		exit (0);
}

int	main(int ac, char **av)
{
	if (ac == 3)
	{
		g_vars.server_pid = ft_atoi(av[1]);
		g_vars.s = av[2];
		g_vars.tmp = g_vars.s;
		g_vars.count = 7;
		signal(SIGUSR1, handler);
		if (kill(g_vars.server_pid, SIGUSR1))
			return (1);
		while (1)
			pause();
	}
}

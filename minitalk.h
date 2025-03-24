/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 15:41:15 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/03/07 17:06:52 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <signal.h>
# include "ft_printf/ft_printf.h"

typedef struct vars
{
	pid_t	client_pid;
	pid_t	server_pid;
	int		count;
	char	*s;
	char	*tmp;
	char	c;
}	t_vars;

int		ft_atoi(char *s);
size_t	ft_strlen(char *str);

#endif

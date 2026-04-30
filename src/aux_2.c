/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 12:23:46 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 10:43:09 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

size_t	ft_strlen(const char *c)
{
	size_t	i;

	i = 0;
	while (c[i])
		++i;
	return (i);
}

void	display_args_error_msg(int i)
{
	char	error_msg[38];

	ft_strcpy(error_msg, "Error: invalid argument at position n");
	error_msg[36] = '0' + (i + 1);
	error_msg[37] = '\0';
	ft_putendl_fd(error_msg, STDERR_FILENO);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_usleep(long ms, t_philo *philo)
{
	long	start;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
	{
		if (get_dead_flag(philo))
			return ;
		usleep(100);
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 10:00:00 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 11:26:37 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

int	philo_sleep(t_philo *philo)
{
	if (!philo)
		return (-1);
	pthread_mutex_lock(&philo->data->print_mutex);
	pthread_mutex_lock(&philo->data->dead_mutex);
	if (philo->data->dead_flag)
	{
		pthread_mutex_unlock(&philo->data->dead_mutex);
		pthread_mutex_unlock(&philo->data->print_mutex);
		return (-1);
	}
	pthread_mutex_unlock(&philo->data->dead_mutex);
	printf("%lld %i is sleeping\n",
		get_time_ms() - philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	ft_usleep(philo->data->initial_params.sleep_time, philo);
	return (0);
}

int	philo_think(t_philo *descartes)
{
	int	think_time;

	if (!descartes)
		return (-1);
	pthread_mutex_lock(&descartes->data->print_mutex);
	pthread_mutex_lock(&descartes->data->dead_mutex);
	if (descartes->data->dead_flag)
	{
		pthread_mutex_unlock(&descartes->data->dead_mutex);
		pthread_mutex_unlock(&descartes->data->print_mutex);
		return (-1);
	}
	pthread_mutex_unlock(&descartes->data->dead_mutex);
	printf("%lld %i is thinking\n",
		get_time_ms() - descartes->data->start_time, descartes->id);
	pthread_mutex_unlock(&descartes->data->print_mutex);
	think_time = (int)(descartes->data->initial_params.eating_time * 0.05);
	ft_usleep(think_time, descartes);
	return (0);
}

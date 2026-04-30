/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 17:15:44 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 11:28:37 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	check_dead_and_print_fork(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->print_mutex);
	pthread_mutex_lock(&philo->data->dead_mutex);
	if (philo->data->dead_flag)
	{
		pthread_mutex_unlock(&philo->data->dead_mutex);
		pthread_mutex_unlock(&philo->data->print_mutex);
		return (-1);
	}
	pthread_mutex_unlock(&philo->data->dead_mutex);
	printf("%lld %i has taken a fork\n",
		get_time_ms() - philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	return (0);
}

static int	take_first_fork(t_philo *philo, pthread_mutex_t *fork)
{
	if (pthread_mutex_lock(fork) != 0)
		return (-1);
	if (check_dead_and_print_fork(philo) != 0)
	{
		pthread_mutex_unlock(fork);
		return (-1);
	}
	if (philo->right_fork == NULL)
	{
		while (!get_dead_flag(philo))
			usleep(100);
		pthread_mutex_unlock(fork);
		return (-1);
	}
	return (0);
}

static int	take_second_fork_and_eat(t_philo *philo, pthread_mutex_t *first,
		pthread_mutex_t *second)
{
	if (pthread_mutex_lock(second) != 0)
	{
		pthread_mutex_unlock(first);
		return (-1);
	}
	set_last_meal(philo, get_time_ms());
	pthread_mutex_lock(&philo->data->print_mutex);
	pthread_mutex_lock(&philo->data->dead_mutex);
	if (philo->data->dead_flag)
	{
		pthread_mutex_unlock(&philo->data->dead_mutex);
		pthread_mutex_unlock(&philo->data->print_mutex);
		pthread_mutex_unlock(second);
		pthread_mutex_unlock(first);
		return (-1);
	}
	pthread_mutex_unlock(&philo->data->dead_mutex);
	printf("%lld %i has taken a fork\n",
		get_time_ms() - philo->data->start_time, philo->id);
	printf("%lld %i is eating\n",
		get_time_ms() - philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	ft_usleep(philo->data->initial_params.eating_time, philo);
	return (0);
}

int	philo_eat(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (!philo || !philo->right_fork)
	{
		if (philo)
			take_first_fork(philo, philo->left_fork);
		return (-1);
	}
	if (philo->left_fork < philo->right_fork)
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	else
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	if (take_first_fork(philo, first) != 0
		|| take_second_fork_and_eat(philo, first, second) != 0)
		return (-1);
	release_forks(philo);
	pthread_mutex_lock(&philo->n_meals_mutex);
	philo->n_meals += 1;
	pthread_mutex_unlock(&philo->n_meals_mutex);
	return (0);
}


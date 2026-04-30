/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 12:30:03 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 11:02:24 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	start_simulation(t_data *data)
{
	int	i;
	int	n;

	n = data->initial_params.n_philos;
	i = 0;
	while (i < n)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				routine, &data->philos[i]) != 0)
			return (1);
		i++;
	}
	i = 0;
	while (i < n)
		pthread_join(data->philos[i++].thread, NULL);
	return (0);
}

static int	check_death_or_full(t_philo *philo, int no_meal_limit)
{
	int	meals;

	pthread_mutex_lock(&philo->data->dead_mutex);
	if (philo->data->dead_flag)
	{
		pthread_mutex_unlock(&philo->data->dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->dead_mutex);
	pthread_mutex_lock(&philo->n_meals_mutex);
	meals = philo->n_meals;
	pthread_mutex_unlock(&philo->n_meals_mutex);
	if (!no_meal_limit && meals >= philo->data->initial_params.n_eating)
		return (1);
	return (0);
}

void	*routine(void *arg)
{
	t_philo	*philo;
	int		no_meal_limit;

	philo = (t_philo *)arg;
	no_meal_limit = (philo->data->initial_params.n_eating <= 0);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		if (check_death_or_full(philo, no_meal_limit))
			break ;
		if (philo_eat(philo) == -1
			|| philo_sleep(philo) == -1 || philo_think(philo) == -1)
			break ;
	}
	return (NULL);
}

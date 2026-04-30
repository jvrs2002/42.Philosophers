/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:25:29 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 11:11:54 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	create_philos(t_data *data)
{
	int	i;
	int	n;

	n = data->initial_params.n_philos;
	i = 0;
	while (i < n)
	{
		data->philos[i].id = i + 1;
		data->philos[i].n_meals = 0;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].data = data;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % n];
		++i;
	}
	if (data->philos[0].left_fork == data->philos[0].right_fork)
		data->philos[0].right_fork = NULL;
}

int	init_data(t_data *data)
{
	int	n;
	int	i;

	i = 0;
	n = data->initial_params.n_philos;
	data->dead_flag = 0;
	data->start_time = get_time_ms();
	data->forks = malloc(sizeof(pthread_mutex_t) * n);
	data->philos = malloc(sizeof(t_philo) * n);
	if (!data->forks || !data->philos)
		return (1);
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->dead_mutex, NULL);
	while (i < n)
		pthread_mutex_init(&data->forks[i++], NULL);
	create_philos(data);
	i = 0;
	while (i < n)
	{
		pthread_mutex_init(&data->philos[i].meal_mutex, NULL);
		pthread_mutex_init(&data->philos[i].n_meals_mutex, NULL);
		set_last_meal(&data->philos[i], data->start_time);
		++i;
	}
	return (0);
}

int	init_threads(t_data *data, pthread_t **threads, pthread_t *monitor_thread)
{
	int	i;

	*threads = malloc(sizeof(pthread_t) * data->initial_params.n_philos);
	if (!(*threads))
		return (1);
	i = 0;
	while (i < data->initial_params.n_philos)
	{
		if (pthread_create(&(*threads)[i],
			NULL, routine, &data->philos[i]) != 0)
			return (1);
		i++;
	}
	if (pthread_create(monitor_thread, NULL, monitor, data) != 0)
		return (1);
	return (0);
}

int	run_simulation(t_data *data)
{
	pthread_t	*threads;
	pthread_t	monitor_thread;
	int			i;

	if (init_threads(data, &threads, &monitor_thread) != 0)
		return (1);
	i = 0;
	while (i < data->initial_params.n_philos)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
	cleanup_mutexes(data);
	cleanup_data(data);
	free(threads);
	return (0);
}

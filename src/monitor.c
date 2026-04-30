/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 10:00:00 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 10:51:22 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	check_philosopher_death(t_data *data, int i)
{
	long long	last;

	pthread_mutex_lock(&data->philos[i].meal_mutex);
	last = data->philos[i].last_meal;
	pthread_mutex_unlock(&data->philos[i].meal_mutex);
	if (get_time_ms() - last > data->initial_params.death_time)
	{
		pthread_mutex_lock(&data->dead_mutex);
		if (!data->dead_flag)
		{
			data->dead_flag = 1;
			pthread_mutex_unlock(&data->dead_mutex);
			pthread_mutex_lock(&data->print_mutex);
			printf("%lld %i died\n", get_time_ms() - data->start_time,
				data->philos[i].id);
			pthread_mutex_unlock(&data->print_mutex);
			return (1);
		}
		pthread_mutex_unlock(&data->dead_mutex);
	}
	return (0);
}

static int	count_finished_philosophers(t_data *data)
{
	int			finished;
	int			i;
	int			meals;

	finished = 0;
	i = 0;
	while (i < data->initial_params.n_philos)
	{
		pthread_mutex_lock(&data->philos[i].n_meals_mutex);
		meals = data->philos[i].n_meals;
		pthread_mutex_unlock(&data->philos[i].n_meals_mutex);
		if (data->initial_params.n_eating > 0
			&& meals >= data->initial_params.n_eating)
			finished++;
		i++;
	}
	return (finished);
}

static int	check_all_philosophers(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->initial_params.n_philos)
	{
		if (check_philosopher_death(data, i))
			return (1);
		i++;
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_data	*data;
	int		finished;

	data = (t_data *)arg;
	while (1)
	{
		if (check_all_philosophers(data))
			return (NULL);
		finished = count_finished_philosophers(data);
		if (data->initial_params.n_eating > 0
			&& finished == data->initial_params.n_philos)
			return (NULL);
		usleep(1000);
	}
}

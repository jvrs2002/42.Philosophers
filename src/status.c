/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 10:00:00 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 10:42:02 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	set_last_meal(t_philo *p, long long ts)
{
	if (!p)
		return ;
	pthread_mutex_lock(&p->meal_mutex);
	p->last_meal = ts;
	pthread_mutex_unlock(&p->meal_mutex);
}

long long	get_last_meal(t_philo *p)
{
	long long	ts;

	if (!p)
		return (0);
	pthread_mutex_lock(&p->meal_mutex);
	ts = p->last_meal;
	pthread_mutex_unlock(&p->meal_mutex);
	return (ts);
}

int	get_dead_flag(t_philo *p)
{
	int	is_dead;

	if (!p)
		return (1);
	pthread_mutex_lock(&p->data->dead_mutex);
	is_dead = p->data->dead_flag;
	pthread_mutex_unlock(&p->data->dead_mutex);
	return (is_dead);
}

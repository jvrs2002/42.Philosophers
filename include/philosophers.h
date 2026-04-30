/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 19:54:59 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 11:24:35 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <string.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <limits.h>

typedef struct s_params
{
	int		n_philos;
	int		death_time;
	int		eating_time;
	int		sleep_time;
	int		n_eating;
}	t_params;

typedef struct s_philo
{
	int				id;
	int				n_meals;
	long long		last_meal;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	n_meals_mutex;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	t_params		initial_params;
	long long		start_time;
	int				dead_flag;
	pthread_mutex_t	dead_mutex;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	struct s_philo	*philos;
}	t_data;

// ------------AUX_FUNCTIONS------------ //

size_t		ft_strlen(const char *c);
size_t		ft_strcpy(char *dst, const char *src);
int			is_number(char *arg);
int			ft_atoi_safe(const char *str, int *error);
void		*free_int_array(int **arr);
void		ft_putendl_fd(char *s, int fd);
void		display_args_error_msg(int i);
long		get_time_ms(void);
void		ft_usleep(long ms, t_philo *philo);
void		set_last_meal(t_philo *p, long long ts);
long long	get_last_meal(t_philo *p);
int			get_dead_flag(t_philo *p);

// ---------------PARSING--------------- //

int			*input_validator(char **av);
int			*convert_args(char **str, int size);
int			parse(int *args, t_params *params);

// ------------INITIALIZATION------------ //

int			init_data(t_data *data);
void		create_philos(t_data *data);
int			init_threads(t_data *data, pthread_t **threads,
				pthread_t *monitor_thread);
int			run_simulation(t_data *data);

// ---------------CLEANUP--------------- //

void		cleanup_mutexes(t_data *data);
void		cleanup_data(t_data *data);

// ---------------ACTIONS--------------- //

int			philo_eat(t_philo *philo);
int			philo_sleep(t_philo *philo);
int			philo_think(t_philo *descartes);
void		release_forks(t_philo *philo);

// --------------ALGORITHM-------------- //

int			start_simulation(t_data *data);
void		*routine(void *arg);
void		*monitor(void *arg);

# define MAX_PHILO 200
# define MIN_TIME_MS 60
# define WITH_OPTIONAL 5
# define NO_OPTIONAL 4

#endif
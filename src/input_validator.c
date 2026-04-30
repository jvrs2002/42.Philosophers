/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_validator.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 18:28:23 by joao-vri          #+#    #+#             */
/*   Updated: 2025/10/27 18:28:55 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	validate_arg_numbers(char **av)
{
	int	i;

	i = 1;
	while (av[i])
	{
		if (!is_number(av[i]))
		{
			display_args_error_msg(i);
			return (-1);
		}
		i++;
	}
	return (i - 1);
}

static int	*validate_philo_count(int *args)
{
	if (args[0] <= 0 || args[0] > MAX_PHILO)
	{
		display_args_error_msg(1);
		return (free_int_array(&args));
	}
	return (args);
}

static int	*validate_optional_arg(int *args, int size)
{
	if (size == WITH_OPTIONAL && args[4] < 1)
	{
		display_args_error_msg(5);
		return (free_int_array(&args));
	}
	if (size == NO_OPTIONAL)
		args[4] = 0;
	return (args);
}

static int	*validate_time_args(int *args, int size)
{
	int	i;

	i = 1;
	while (i < size)
	{
		if (args[i] < MIN_TIME_MS && i != (WITH_OPTIONAL - 1))
		{
			display_args_error_msg(i + 1);
			return (free_int_array(&args));
		}
		i++;
	}
	return (args);
}

int	*input_validator(char **av)
{
	int	size;
	int	*args;

	size = validate_arg_numbers(av);
	if (size == -1)
		return (NULL);
	args = convert_args(&av[1], size);
	if (!args)
		return (NULL);
	args = validate_philo_count(args);
	if (!args)
		return (NULL);
	args = validate_optional_arg(args, size);
	if (!args)
		return (NULL);
	args = validate_time_args(args, size);
	return (args);
}

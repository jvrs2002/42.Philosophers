/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:22:49 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/10 18:42:18 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	parse(int *args, t_params *params)
{
	if (!args)
		return (-1);
	params->n_philos = args[0];
	params->death_time = args[1];
	params->eating_time = args[2];
	params->sleep_time = args[3];
	params->n_eating = args[4];
	return (0);
}

int	*convert_args(char **str, int size)
{
	int		i;
	int		error;
	int		*args;

	i = 0;
	if (!str || (size != NO_OPTIONAL && size != WITH_OPTIONAL))
		return (NULL);
	args = malloc(sizeof(int) * 5);
	if (!args)
		return (NULL);
	while (i < size)
	{
		error = 0;
		args[i] = ft_atoi_safe(str[i], &error);
		if (error == 1 || args[0] <= 0)
		{
			display_args_error_msg(i);
			return (free_int_array(&args));
		}
		++i;
	}
	return (args);
}

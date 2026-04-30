/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joao-vri <joao-vri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:05:22 by joao-vri          #+#    #+#             */
/*   Updated: 2025/11/11 09:59:59 by joao-vri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int ac, char **av)
{
	t_params	params;
	t_data		data;
	int			*args;

	if (ac < 5 || ac > 6)
	{
		ft_putendl_fd("Wrong number of inputs", STDERR_FILENO);
		return (-1);
	}
	args = input_validator(av);
	if (!args || parse(args, &params) != 0)
		return (-1);
	data.initial_params = params;
	if (init_data(&data) != 0)
		return (-1);
	if (run_simulation(&data) != 0)
		return (-1);
	free(args);
	return (0);
}

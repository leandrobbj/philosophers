/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/07 01:16:41 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;

	check_args(ac, av);
	check_limits(ac, av, &data);
	init_data(&data);
	init_mutexes(&data);
	data.start_time = ft_time_ms();
	init_philosophers(&data);
	run_simulation(&data);
	join_destroy_free(&data, data.philos_num, 't');
	return (0);
}

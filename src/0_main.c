/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_main.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/22 12:59:43 by lbraga           ###   ########.fr       */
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

void	run_simulation(t_data *d)
{
	int			i;
	pthread_t	monitor;

	i = 0;
	while (i < d->philos_num)
	{
		if (pthread_create(&d->threads[i], NULL, philo_routine, &d->philos[i]))
			clean_exit_error(d, i, 't', "error: thread_create");
		i++;
	}
	if (pthread_create(&monitor, NULL, monitor_routine, d))
		clean_exit_error(d, i, 't', "error: thread_create");
	pthread_join(monitor, NULL);
}

void	*philo_routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->id % 2 == 0)
		usleep(EVEN_DELAY);
	while (is_running(p->data) && p->meals != 0)
	{
		if (p->data->philos_num == 1)
		{
			action_print(p->data, ft_time_ms(), p->id, "has taken a fork");
			break ;
		}
		action_eat(p);
		action_print(p->data, ft_time_ms(), p->id, "is sleeping");
		action_sleep(p->data, p->data->slp_time);
		action_print(p->data, ft_time_ms(), p->id, "is thinking");
		if (p->data->philos_num % 2 != 0)
			action_sleep(p->data, 2 * p->data->eat_time - p->data->slp_time);
	}
	return (NULL);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (is_running(data))
	{
		check_death(data, data->philos);
		check_meals(data, data->philos);
		usleep(MONITOR_DELAY);
	}
	return (NULL);
}

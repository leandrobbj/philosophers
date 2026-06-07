/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_simulation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/07 01:53:36 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (is_running(data))
	{
		usleep(1000);
		check_death(data, data->philos);
		check_meals(data, data->philos);
	}
	return (NULL);
}

void	check_death(t_data *d, t_philo *p)
{
	int			i;
	long long	time;

	i = 0;
	while (i < d->philos_num)
	{
		pthread_mutex_lock(p[i].meal_mtx);
		time = ft_time_ms() - p[i].last_meal;
		if (time > d->die_time)
		{
			pthread_mutex_lock(&d->run_mtx);
			d->running = 0;
			pthread_mutex_unlock(&d->run_mtx);
			pthread_mutex_unlock(p[i].meal_mtx);
			printf("%lld %d %s\n", time, p[i].index + 1, "died");
			return;
		}
		pthread_mutex_unlock(p[i].meal_mtx);
		i++;
	}
}

void	check_meals(t_data *d, t_philo *p)
{
	int	i;

	if (d->meals_num == -1)
		return ;
	i = 0;
	while (i < d->philos_num)
	{
		pthread_mutex_lock(p[i].meal_mtx);
		if (p[i].meals != 0)
		{
			pthread_mutex_unlock(p[i].meal_mtx);
			return ;
		}
		pthread_mutex_unlock(p[i].meal_mtx);
		i++;
	}
	pthread_mutex_lock(&d->run_mtx);
	d->running = 0;
	pthread_mutex_unlock(&d->run_mtx);
	printf("All meals have been eaten\n");
}

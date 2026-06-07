/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_actions.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/07 02:13:48 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *arg)
{
	t_philo	*p;
	
	p = (t_philo *)arg;
	
	if (p->index % 2 != 0)
		ft_sleep_ms(p->data, p->data->eat_time / 2);
	while (is_running(p->data))
	{
		if (p->meals == 0)
			break;
		action_eat(p);
		action_print(p->data, p->index, "is sleeping");
		ft_sleep_ms(p->data, p->data->slp_time);
		action_print(p->data, p->index, "is thinking");
		usleep(500);
	}
	return (NULL);
}

void	action_eat(t_philo *p)
{
	pthread_mutex_lock(p->fork_one);
	action_print(p->data, p->index, "has taken a fork");
	if (p->data->philos_num == 1)
	{
		ft_sleep_ms(p->data, p->data->die_time);
		pthread_mutex_unlock(p->fork_one);
		return;
	}
	pthread_mutex_lock(p->fork_two);
	action_print(p->data, p->index, "has taken a fork");
	pthread_mutex_lock(p->meal_mtx);
	p->last_meal = ft_time_ms();
	action_print(p->data, p->index, "is eating");
	if (p->meals > 0)
		p->meals--;
	ft_sleep_ms(p->data, p->data->eat_time);
	pthread_mutex_unlock(p->meal_mtx);
	pthread_mutex_unlock(p->fork_two);
	pthread_mutex_unlock(p->fork_one);
}

void	action_print(t_data *d, int index, char *str)
{
	long long	time;

	time = ft_time_ms();
	pthread_mutex_lock(&d->run_mtx);
	if (d->running == 0)
	{
		pthread_mutex_unlock(&d->run_mtx);
		return ;
	}
	pthread_mutex_lock(&d->print_mtx);
	printf("%lld %d %s\n", time - d->start_time, index + 1, str);
	pthread_mutex_unlock(&d->print_mtx);
	pthread_mutex_unlock(&d->run_mtx);
}

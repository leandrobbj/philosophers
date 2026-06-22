/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_actions.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/22 13:14:24 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	check_death(t_data *d, t_philo *p)
{
	int			i;
	long long	time;

	i = 0;
	while (i < d->philos_num)
	{
		pthread_mutex_lock(p[i].meal_mtx);
		time = ft_time_ms();
		if (time - p[i].last_meal > d->die_time)
		{
			stop_running(d);
			pthread_mutex_unlock(p[i].meal_mtx);
			pthread_mutex_lock(&d->print_mtx);
			printf("%lld\t%d\t%s\n", time - d->start_time, p[i].id, "died");
			pthread_mutex_unlock(&d->print_mtx);
			return ;
		}
		pthread_mutex_unlock(p[i].meal_mtx);
		i++;
	}
}

void	check_meals(t_data *d, t_philo *p)
{
	int	i;

	if (!is_running(d) || d->meals_num == -1)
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
	stop_running(d);
	pthread_mutex_lock(&d->print_mtx);
	printf("All meals have been eaten\n");
	pthread_mutex_unlock(&d->print_mtx);
}

void	action_eat(t_philo *p)
{
	pthread_mutex_lock(p->fork_one);
	action_print(p->data, ft_time_ms(), p->id, "has taken a fork");
	pthread_mutex_lock(p->fork_two);
	action_print(p->data, ft_time_ms(), p->id, "has taken a fork");
	pthread_mutex_lock(p->meal_mtx);
	p->last_meal = ft_time_ms();
	if (p->meals > 0)
		p->meals--;
	pthread_mutex_unlock(p->meal_mtx);
	action_print(p->data, p->last_meal, p->id, "is eating");
	action_sleep(p->data, p->data->eat_time);
	pthread_mutex_unlock(p->fork_two);
	pthread_mutex_unlock(p->fork_one);
}

void	action_print(t_data *d, long long time, int id, char *str)
{
	pthread_mutex_lock(&d->print_mtx);
	if (!is_running(d))
	{
		pthread_mutex_unlock(&d->print_mtx);
		return ;
	}
	printf("%lld\t%d\t%s\n", time - d->start_time, id, str);
	pthread_mutex_unlock(&d->print_mtx);
}

void	action_sleep(t_data *d, long long total)
{
	long long	time;

	time = ft_time_ms();
	while (is_running(d) && (ft_time_ms() - time) < total)
		usleep(SLEEP_DELAY);
}

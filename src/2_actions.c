/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_actions.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/07 11:28:04 by lbraga           ###   ########.fr       */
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
		time = ft_time_ms() - p[i].last_meal;
		if (time > d->die_time)
		{
			pthread_mutex_lock(&d->run_mtx);
			d->running = 0;
			pthread_mutex_unlock(&d->run_mtx);
			pthread_mutex_unlock(p[i].meal_mtx);
			printf("%lld %d %s\n", time, p[i].index + 1, "died");
			return ;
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

void	action_eat(t_philo *p)
{
	pthread_mutex_lock(p->fork_one);
	action_print(p->data, p->index, "has taken a fork");
	if (p->data->philos_num == 1)
	{
		ft_sleep_ms(p->data, p->data->die_time);
		pthread_mutex_unlock(p->fork_one);
		return ;
	}
	pthread_mutex_lock(p->fork_two);
	action_print(p->data, p->index, "has taken a fork");
	pthread_mutex_lock(p->meal_mtx);
	action_print(p->data, p->index, "is eating");
	p->last_meal = ft_time_ms();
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

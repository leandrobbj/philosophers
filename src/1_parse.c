/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   1_parse.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/22 12:41:05 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	check_args(int ac, char **av)
{
	int	i;
	int	j;
	int	nbr;

	if (ac < 5 || ac > 6)
		exit_error("error: invalid number of arguments\n", 0);
	i = 1;
	while (av[i])
	{
		j = 0;
		if (!av[i][0])
			exit_error("error: empty argument in: ", i);
		while (av[i][j])
		{
			if (av[i][j] < '0' || av[i][j] > '9')
				exit_error("error: non numeric character in: ", i);
			j++;
		}
		if (!ft_atoi_safe(av[i], &nbr))
			exit_error("int limits exceeds :", i);
		if (nbr < 1)
			exit_error("error: number must have a value: ", i);
		i++;
	}
}

void	check_limits(int ac, char **av, t_data *d)
{
	int	time;

	ft_atoi_safe(av[1], &d->philos_num);
	ft_atoi_safe(av[2], &time);
	d->die_time = (long long) time;
	ft_atoi_safe(av[3], &time);
	d->eat_time = (long long) time;
	ft_atoi_safe(av[4], &time);
	d->slp_time = (long long) time;
	if (ac == 6)
		ft_atoi_safe(av[5], &d->meals_num);
	else
		d->meals_num = -1;
	if (d->philos_num < 1 || d->philos_num > PHILOS_MAX)
		exit_error("required limits exceeds: ", 1);
	if (d->die_time < TIME_MIN || d->die_time > TIME_MAX)
		exit_error("required limits exceeds: ", 2);
	if (d->eat_time < TIME_MIN || d->eat_time > TIME_MAX)
		exit_error("required limits exceeds: ", 3);
	if (d->slp_time < TIME_MIN || d->slp_time > TIME_MAX)
		exit_error("required limits exceeds: ", 4);
	if (ac == 6 && (d->meals_num < 1 || d->meals_num > MEALS_MAX))
		exit_error("required limits exceeds: ", 5);
}

void	init_data(t_data *d)
{
	d->running = 1;
	d->meals_mtx = malloc(sizeof(pthread_mutex_t) * d->philos_num);
	d->forks_mtx = malloc(sizeof(pthread_mutex_t) * d->philos_num);
	d->threads = malloc(sizeof(pthread_t) * d->philos_num);
	d->philos = malloc(sizeof(t_philo) * d->philos_num);
	if (!d->meals_mtx || !d->forks_mtx || !d->threads || !d->philos)
		clean_exit_error(d, 0, 0, "error: alloc_memory");
}

void	init_mutexes(t_data *d)
{
	int	i;

	if (pthread_mutex_init(&d->run_mtx, NULL))
		clean_exit_error(d, 0, 0, "error: init_mutex");
	if (pthread_mutex_init(&d->print_mtx, NULL))
	{
		pthread_mutex_destroy(&d->run_mtx);
		clean_exit_error(d, 0, 0, "error: init_mutex");
	}
	i = 0;
	while (i < d->philos_num)
	{
		if (pthread_mutex_init(&d->meals_mtx[i], NULL))
			clean_exit_error(d, i, 'm', "error: init_mutex");
		if (pthread_mutex_init(&d->forks_mtx[i], NULL))
		{
			pthread_mutex_destroy(&d->meals_mtx[i]);
			clean_exit_error(d, i, 'm', "error: init_mutex");
		}
		i++;
	}
}

void	init_philosophers(t_data *d)
{
	int		i;
	t_philo	*p;

	i = 0;
	p = d->philos;
	while (i < d->philos_num)
	{
		p[i].data = d;
		p[i].id = i + 1;
		p[i].meals = d->meals_num;
		p[i].last_meal = d->start_time;
		p[i].meal_mtx = &d->meals_mtx[i];
		if (p[i].id % 2 != 0)
		{
			p[i].fork_one = &d->forks_mtx[(i + 1) % d->philos_num];
			p[i].fork_two = &d->forks_mtx[i];
		}
		else
		{
			p[i].fork_one = &d->forks_mtx[i];
			p[i].fork_two = &d->forks_mtx[(i + 1) % d->philos_num];
		}
		i++;
	}
}

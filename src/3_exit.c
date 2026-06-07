/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/07 11:36:23 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	clean_exit_error(t_data *d, int i, char flag, char *err)
{
	join_destroy_free(d, i, flag);
	exit_error(err, 0);
}

void	join_destroy_free(t_data *d, int i, char flag)
{
	pthread_mutex_lock(&d->run_mtx);
	d->running = 0;
	pthread_mutex_unlock(&d->run_mtx);
	if (flag)
	{
		if (flag == 't')
			while (--i >= 0)
				pthread_join(d->threads[i], NULL);
		if (flag == 'm')
			destroy_mutexes(d, i);
		else
			destroy_mutexes(d, d->philos_num);
	}
	free(d->meals_mtx);
	free(d->forks_mtx);
	free(d->threads);
	free(d->philos);
}

void	destroy_mutexes(t_data *d, int i)
{
	while (--i >= 0)
	{
		pthread_mutex_destroy(&d->meals_mtx[i]);
		pthread_mutex_destroy(&d->forks_mtx[i]);
	}
	pthread_mutex_destroy(&d->run_mtx);
	pthread_mutex_destroy(&d->print_mtx);
}

void	exit_error(char *str, int i)
{
	if (str)
		ft_putstr_fd(str, STDERR_FILENO);
	if (i == 1)
		ft_putstr_fd("philosophers number\n", STDERR_FILENO);
	else if (i == 2)
		ft_putstr_fd("die time\n", STDERR_FILENO);
	else if (i == 3)
		ft_putstr_fd("eat time\n", STDERR_FILENO);
	else if (i == 4)
		ft_putstr_fd("sleep time\n", STDERR_FILENO);
	else if (i == 5)
		ft_putstr_fd("meals required\n", STDERR_FILENO);
	exit(EXIT_FAILURE);
}

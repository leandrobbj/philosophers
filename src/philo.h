/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 16:30:08 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/22 12:59:48 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>
# include <sys/time.h>
# include <pthread.h>

# define PHILOS_MAX 200
# define MEALS_MAX 10000
# define TIME_MIN 60LL		//60ms
# define TIME_MAX 60000LL	//60000ms = 1min
# define EVEN_DELAY 1000	//1ms
# define SLEEP_DELAY 1000
# define MONITOR_DELAY 500

typedef struct s_philo
{
	struct s_data	*data;
	int				id;
	int				meals;
	long long		last_meal;
	pthread_mutex_t	*meal_mtx;
	pthread_mutex_t	*fork_one;
	pthread_mutex_t	*fork_two;
}	t_philo;

typedef struct s_data
{
	int				philos_num;
	int				meals_num;
	long long		die_time;
	long long		eat_time;
	long long		slp_time;
	long long		start_time;
	int				running;
	pthread_mutex_t	run_mtx;
	pthread_mutex_t	print_mtx;
	pthread_mutex_t	*meals_mtx;
	pthread_mutex_t	*forks_mtx;
	pthread_t		*threads;
	t_philo			*philos;
}	t_data;

void		check_args(int ac, char **av);
void		check_limits(int ac, char **av, t_data *d);
void		init_data(t_data *d);
void		init_mutexes(t_data *d);
void		init_philosophers(t_data *d);
void		run_simulation(t_data *d);
void		*monitor_routine(void *arg);
void		*philo_routine(void *arg);
void		check_death(t_data *d, t_philo *p);
void		check_meals(t_data *d, t_philo *p);
void		action_eat(t_philo *p);
void		action_print(t_data *d, long long time, int id, char *str);
void		action_sleep(t_data *d, long long total);
int			is_running(t_data *d);
void		stop_running(t_data *d);
long long	ft_time_ms(void);
void		ft_putstr_fd(char *s, int fd);
int			ft_atoi_safe(const char *nptr, int *result);
void		clean_exit_error(t_data *d, int i, char flag, char *err);
void		join_destroy_free(t_data *d, int i, char flag);
void		destroy_mutexes(t_data *d, int i);
void		exit_error(char *str, int i);

#endif
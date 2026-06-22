/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga <lbraga@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 14:36:25 by lbraga            #+#    #+#             */
/*   Updated: 2026/06/22 12:59:47 by lbraga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_running(t_data *d)
{
	int	status;

	pthread_mutex_lock(&d->run_mtx);
	status = d->running;
	pthread_mutex_unlock(&d->run_mtx);
	return (status);
}

void	stop_running(t_data *d)
{
	pthread_mutex_lock(&d->run_mtx);
	d->running = 0;
	pthread_mutex_unlock(&d->run_mtx);
}

long long	ft_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000LL);
}

void	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return ;
	while (*s)
		write(fd, s++, 1);
}

int	ft_atoi_safe(const char *nptr, int *result)
{
	int	nbr;
	int	sign;
	int	digit;

	nbr = 0;
	sign = 1;
	while (*nptr == ' ' || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
		if (*(nptr++) == '-')
			sign = -sign;
	while (*nptr >= '0' && *nptr <= '9')
	{
		digit = *nptr - '0';
		if ((nbr > INT_MAX / 10)
			|| (nbr == INT_MAX / 10
				&& ((sign == 1 && digit > 7)
					|| (sign == -1 && digit > 8))))
			return (0);
		nbr = (nbr * 10) + digit;
		nptr++;
	}
	if (result)
		*result = nbr * sign;
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_status.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:39:57 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 16:27:39 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

void	print_status(t_philosopher *philo, char c)
{
	struct timeval	now;
	long			timestamp;

	gettimeofday(&now, NULL);
	timestamp = (now.tv_sec - philo->data_p->start_time.tv_sec) * 1000
		+ (now.tv_usec - philo->data_p->start_time.tv_usec) / 1000;
	if (c == 'd')
		printf("%ld %d died\n", timestamp, philo->id);
	pthread_mutex_lock(&philo->data_p->mutex_dead);
	if (!philo->data_p->dead)
	{
		if (c == 'f' || c == 'F')
			printf("%ld %d has taken a fork\n", timestamp, philo->id);
		if (c == 'e')
			printf("%ld %d is eating\n", timestamp, philo->id);
		if (c == 's')
			printf("%ld %d is sleeping\n", timestamp, philo->id);
		if (c == 't')
			printf("%ld %d is thinking\n", timestamp, philo->id);
	}
	pthread_mutex_unlock(&philo->data_p->mutex_dead);
}

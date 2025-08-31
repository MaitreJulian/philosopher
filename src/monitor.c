/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:39:49 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 19:27:38 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

int	get_full_count(t_data *data)
{
	pthread_mutex_lock(&data->mutex_full);
	if (data->full_count == data->nb_philosophers)
	{
		pthread_mutex_unlock(&data->mutex_full);
		return (1);
	}
	pthread_mutex_unlock(&data->mutex_full);
	return (0);
}

void	is_dead(t_philosopher *philo)
{
	struct timeval	now;
	long			elapsed;

	gettimeofday(&now, NULL);
	pthread_mutex_lock(&philo->meal);
	elapsed = (now.tv_sec - philo->last_meal.tv_sec) * 1000
		+ (now.tv_usec - philo->last_meal.tv_usec) / 1000;
	if (elapsed > philo->data_p->time_to_die)
	{
		pthread_mutex_lock(&philo->data_p->mutex_dead);
		philo->data_p->dead = true;
		pthread_mutex_unlock(&philo->data_p->mutex_dead);
		pthread_mutex_unlock(&philo->meal);
		print_status(philo, 'd');
		return ;
	}
	pthread_mutex_unlock(&philo->meal);
}

void	*monitor(void *arg)
{
	t_philosopher	*philosopher;
	t_philosopher	*philo;
	int				i;

	philosopher = (t_philosopher *)arg;
	philo = philosopher;
	while (!dead(philosopher)
		&& !get_full_count(philo->data_p))
	{
		i = 0;
		while (i < philosopher->data_p->nb_philosophers)
		{
			pthread_mutex_lock(&philo->data_p->mutex_full);
			if (!philo->finish)
				is_dead(philo);
			pthread_mutex_unlock(&philo->data_p->mutex_full);
			philo = philo->next;
			i++;
		}
	}
	return (NULL);
}

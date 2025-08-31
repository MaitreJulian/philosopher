/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   e_s_t.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:39:17 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 19:38:12 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

int	dead(t_philosopher *philo)
{
	pthread_mutex_lock(&philo->data_p->mutex_dead);
	if (philo->data_p->dead)
	{
		pthread_mutex_unlock(&philo->data_p->mutex_dead);
		return (1);
	}
	pthread_mutex_unlock(&philo->data_p->mutex_dead);
	return (0);
}

void	eat(t_philosopher *philo, t_philosopher *right)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->fork);
		print_status(philo, 'F');
		pthread_mutex_lock(&right->fork);
		print_status(philo, 'f');
	}
	else
	{
		pthread_mutex_lock(&right->fork);
		print_status(philo, 'F');
		pthread_mutex_lock(&philo->fork);
		print_status(philo, 'f');
	}
	pthread_mutex_lock(&philo->meal);
	gettimeofday(&philo->last_meal, NULL);
	pthread_mutex_unlock(&philo->meal);
	print_status(philo, 'e');
	usleep(philo->data_p->time_to_eat * 1000);
	pthread_mutex_unlock(&philo->fork);
	pthread_mutex_unlock(&right->fork);
}

void	routine(t_philosopher *philo, t_philosopher *right)
{
	int				i;

	i = 0;
	while ((philo->data_p->nb_meal == -1 || i < philo->data_p->nb_meal))
	{
		if (dead(philo))
			break ;
		eat(philo, right);
		i++;
		print_status(philo, 's');
		usleep(philo->data_p->time_to_sleep * 1000);
		print_status(philo, 't');
		usleep(1000);
		if (philo->data_p->nb_meal != -1 && i == philo->data_p->nb_meal)
		{
			pthread_mutex_lock(&philo->data_p->mutex_full);
			philo->data_p->full_count++;
			philo->finish = true;
			pthread_mutex_unlock(&philo->data_p->mutex_full);
		}
	}
}

void	*e_s_t(void *arg)
{
	t_philosopher	*philo;
	t_philosopher	*right;

	philo = (t_philosopher *)arg;
	right = philo->next;
	if (philo->data_p->nb_philosophers == 1)
	{
		pthread_mutex_lock(&philo->fork);
		print_status(philo, 'F');
		usleep(philo->data_p->time_to_die * 1000);
		pthread_mutex_unlock(&philo->fork);
	}
	else
		routine(philo, right);
	return (NULL);
}

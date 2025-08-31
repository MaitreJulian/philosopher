/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:39:24 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 19:23:38 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

void	init_data(int *data_tab, t_data *data, int argc)
{
	pthread_mutex_init(&data->mutex_dead, NULL);
	data->full_count = 0;
	pthread_mutex_init(&data->mutex_full, NULL);
	data->dead = false;
	data->nb_philosophers = data_tab[0];
	data->time_to_die = data_tab[1];
	data->time_to_eat = data_tab[2];
	data->time_to_sleep = data_tab[3];
	if (argc == 5)
		data->nb_meal = data_tab[4];
	else
		data->nb_meal = -1;
}

void	create_philo(t_philosopher **philosopher, int i, t_data *data)
{
	t_philosopher	*current;
	t_philosopher	*last;

	current = malloc(sizeof(t_philosopher));
	if (!current)
		return ;
	current->id = i;
	current->finish = false;
	pthread_mutex_init(&current->fork, NULL);
	pthread_mutex_init(&current->meal, NULL);
	if (!(*philosopher))
	{
		*philosopher = current;
		current->next = current;
	}
	else
	{
		last = find_last(*philosopher);
		last->next = current;
		current->next = *philosopher;
	}
	gettimeofday(&current->last_meal, NULL);
	current->data_p = data;
}

void	init_philosopher(t_philosopher **philosopher, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philosophers)
	{
		create_philo(philosopher, i + 1, data);
		i++;
	}
}

void	init_threads(t_philosopher *philo)
{
	pthread_t		*threads_philo;
	pthread_t		monitor_thread;
	t_philosopher	*current;
	int				i;

	i = 0;
	current = philo;
	threads_philo = malloc(sizeof(pthread_t) * philo->data_p->nb_philosophers);
	if (!threads_philo)
		return ;
	pthread_create(&monitor_thread, NULL, &monitor, philo);
	while (i < philo->data_p->nb_philosophers)
	{
		pthread_create(&threads_philo[i], NULL, &e_s_t, current);
		current = current->next;
		i++;
	}
	i = 0;
	while (i < philo->data_p->nb_philosophers)
	{
		pthread_join(threads_philo[i], NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
	free(threads_philo);
}

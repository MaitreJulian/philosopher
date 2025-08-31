/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:43:00 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 19:22:29 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <sys/time.h>
# include <stdbool.h>

typedef struct s_data
{
	int				nb_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				time_to_think;
	int				nb_meal;
	bool			dead;
	int				full_count;
	struct timeval	start_time;
	pthread_mutex_t	mutex_dead;
	pthread_mutex_t	mutex_full;

}	t_data;

typedef struct s_philosopher
{
	int						id;
	bool					finish;
	pthread_mutex_t			fork;
	pthread_mutex_t			meal;
	struct timeval			last_meal;
	struct s_philosopher	*next;
	t_data					*data_p;
}	t_philosopher;

//DATA
int				*ft_atoui(char **argv, int argc);
//INIT
void			init_philosopher(t_philosopher **stack, t_data *data);
void			init_data(int *data_tab, t_data *data, int argc);
void			init_threads(t_philosopher *philosopher);
//STACK_UTILS
void			free_stack(t_philosopher **stack);
t_philosopher	*find_last(t_philosopher *stack);
//THREAD
int				dead(t_philosopher *philo);
void			*monitor(void *arg);
void			*e_s_t(void *arg);
void			print_status(t_philosopher *philo, char c);

#endif

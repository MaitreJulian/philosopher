/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:40:05 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 22:22:27 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

void	free_stack(t_philosopher **stack)
{
	t_philosopher	*current;
	t_philosopher	*next_node;

	if (!stack || !(*stack))
		return ;
	current = *stack;
	while (current->next != *stack)
	{
		next_node = current->next;
		pthread_mutex_destroy(&current->fork);
		pthread_mutex_destroy(&current->meal);
		free(current);
		current = next_node;
	}
	free(current);
	*stack = NULL;
}

t_philosopher	*find_last(t_philosopher *stack)
{
	t_philosopher	*last_philo;

	if (!stack)
		return (NULL);
	last_philo = stack;
	while (last_philo ->next != stack)
		last_philo = last_philo->next;
	return (last_philo);
}

long	ft_atol(const char *s)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	while (*s == ' ' || *s == '\t' || *s == '\n'
		|| *s == '\r' || *s == '\f' || *s == '\v')
		s++;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
		result = result * 10 + (*s++ - '0');
	return (result * sign);
}

int	*ft_atoui(char **argv, int argc)
{
	int	*data;
	int	i;
	int	j;
	int	nbr;

	data = malloc(sizeof(int) * argc);
	if (!data)
		return (NULL);
	i = 0;
	while (i < argc)
	{
		j = 0;
		nbr = ft_atol(argv[i]);
		data[i] = nbr;
		i++;
	}
	return (data);
}

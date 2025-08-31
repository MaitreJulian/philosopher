/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvenkata <jvenkata@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 13:39:36 by jvenkata          #+#    #+#             */
/*   Updated: 2025/08/26 22:10:51 by jvenkata         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosophers.h"

bool	check(int *data_tab, int argc)
{
	int	i;

	i = 0;
	while (i < argc)
	{
		if (data_tab[i] < 0)
		{
			write(2, "arguments invalid\n", 19);
			return (false);
		}
		i++;
	}
	return (true);
}

void	free_all(t_philosopher *philosopher, t_data *data, int *data_tab )
{
	free(data_tab);
	free(data);
	free_stack(&philosopher);
}

int	main(int argc, char **argv)
{
	t_philosopher	*philosopher;
	t_data			*data;
	int				*data_tab;

	if (argc < 5 || argc > 6)
	{
		write(2, "Need 4 or 5 arguments\n", 23);
		return (1);
	}
	data_tab = ft_atoui(argv + 1, argc -1);
	if (!check(data_tab, argc - 1))
		return (1);
	philosopher = NULL;
	data = malloc(sizeof(t_data));
	if (!data)
		return (1);
	init_data(data_tab, data, argc - 1);
	init_philosopher(&philosopher, data);
	gettimeofday(&data->start_time, NULL);
	init_threads(philosopher);
	free_all(philosopher, data, data_tab);
	return (0);
}

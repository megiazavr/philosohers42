/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megiazar <megiazar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:34:31 by megiazar          #+#    #+#             */
/*   Updated: 2026/02/10 15:31:04 by megiazar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_helper(t_args *args, t_data *data, int i)
{
	int	n;

	n = args->number_of_philosophers;
	data->philos_death = CONTINUED;
	pthread_mutex_init(&data->mutex_logs, NULL);
	pthread_mutex_init(&data->mutex_death, NULL);
	while (++i < n)
		pthread_mutex_init(&data->forks[i], NULL);
	i = -1;
	while (++i < n)
		pthread_mutex_init(&data->philo[i].mutex_eat, NULL);
	pthread_create(&data->monitor_t, NULL, monitor, data);
	i = -1;
	while (++i < n)
		pthread_create(&data->threads[i], NULL, schedule, &data->philo[i]);
	i = -1;
	while (++i < n)
	{
		pthread_join(data->threads[i], NULL);
		pthread_join(data->monitor_t, NULL);
		pthread_mutex_destroy(&data->mutex_logs);
		pthread_mutex_destroy(&data->mutex_death);
	}
	return (0);
}

int	init_all(t_args *args, t_data *data)
{
	int	n;
	int	i;

	n = args->number_of_philosophers;
	data->args = *args;
	data->philos_death = CONTINUED;
	data->start_time = get_time_in_ms();
	data->philo = malloc(sizeof(t_philo) * n);
	data->forks = malloc(sizeof(pthread_mutex_t) * n);
	data->threads = malloc(sizeof(pthread_t) * n);
	if (!data->philo || !data->forks || !data->threads)
		return (1);
	i = -1;
	while (++i < n)
	{
		data->philo[i].data = data;
		data->philo[i].args = &data->args;
		data->philo[i].philos_uniq_id = i + 1;
		data->philo[i].left_fork = i;
		data->philo[i].right_fork = (i + 1) % n;
		data->philo[i].amount_of_eat = 0;
		data->philo[i].time_of_last_meal = data->start_time;
	}
	init_helper(args, data, -1);
	return (0);
}

void	cleanup(t_data *data)
{
	int	i;

	i = -1;
	if (data->philo)
	{
		while (i < data->args.number_of_philosophers)
			pthread_mutex_destroy(&data->philo[++i].mutex_eat);
		free(data->philo);
	}
	i = -1;
	if (data->forks)
	{
		while (i < data->args.number_of_philosophers)
			pthread_mutex_destroy(&data->forks[++i]);
		free(data->forks);
	}
	if (data->threads)
		free(data->threads);
}

int	main(int ac, char *av[])
{
	t_args	args;
	t_data	data;

	if (ac < 5)
		return (write(1, "Too few argumenst", 18));
	if (ac > 6)
		return (write(1, "Too many argumenst", 19));
	if (arguments(ac, av, &args) == 1)
		return (1);
	if (init_all(&args, &data) == 1)
		return (cleanup(&data), 1);
	cleanup(&data);
	return (0);
}

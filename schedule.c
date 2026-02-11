/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   schedule.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megiazar <megiazar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:42:34 by megiazar          #+#    #+#             */
/*   Updated: 2026/02/10 15:29:44 by megiazar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//CHECK THE MUTEX_DESTROY EVERYWHERE
// CHECK THE VALGRIND --TOOL=HELGRIND
void	logs(t_philo *philo, t_action type)
{
	pthread_mutex_lock(&philo->data->mutex_logs);
	if (check_death(philo->data) == END && type != DIE)
	{
		pthread_mutex_unlock(&philo->data->mutex_logs);
		return ;
	}
	printf("%lu %d", timestamp_in_ms(philo), philo->philos_uniq_id);
	if (type == DIE)
		printf(" \033[31mdied\033[0m\n");
	else if (type == FORK)
		printf(" \033[32mhas taken a fork\033[0m\n");
	else if (type == EAT)
		printf(" \033[34mis eating\033[0m\n");
	else if (type == SLEEP)
		printf(" \033[33mis sleeping\033[0m\n");
	else if (type == THINK)
		printf(" \033[33mis thinking\033[0m\n");
	pthread_mutex_unlock(&philo->data->mutex_logs);
}

int	check_death(t_data *data)
{
	int	simulation;

	simulation = CONTINUED;
	pthread_mutex_lock(&data->mutex_death);
	if (data->philos_death == END)
		simulation = END;
	pthread_mutex_unlock(&data->mutex_death);
	return (simulation);
}

void	*schedule(void *philos)
{
	t_philo	*philo;

	philo = (t_philo *)philos;
	if (philo->args->number_of_philosophers == 1)
	{
		take_fork(philo);
		pthread_mutex_lock(&philo->data->mutex_death);
		philo->data->philos_death = END;
		pthread_mutex_unlock(&philo->data->mutex_death);
		return (NULL);
	}
	while (check_death(philo->data) == CONTINUED)
	{
		take_fork(philo);
		eating(philo);
		put_fork(philo);
		logs(philo, SLEEP);
		usleep(philo->args->time_to_sleep * 1000);
		logs(philo, THINK);
		usleep(1000);
	}
	return (NULL);
}

void	*monitor(void *datas)
{
	t_data	*data;

	data = (t_data *)datas;
	while (check_death(data) == CONTINUED)
	{
		if (death(data->philo) == 1)
			return (NULL);
		if (data->args.number_of_times_each_philosopher_must_eat != -1)
		{
			if (amount_of_eat(data) == -1)
			{
				printf("\033[31m	DONE! PHILOSOPHERS ARE FULL!\033[0m\n");
				return (NULL);
			}
		}
	}
	return ((void *)0);
}

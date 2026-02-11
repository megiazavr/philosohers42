/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megiazar <megiazar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:35:20 by megiazar          #+#    #+#             */
/*   Updated: 2026/02/10 15:29:06 by megiazar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	take_fork(t_philo *philo)
{
	int	n;

	n = philo->philos_uniq_id;
	if (philo->args->number_of_philosophers == 1)
	{
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		logs(philo, FORK);
		return (0);
	}
	if (n % 2 == 0)
	{
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		logs(philo, FORK);
		pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
		logs(philo, FORK);
	}
	else if (n % 2 == 1)
	{
		pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
		logs(philo, FORK);
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		logs(philo, FORK);
	}
	return (0);
}

int	put_fork(t_philo *philo)
{
	int	n;

	n = philo->philos_uniq_id;
	if (philo->args->number_of_philosophers == 1)
	{
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
		return (0);
	}
	if (n % 2 == 0)
	{
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
		pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
	}
	else
	{
		pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
	}
	return (0);
}

int	eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->mutex_eat);
	philo->time_of_last_meal = get_time_in_ms();
	philo->amount_of_eat++;
	pthread_mutex_unlock(&philo->mutex_eat);
	logs(philo, EAT);
	usleep(philo->args->time_to_eat * 1000);
	return (0);
}

int	death(t_philo *philo)
{
	int			i;
	uint64_t	starving_t;

	i = 0;
	while (i < philo->data->args.number_of_philosophers)
	{
		pthread_mutex_lock(&philo[i].mutex_eat);
		starving_t = get_time_in_ms() - philo->data->philo[i].time_of_last_meal;
		pthread_mutex_unlock(&philo[i].mutex_eat);
		if (starving_t >= (uint64_t)philo->data->args.time_to_die)
		{
			pthread_mutex_lock(&philo->data->mutex_death);
			philo->data->philos_death = END;
			pthread_mutex_unlock(&philo->data->mutex_death);
			logs(&philo->data->philo[i], DIE);
			return (1);
		}
		i++;
		usleep(1000);
	}
	return (0);
}

int	amount_of_eat(t_data *data)
{
	int	i;
	int	full;

	i = 0;
	full = 0;
	while (i < data->args.number_of_philosophers)
	{
		pthread_mutex_lock(&data->philo[i].mutex_eat);
		if (data->philo[i].amount_of_eat
			>= data->args.number_of_times_each_philosopher_must_eat)
			full++;
		pthread_mutex_unlock(&data->philo[i].mutex_eat);
		if (full == data->args.number_of_philosophers)
		{
			pthread_mutex_lock(&data->mutex_death);
			data->philos_death = END;
			pthread_mutex_unlock(&data->mutex_death);
			return (-1);
		}
		i++;
	}
	return (0);
}

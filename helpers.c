/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megiazar <megiazar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 17:36:30 by megiazar          #+#    #+#             */
/*   Updated: 2026/01/21 18:59:31 by megiazar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_atoi(char *str)
{
	int		i;
	int		num;

	i = 0;
	num = 0;
	if (!str)
		return (-1);
	while (str[i] != '\0')
	{
		if (!ft_isdigit((unsigned char)str[i]))
			return (-1);
		while (ft_isdigit((unsigned char)str[i]))
		{
			if (num > (INT_MAX - (str[i] - '0')) / 10)
				return (-1);
			num = (num * 10) + (str[i] - '0');
			i++;
		}
	}
	return (num);
}

int	arguments(int ac, char **av, t_args *args)
{
	int	arg[5];

	arg[0] = ft_atoi(av[1]);
	arg[1] = ft_atoi(av[2]);
	arg[2] = ft_atoi(av[3]);
	arg[3] = ft_atoi(av[4]);
	if (ac == 6)
		arg[4] = ft_atoi(av[5]);
	else
		arg[4] = -1;
	if (arg[0] == 0)
		return (write(1, "The amount of philos should be more, than 0", 44), 1);
	if (arg[4] == 0)
		return (write(1, "The meal amount should be more, than 0", 39), 1);
	if (arg[0] == -1 || arg[1] == -1 || arg[2] == -1 || arg[3] == -1
		|| (ac == 6 && arg[4] == -1))
		return (write(1, "Arg is non-digit or too big\n", 30), 1);
	args->number_of_philosophers = arg[0];
	args->time_to_die = arg[1];
	args->time_to_eat = arg[2];
	args->time_to_sleep = arg[3];
	args->number_of_times_each_philosopher_must_eat = arg[4];
	return (0);
}

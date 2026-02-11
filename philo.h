/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megiazar <megiazar@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:34:46 by megiazar          #+#    #+#             */
/*   Updated: 2026/02/10 15:30:03 by megiazar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>
# include <stdio.h>
# include <pthread.h>
# include <limits.h>
# include <unistd.h>
# include <sys/time.h>
# include <stdint.h>

// LOGS MSGs //
typedef enum e_action
{
	FORK,
	EAT,
	SLEEP,
	THINK,
	DIE
}	t_action;

typedef enum e_simulation
{
	CONTINUED,
	END
}	t_simulation;

// PROTOTYPE //
typedef struct s_data	t_data;

// STRUCTUREs //
typedef struct s_args
{
	int	number_of_philosophers;
	int	time_to_die;
	int	time_to_eat;
	int	time_to_sleep;
	int	number_of_times_each_philosopher_must_eat;
}	t_args;

typedef struct s_philo
{
	int				left_fork;
	int				right_fork;
	uint64_t		time_of_last_meal;
	int				amount_of_eat;
	int				philos_uniq_id;
	pthread_mutex_t	mutex_eat;
	t_data			*data;
	t_args			*args;
}	t_philo;

// Check args
typedef struct s_data
{
	t_args				args;
	t_philo				*philo;
	pthread_mutex_t		*forks;
	pthread_t			*threads;
	pthread_t			monitor_t;
	pthread_mutex_t		mutex_logs;
	pthread_mutex_t		mutex_death;
	int					philos_death;
	uint64_t			start_time;
}	t_data;

// Utils //
int			ft_isdigit(int c);
int			ft_atoi(char *str);
void		logs(t_philo *philo, t_action type);
int			check_death(t_data *data);
void		cleanup(t_data *data);

// Time //
uint64_t	get_time_in_ms(void);
uint64_t	timestamp_in_ms(t_philo *philo);

// Inicialization //
int			arguments(int ac, char **av, t_args *args);
int			init_all(t_args *args, t_data *data);

// Threads
void		*schedule(void *philos);
void		*monitor(void *datas);

// Actions
int			take_fork(t_philo *philo);
int			put_fork(t_philo *philo);
int			eating(t_philo *philo);
int			amount_of_eat(t_data *data);
int			death(t_philo *philo);

#endif
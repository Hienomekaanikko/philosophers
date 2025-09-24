/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msuokas <msuokas@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 16:04:34 by msuokas           #+#    #+#             */
/*   Updated: 2025/06/24 13:49:46 by msuokas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/**
 * @file init.c
 * @brief Initialization of values
 */

/**
 * @brief Checks if > 0 philosophers has been inputted
 * @param data The main data structure of the program
 * @retval 0 (False)
 * @retval 1 (True)
 */
int	no_philos(t_data *data)
{
	if (data->nbr_of_philos == 0)
	{
		data->msg = "You must have atleast 1 philo";
		return (1);
	}
	return (0);
}

/**
 * @brief Initializes mutex
 * @param data The main data structure of the program
 * @param mutex Pointer to the mutex to be initialized
 * @retval 0 (Failure)
 * @retval 1 (Success)
 */
int	init_mutex(t_data *data, pthread_mutex_t *mutex)
{
	if (pthread_mutex_init(mutex, NULL) != 0)
	{
		data->msg = "Failed to initialize mutex";
		return (0);
	}
	return (1);
}

/**
 * @brief Initializes philosopher
 * @param philo Pointer to the philospher being initialized
 * @param data The main data strucutre of the program
 * @param right_fork Pointer to the fork of the neighbor on the right side of the philosopher
 * @retval 0 (Failure)
 * @retval 1 (Success)
 */
int	init_ph(t_philo *philo, t_data *data, pthread_mutex_t *right_fork)
{
	if (!init_mutex(data, &philo->last_meal_mutex))
		return (0);
	if (!init_mutex(data, &philo->meals_eaten_mutex))
		return (0);
	philo->right_fork = right_fork;
	philo->dead = 0;
	philo->data = data;
	philo->time_to_die = data->time_to_die;
	philo->time_to_sleep = data->time_to_sleep;
	philo->time_to_eat = data->time_to_eat;
	philo->last_meal_time = data->starting_time;
	philo->max_meals = data->max_meals;
	philo->meals_eaten = 0;
	return (1);
}

/**
 * @brief Initializes philosophers
 * @param data The main data strucutre of the program
 * @retval 0 (Failure)
 * @retval 1 (Success)
 */
int	init_philos(t_data *data)
{
	pthread_mutex_t	*right_fork;
	int				i;

	i = -1;
	if (no_philos(data))
		return (0);
	while (++i < data->nbr_of_philos)
	{
		if (!init_mutex(data, &data->philo[i].left_fork))
			return (0);
	}
	i = -1;
	while (++i < data->nbr_of_philos)
	{
		if (data->nbr_of_philos % 2 == 0)
			right_fork = &data->philo[(i + 1) % data->nbr_of_philos].left_fork;
		else
			right_fork = &data->philo[(i - 1 + data->nbr_of_philos)
				% data->nbr_of_philos].left_fork;
		if (!init_ph(&data->philo[i], data, right_fork))
			return (0);
		data->philo[i].id = i + 1;
	}
	return (1);
}

/**
 * @brief Initializes the base for the program
 * @param data The main data strucutre of the program
 * @param argv The arguments for the program launch
 * @param argc The amount of arguments for the program launch
 * @retval 0 (Failure)
 * @retval 1 (Success)
 */
int	init_base(t_data *data, char **argv, int argc)
{
	data->msg = NULL;
	if (!init_mutex(data, &data->stop_mutex))
		return (0);
	if (!init_mutex(data, &data->limit_mutex))
		return (0);
	data->starting_time = 0;
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_sleep = ft_atol(argv[4]);
	data->time_to_eat = ft_atol(argv[3]);
	data->nbr_of_philos = ft_atol(argv[1]);
	data->limit = data->nbr_of_philos - 1;
	if (argc == 6)
		data->max_meals = ft_atol(argv[5]);
	else
		data->max_meals = 0;
	data->syntax_error = 0;
	data->stop_simulation = 0;
	data->threads = NULL;
	data->philo = malloc(ft_atol(argv[1]) * sizeof(t_philo));
	if (!data->philo)
	{
		data->msg = "Malloc failed";
		return (0);
	}
	return (1);
}

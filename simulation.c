/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msuokas <msuokas@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:56:33 by msuokas           #+#    #+#             */
/*   Updated: 2025/06/23 13:38:32 by msuokas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/**
 * @file simulation.c
 * @brief Handles the main processes of the simulation
 */

/**
 * @brief Prints whenever philosopher does something
 * @param philo Pointer to the philosopher that is being handled
 * @param msg Message that we want to print
 */
void	print_action(t_philo *philo, const char *msg)
{
	long long	time;

	pthread_mutex_lock(&philo->data->stop_mutex);
	if (!philo->data->stop_simulation)
	{
		time = timestamp(philo->data->starting_time);
		printf("%lld %d %s\n", time, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->data->stop_mutex);
}

/**
 * @brief Handles the case with one philo (only one fork means dead)
 * @param philo Pointer to the philosopher that is being handled
 */
void	one_philo_case(t_philo *philo)
{
	pthread_mutex_lock(&philo->left_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_unlock(&philo->left_fork);
}

/**
 * @brief Increments the amount of meals eaten if max meals has been set
 * @param philo Pointer to the philosopher that is being handled
 * @retval 0 (all meals have been eaten, dont update)
 * @retval 1 (success)
 */
int	increment_meals(t_philo *philo)
{
	if (philo->max_meals > 0)
	{
		if (philo->meals_eaten == philo->max_meals)
			return (0);
		pthread_mutex_lock(&philo->meals_eaten_mutex);
		philo->meals_eaten++;
		pthread_mutex_unlock(&philo->meals_eaten_mutex);
	}
	return (1);
}

/**
 * @brief Initializes the threads for the philosphers
 * @param data Pointer to the main data structure of the program
 * @retval 0 (failure)
 * @retval 1 (success)
 */
static int	init_threads(t_data *data)
{
	int	i;

	i = 0;
	data->threads = malloc(data->nbr_of_philos * sizeof(pthread_t));
	if (!data->threads)
	{
		data->msg = "Malloc failed";
		return (0);
	}
	while (i < data->nbr_of_philos)
	{
		if (pthread_create(&data->threads[i], NULL, run, &data->philo[i]) != 0)
		{
			pthread_mutex_lock(&data->stop_mutex);
			data->stop_simulation = 1;
			pthread_mutex_unlock(&data->stop_mutex);
			thread_failure_join(data, i);
			data->msg = "Thread creation failed";
			return (0);
		}
		i++;
	}
	return (1);
}

/**
 * @brief Starting point for the threads
 * @param data Pointer to the main data structure of the program
 */
void	run_simulation(t_data *data)
{
	pthread_t	monitor;
	int			i;

	i = 0;
	data->starting_time = init_time();
	if (!init_threads(data))
		return ;
	if (pthread_create(&monitor, NULL, monitor_routine, data) != 0)
	{
		data->msg = "Thread creation failed";
		return ;
	}
	while (i < data->nbr_of_philos)
	{
		if (pthread_join(data->threads[i], NULL) != 0)
		{
			data->msg = "Thread joining failed";
			return ;
		}
		i++;
	}
	if (pthread_join(monitor, NULL) != 0)
		data->msg = "Thread joining failed";
	return ;
}

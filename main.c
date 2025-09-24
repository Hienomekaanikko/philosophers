/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msuokas <msuokas@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:56:18 by msuokas           #+#    #+#             */
/*   Updated: 2025/06/24 13:47:10 by msuokas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/**
 * @file main.c
 * @brief The starting point for the program
 */

/**
 * @brief Frees all used memory and destroys mutexes that have been initialized
 * @param data The main data structure of the program
 */
void	free_all(t_data *data)
{
	int	i;

	i = 0;
	if (data->msg)
		ft_putendl_fd(data->msg, 2);
	while (i < data->nbr_of_philos)
	{
		pthread_mutex_destroy(&data->philo[i].left_fork);
		pthread_mutex_destroy(&data->philo[i].last_meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&data->stop_mutex);
	if (data->philo)
		free(data->philo);
	if (data->threads)
		free(data->threads);
}

/**
 * @brief Throws the given error message
 * @param data The main data structure of the program
 * @retval 1 (Success)
 */
int	error(t_data *data)
{
	if (data->msg)
		ft_putendl_fd(data->msg, 2);
	if (data->philo)
		free(data->philo);
	return (1);
}

/**
 * @brief The starting point for the program
 * @param argc Argument count of the program launch
 * @param argv Arguments during the program launch
 * @retval 1 (Failure)
 * @retval 0 (Success)
 */
int	main(int argc, char **argv)
{
	t_data	data;

	if (!arg_check(argc) || !validate_input(&data, argv))
		return (1);
	if (!init_base(&data, argv, argc))
		return (error(&data));
	if (!init_philos(&data))
		return (error(&data));
	run_simulation(&data);
	free_all(&data);
	return (0);
}

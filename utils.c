/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msuokas <msuokas@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 13:10:21 by msuokas           #+#    #+#             */
/*   Updated: 2025/06/17 16:44:04 by msuokas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/**
 * @file utils.c
 * @brief Helper functions
 */

/**
 * @brief If thread creation fails, this does safe exit
 * @param data The main data structure for the project
 * @param i Where the thread creation failed
 */
void	thread_failure_join(t_data *data, int i)
{
	int	j;

	j = 0;
	while (j <= i)
	{
		if (pthread_join(data->threads[j], NULL) != 0)
			data->msg = "Thread joining failed";
		j++;
	}
}

/**
 * @brief Prints the correct way to input arguments in the program launch
 * @param argc Argument count in the program launch
 * @retval 1 (success)
 * @retval 0 (failure)
 */
int	arg_check(int argc)
{
	if (argc > 6 || argc < 5)
	{
		ft_putendl_fd("ERROR!", 2);
		ft_putstr_fd("Input arguments like this: ", 2);
		ft_putstr_fd(ARG1, 2);
		ft_putstr_fd(ARG2, 2);
		ft_putstr_fd(ARG3, 2);
		ft_putstr_fd(ARG4, 2);
		ft_putendl_fd(ARG5, 2);
		return (0);
	}
	return (1);
}

/**
 * @brief Checks if argument has spaces
 * @param cmd Argument to check
 * @retval 1 (True)
 * @retval 0 (False)
 */
int	is_space(char *cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (ft_isspace(cmd[i]))
			i++;
		else
			return (0);
	}
	return (1);
}

/**
 * @brief Converts ascii to long longs
 * @param s String to convert
 * @retval converted long long int
 */
long long	ft_atol(const char *s)
{
	long long	result;
	long long	sign;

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
	while (ft_isdigit(*s))
	{
		if (result > (LLONG_MAX - (*s - '0')) / 10)
			return (result * sign);
		result = result * 10 + (*s++ - '0');
	}
	return (result * sign);
}

/**
 * @brief Handles error msg printing
 * @param msg Message to print
 * @param arg What argument is the msg tied to
 */
void	error_message(char *msg, char *arg)
{
	ft_putstr_fd("ERROR: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd(msg, 2);
}

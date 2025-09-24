/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msuokas <msuokas@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:15:31 by msuokas           #+#    #+#             */
/*   Updated: 2025/06/16 14:15:44 by msuokas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

/**
 * @file utils2.c
 * @brief Helper functions pt2
 */

/**
 * @brief Checks if a character is space
 * @param c Character to check
 * @retval 1 (true)
 * @retval 2 (false)
 */
int	ft_isspace(int c)
{
	if (c == ' ' || c == '\n' || c == '\t'
		|| c == '\v' || c == '\f' || c == '\r')
		return (1);
	return (0);
}

/**
 * @brief Checks if a character is digit
 * @param c Character to check
 * @retval 1 (true)
 * @retval 2 (false)
 */
int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
	{
		return (1);
	}
	return (0);
}

/**
 * @brief Prints a string
 * @param s String to print
 * @param fd File descriptor to print into
 */
void	ft_putstr_fd(const char *s, int fd)
{
	int	i;

	i = 0;
	if (!s)
		return ;
	while (s[i] != '\0')
	{
		write(fd, &s[i], 1);
		i++;
	}
}

/**
 * @brief Prints a string with newline in the end
 * @param s String to print
 * @param fd File descriptor to print into
 */
void	ft_putendl_fd(char *s, int fd)
{
	int	i;

	i = 0;
	if (!s)
		return ;
	while (s[i] != '\0')
	{
		write(fd, &s[i], 1);
		i++;
	}
	write(fd, "\n", 1);
}

/**
 * @brief Scans if a string has only numbers and is in correct format
 * @param num String to scan
 * @retval 1 (String is good)
 * @retval 0 (String is in wrong format)
 */
int	ft_isnum(char *num)
{
	int	i;

	i = 0;
	while (num[i] && ft_isspace(num[i]))
		i++;
	if (num[i] == '-' || num[i] == '+')
		i++;
	if (!ft_isdigit(num[i]))
		return (0);
	while (num[i] && ft_isdigit(num[i]))
		i++;
	while (num[i])
	{
		if (!ft_isspace(num[i]))
			return (0);
		i++;
	}
	return (1);
}

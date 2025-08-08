/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 13:30:12 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 13:38:27 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/**
 * File validation utilities.
 * Provides file extension and format validation functions.
 */

static bool	ft_strcmp_end(char *filename, char *extension)
{
	int	filename_len;
	int	ext_len;
	int	i;

	filename_len = ft_strlen(filename);
	ext_len = ft_strlen(extension);
	if (filename_len < ext_len)
		return (false);
	i = 0;
	while (i < ext_len)
	{
		if (filename[filename_len - ext_len + i] != extension[i])
			return (false);
		i++;
	}
	return (true);
}

bool	check_file_extension(char *filename, char *extension)
{
	if (!filename || !extension)
		return (false);
	return (ft_strcmp_end(filename, extension));
}

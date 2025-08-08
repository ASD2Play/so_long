/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alasoare <alasoare@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 13:59:38 by alasoare          #+#    #+#             */
/*   Updated: 2025/05/24 13:30:44 by alasoare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

/**
 * String and file utility functions.
 * Provides essential string manipulation and file validation tools.
 */

char	*ft_strrchr(const char *s, int c)
{
	char	*last_occurrence;
	char	ch;

	last_occurrence = NULL;
	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			last_occurrence = (char *)s;
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (last_occurrence);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && (s1[i] || s2[i]))
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}

bool	file_exists_and_is_readable(char *file_path)
{
	return (access(file_path, F_OK | R_OK) == 0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = vprintf(format, args);
	va_end(args);
	return (ret);
}

void	*ft_memset(void *b, int c, size_t len)
{
	return (memset(b, c, len));
}

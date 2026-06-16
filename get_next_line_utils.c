/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkartash <tkartash@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:56:43 by tkartash          #+#    #+#             */
/*   Updated: 2026/06/16 14:01:49 by tkartash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (*s)
	{
		i++;
		s++;
	}
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	char	*ptr;

	if (!s)
		return (0);
	ptr = (char *)s;
	while (*ptr)
	{
		if (*ptr == (char)c)
			return (ptr);
		ptr++;
	}
	if (*ptr == (char)c)
		return (ptr);
	return (0);
}

void	*ft_memcpy(void *dst, const void *src, size_t len)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *) dst;
	s = (const unsigned char *) src;
	while (len--)
		*d++ = *s++;
	return (dst);
}

char	*gnl_strjoin(char *s1, char *s2)
{
	char	*ptr;
	size_t	len1;
	size_t	len2;

	if (!s1)
	{
		s1 = (char *)malloc(1);
		if (s1)
			*s1 = '\0';
	}
	if (!s1 ||!s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	ptr = (char *)malloc(len1 + len2 + 1);
	if (!ptr)
	{
		free(s1);
		return (NULL);
	}
	ft_memcpy(ptr, s1, len1);
	ft_memcpy(ptr + len1, s2, len2 + 1);
	free(s1);
	return (ptr);
}

char	*ft_strdup(const char *s)
{
	char	*ptr;
	char	*start;
	size_t	len;

	len = ft_strlen(s);
	ptr = malloc(len + 1);
	start = ptr;
	if (!ptr)
		return (NULL);
	while (*s)
		*ptr++ = *s++;
	*ptr = '\0';
	return (start);
}
